async function unpack(encoded){
 const bytes=Uint8Array.fromBase64?Uint8Array.fromBase64(encoded):Uint8Array.from(atob(encoded),x=>x.charCodeAt(0));
 return new Response(new Blob([bytes]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer();
}
async function prepareGenerators(){
 const [code,fonts]=await Promise.all([unpack(packedEngine),unpack(packedFonts)]);
 const module=await WebAssembly.compile(code);
 const e=new WebAssembly.Instance(module).exports;
 e._initialize();
 if(e.init()!==213)throw Error('Phoenix 工程读取失败');
 const ptr=e.graph(),desc=new Int32Array(e.memory.buffer,ptr,986*16).slice();
 const nodes=Array.from({length:986},(_,i)=>{
  const [filter,w,h,passes,lookup,seed,a,b,c,key]=desc.subarray(i*16);
  return {filter,w,h,passes,lookup,seed,parents:[a,b,c].filter(k=>k>=0),key};
 });
 const data=new DataView(fonts),len=data.getUint32(0,true);
 const gp=e.allocateGlyphs(len);
 new Uint8Array(e.memory.buffer,gp,len).set(new Uint8Array(fonts,4,len));
 const masks={};
 // Text masks store only the spans containing glyphs. Expand one at a time.
 for(let p=4+len;p<fonts.byteLength;){
  const key=data.getUint32(p,true),n=data.getUint32(p+4,true);p+=8;
  masks[key]=new Uint8Array(fonts,p,n);p+=n;
 }
 return {module,e,nodes,masks};
}
const tickUI=()=>new Promise(r=>setTimeout(r,0));
function makeTexgen(gl,state,root){
 const {e,nodes,masks}=state;
 const ext=gl.getExtension('EXT_texture_norm16');
 if(!ext)throw Error('当前显卡或浏览器缺少 EXT_texture_norm16，无法保留 16 位定点精度。请在桌面 Chrome 或 Edge 开启硬件加速。');
 const fmt=ext.RGBA16_EXT,T=gl.TEXTURE_2D,FB=gl.FRAMEBUFFER;
 if(gl.getParameter(gl.MAX_TEXTURE_SIZE)<4096)throw Error('生成完整纹理需要支持 4096 像素的贴图。');
 const af=gl.getExtension('EXT_texture_filter_anisotropic');
 const aniso=af?Math.min(16,gl.getParameter(af.MAX_TEXTURE_MAX_ANISOTROPY_EXT)):1;
 const io=gl.createFramebuffer();
 const target=gl.createFramebuffer();
 gl.disable(gl.DITHER);gl.disable(gl.DEPTH_TEST);gl.disable(gl.CULL_FACE);gl.disable(gl.BLEND);
 gl.bindVertexArray(null);
 function check(label){const error=gl.getError();if(error)throw Error(label+' · GL '+error);}
 function create(w,h,type=fmt,pixels=null,mips=true,repeat=true){
  const texture=gl.createTexture();
  gl.bindTexture(T,texture);
  gl.texStorage2D(T,mips?1+Math.floor(Math.log2(Math.max(w,h))):1,type,w,h);
  if(pixels)gl.texSubImage2D(T,0,0,0,w,h,gl.RGBA,type===fmt?gl.UNSIGNED_SHORT:gl.UNSIGNED_BYTE,pixels);
  gl.texParameteri(T,gl.TEXTURE_WRAP_S,repeat?gl.REPEAT:gl.CLAMP_TO_EDGE);
  gl.texParameteri(T,gl.TEXTURE_WRAP_T,repeat?gl.REPEAT:gl.CLAMP_TO_EDGE);
  gl.texParameteri(T,gl.TEXTURE_MIN_FILTER,mips?gl.LINEAR_MIPMAP_LINEAR:gl.LINEAR);
  gl.texParameteri(T,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
  if(af&&mips)gl.texParameterf(T,af.TEXTURE_MAX_ANISOTROPY_EXT,aniso);
  return texture;
 }
 function attach(fb,t){
  gl.bindFramebuffer(FB,fb);
  gl.framebufferTexture2D(FB,gl.COLOR_ATTACHMENT0,T,t,0);
  if(gl.checkFramebufferStatus(FB)!==gl.FRAMEBUFFER_COMPLETE)throw Error('RGBA16 UNORM 离屏渲染不可用');
 }
 function read(tex,w,h,arr){
  attach(io,tex);
  const out=arr||new Uint16Array(w*h*4);
  gl.readPixels(0,0,w,h,gl.RGBA,gl.UNSIGNED_SHORT,out);check('16 位回读');
  gl.bindFramebuffer(FB,null);
  return out;
 }
 function shader(stage,source){
  const s=gl.createShader(stage);gl.shaderSource(s,source);gl.compileShader(s);return s;
 }
 const vs=shader(gl.VERTEX_SHADER,filterVS);
 const list=filterBodies.map((body,id)=>{
  const fs=shader(gl.FRAGMENT_SHADER,filterHead+body+'\n}');
  const p=gl.createProgram();gl.attachShader(p,vs);gl.attachShader(p,fs);gl.linkProgram(p);
  return {fs,p,id};
 });
 gl.deleteShader(vs);
 for(const z of list){
  if(!gl.getProgramParameter(z.p,gl.LINK_STATUS))throw Error('纹理滤镜 '+z.id+' · '+gl.getShaderInfoLog(z.fs)+gl.getProgramInfoLog(z.p));
  gl.deleteShader(z.fs);gl.useProgram(z.p);
  const u=s=>gl.getUniformLocation(z.p,s);
  z.uniforms=['m','s','u','v'].map(u);z.res=u('invSize');
  ['A','B','C'].forEach((name,i)=>gl.uniform1i(u(name),i));
 }
 const dummy=create(1,1,gl.RGBA8,new Uint8Array(4),false);
 const cache=[],refs=new Int32Array(nodes.length),order=[],seen=new Set();
 function request(id){
  if(seen.has(id))return;
  seen.add(id);for(const j of nodes[id].parents){request(j);refs[j]++;}
  order.push(id);
 }
 if(root===undefined){for(let i=0;i<152;i++)request(i);}else request(root);
 let budget=0;
 async function fence(){
  const s=gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE,0);gl.flush();
  for(;;){
   if(gl.isContextLost())throw Error('WebGL 上下文已丢失');
   const status=gl.clientWaitSync(s,0,0);
   if(status===gl.WAIT_FAILED)throw Error('等待 GPU 失败');
   if(status!==gl.TIMEOUT_EXPIRED)break;
   await tickUI();
  }
  gl.deleteSync(s);budget=0;
 }
 const params=e.shaderParams();
 async function generate(progress,inspect){
  let done=0;
  for(const id of order){
   const {filter,w,h,parents,passes,lookup,key}=nodes[id];
   const z=list[filter];
   let previous=null,temp=null;
   gl.useProgram(z.p);gl.uniform2f(z.res,1/w,1/h);
   gl.viewport(0,0,w,h);
   for(let pass=0;pass<passes;pass++){
    gl.activeTexture(gl.TEXTURE0);
    const ptr=e.preparePass(id,pass),p=new Float32Array(e.memory.buffer,params,20);
    for(let j=0;j<4;j++)gl.uniform4fv(z.uniforms[j],p.subarray(4*j,4*j+4));
    const textures=parents.map(k=>cache[k]);
    if(pass)textures[0]=previous;
    let extra;
    if(lookup===2){
     const a=masks[key],rgba=new Uint32Array(w*h);
     let pos=0,off=0;
     function next(){
      let m=1,v=0;
      while(pos<a.length){const k=a[pos++];v+=m*(k&127);if(k<128)return v;m*=128;}
      throw Error('字形不完整 '+id);
     }
     if(!a||next()!==w*h)throw Error('文字尺寸错误 '+id);
     while(pos<a.length){
      off+=next();
      const n=next();
      if(off+n>w*h||pos+n>a.length)throw Error('文字范围错误 '+id);
      for(let j=0;j<n;j++)rgba[off++]=a[pos++]*0x01010101;
     }
     extra=create(w,h,gl.SRGB8_ALPHA8,new Uint8Array(rgba.buffer),false);
    }
    if(lookup===3)extra=create(4096,1,fmt,new Uint16Array(e.memory.buffer,ptr,16384),false,false);
    if(lookup===4)extra=create(256,256,gl.RGBA8,new Uint8Array(e.memory.buffer,ptr,262144),false);
    if(extra)textures.push(extra,extra);
    const current=temp||create(w,h);
    attach(target,current);
    for(let j=0;j<3;j++){gl.activeTexture(gl.TEXTURE0+j);gl.bindTexture(T,textures[j]||dummy);}
    if(filter===21){
     gl.enable(gl.SCISSOR_TEST);
     for(let y=0;y<h;y+=96){
      gl.scissor(0,y,w,Math.min(96,h-y));gl.drawArrays(gl.TRIANGLES,0,3);await fence();
     }
     gl.disable(gl.SCISSOR_TEST);
    }else gl.drawArrays(gl.TRIANGLES,0,3);
    gl.bindFramebuffer(FB,null);gl.activeTexture(gl.TEXTURE0);gl.bindTexture(T,current);gl.generateMipmap(T);
    check('算子 '+id+' / '+filter);
    if(extra)gl.deleteTexture(extra);
    temp=previous;previous=current;
    budget+=w*h*(filter===0||filter===4?6:1);
    if(budget>4e7)await fence();
   }
   if(temp)gl.deleteTexture(temp);
   cache[id]=previous;
   if(inspect)await inspect(id,previous,read);
   for(const j of parents)if(--refs[j]===0&&j>=152){gl.deleteTexture(cache[j]);cache[j]=null;}
   if(++done%16===0){progress(done,order.length);await tickUI();}
  }
  await fence();
  gl.deleteFramebuffer(target);gl.deleteTexture(dummy);
  list.forEach(t=>gl.deleteProgram(t.p));gl.useProgram(null);
  progress(done,order.length);
  gl.enable(gl.DITHER);check('完成纹理');
  return cache;
 }
 return {generate,read,cache,order,aniso,dispose:()=>gl.deleteFramebuffer(io)};
}
