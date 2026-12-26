const Q=id=>document.getElementById(id);
let engine;
const diagnostics={textures:0,meshCount:0,passes:0,adjusted:[],retried:[],different:[],verified:[],meshes:[],indices:[],ms:{},readback:0};
const verifyOutputs=new URLSearchParams(location.search).has('verify');
function report(p,task,note=''){
 Q('bar').style.width=(100*p).toFixed(2)+'%';
 Q('percent').textContent=Math.floor(100*p)+'%';
 Q('notice').textContent=task;Q('hint').textContent=note;
}
async function sha(arr){
 const h=await crypto.subtle.digest('SHA-256',arr);
 return Array.from(new Uint8Array(h),v=>v.toString(16).padStart(2,'0')).join('');
}
// Corrections are signed offsets of generated channels. Apply only to the matching implementation.
async function matchReference(label,arr,record,expected){
 const hash=await sha(arr);
 if(hash===expected)return true;
 if(!record||hash!==record[0]){diagnostics.different.push(label);return false;}
 const data=new Uint8Array(await unpack(record[1]));
 let pos=0,idx=0;
 function next(){
  let n=0,s=1;
  while(pos<data.length){const b=data[pos++];n+=(b&127)*s;if(b<128)return n;s*=128;}
  throw Error('精度数据不完整');
 }
 while(pos<data.length){
  idx+=next();
  if(idx>=arr.length)throw Error('精度数据越界');
  const v=next();arr[idx]+=v%2?-(v+1)/2:v/2;
 }
 if(await sha(arr)!==expected)throw Error('校验失败 '+label);
 diagnostics.adjusted.push(label);
 return true;
}
async function buildWorld(gl,layout){
 const t=performance.now();
 const state=await prepareGenerators(),{e,nodes,module}=state;
 diagnostics.ms.import=performance.now()-t;
 const gen=makeTexgen(gl,state);
 diagnostics.passes=gen.order.reduce((s,i)=>s+nodes[i].passes,0);
 const cache=await gen.generate((done,total)=>{
  report(.04+.55*done/total,'生成纹理　'+done+' / '+total,'28 种滤镜　·　RGBA16 UNORM　·　最高 4096 × 4096');
 });
 diagnostics.textures=152;diagnostics.nodes=gen.order.length;diagnostics.aniso=gen.aniso;
 diagnostics.ms.tex=performance.now()-t;
 report(.60,'核对纹理精度','保留原尺寸及每通道 16 位线性数据');
 await tickUI();
 const canCheck=!!globalThis.crypto?.subtle&&typeof texHashes!=='undefined';
 const targets=layout.textures,tints=Array.from({length:98},()=>[]),lastUse=new Int32Array(152).fill(-1);
 for(let i=0;i<98;i++)for(let j=0;j<152;j++)if(e.needsTint(j,i)){
  lastUse[j]=i;tints[i].push(j);
 }
 diagnostics.tints=lastUse.filter(v=>v>=0).length;
 for(let i=0;i<152;i++){
  const {w,h}=nodes[i];
  if(canCheck&&(texDiff[i]||verifyOutputs)){
   let a=gen.read(cache[i],w,h);
   const len=diagnostics.adjusted.length;
   let matched=await matchReference('t'+i,a,texDiff[i],texHashes[i]),replace=false;
   // Retry a mismatched branch once. Never apply offsets to an unknown source.
   if(!matched&&texDiff[i]){
    diagnostics.retried.push(i);
    report(.61,'复核纹理　'+i,'正在重新计算关联的纹理节点');
    diagnostics.different.pop();
    const again=makeTexgen(gl,state,i);
    const retry=await again.generate(()=>{});
    const next=again.read(retry[i],w,h);
    for(const t of retry)if(t)gl.deleteTexture(t);
    again.dispose();
    matched=await matchReference('t'+i,next,texDiff[i],texHashes[i]);
    if(matched){replace=true;a=next;}
   }
   if(replace||diagnostics.adjusted.length!==len){
    gl.activeTexture(gl.TEXTURE0);gl.bindTexture(gl.TEXTURE_2D,cache[i]);
    gl.texSubImage2D(gl.TEXTURE_2D,0,0,0,w,h,gl.RGBA,gl.UNSIGNED_SHORT,a);
    gl.generateMipmap(gl.TEXTURE_2D);
   }
   if(verifyOutputs&&matched){
    if((replace||diagnostics.adjusted.length!==len)&&await sha(gen.read(cache[i],w,h))!==texHashes[i])throw Error('校正后显存校验失败 '+i);
    diagnostics.verified.push(i);
   }
   await tickUI();
  }
  if(!targets[i]){
   if(lastUse[i]===-1){gl.deleteTexture(cache[i]);cache[i]=null;}
   continue;
  }
  targets[i]=[i,w,h,0,w*h*4];
  if([0,1,2,7,26,35,43].includes(i)){
   gl.bindTexture(gl.TEXTURE_2D,cache[i]);
   for(const dir of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T])gl.texParameteri(gl.TEXTURE_2D,dir,gl.CLAMP_TO_EDGE);
  }
 }
 diagnostics.ms.check=performance.now()-t;
 const buffers=[];
 for(let i=0;i<98;i++){
  report(.65+i/98*.31,'构建模型　'+(i+1)+' / 98','Phoenix　·　放样、挤出、细分与表面处理');
  await tickUI();
  for(const id of tints[i]){
   const {w,h}=nodes[id],ptr=e.tint(id,w,h);
   gen.read(cache[id],w,h,new Uint16Array(e.memory.buffer,ptr,w*h*4));
   diagnostics.readback+=w*h*8;
   if(lastUse[id]===i&&!targets[id]){gl.deleteTexture(cache[id]);cache[id]=null;}
  }
  e.generateModel(i);
  for(const id of tints[i])e.releaseTint(id);
  for(const o of layout.objects){
   const id=o.id;
   const [vp,ip,wp,n,ni,nw]=new Int32Array(e.memory.buffer,e.streams(id),6);
   if(!vp)continue;
   if(n!==o.n||ni!==o.count||buffers[id])throw Error('网格拓扑不一致 '+id);
   const len=n*o.stride,page=new ArrayBuffer((len+ni)*4);
   const src=new Float32Array(e.memory.buffer,vp,n*18),dst=new Float32Array(page,0,len);
   const bits=new Uint32Array(e.memory.buffer,vp,n*18);
   for(let a=0,b=0;a<src.length;a+=18){
    dst[b++]=src[a];dst[b++]=src[a+1];dst[b++]=src[a+2];
    dst[b++]=src[a+6];dst[b++]=src[a+7];dst[b++]=src[a+8];
    dst[b++]=src[a+10];dst[b++]=src[a+11];
    if(o.stride===11){dst[b++]=src[a+12];dst[b++]=src[a+13];dst[b++]=(bits[a+9]&255)/255;}
   }
   const ix=new Uint32Array(page,len*4,ni);ix.set(new Uint32Array(e.memory.buffer,ip,ni));
   o.block=id;o.vertices=[0,len];o.indices=[len*4,ni];
   if(o.wire)o.wire=new Uint32Array(e.memory.buffer,wp,nw).slice();
   e.release(id);
   if(canCheck&&(meshDiff[id]||verifyOutputs)){
    if(await matchReference('m'+id,new Uint32Array(page,0,len),meshDiff[id],meshHashes[id]))diagnostics.meshes.push(id);
    if(verifyOutputs&&await sha(ix)===indexHashes[id])diagnostics.indices.push(id);
   }
   buffers[id]=page;diagnostics.meshCount++;
  }
 }
 if(diagnostics.meshCount!==197)throw Error('模型生成不完整');
 if(gl.getError()!==gl.NO_ERROR)throw Error('上传资源时发生 WebGL 错误');
 gen.dispose();
 diagnostics.heap=e.memory.buffer.byteLength;
 diagnostics.ms.mesh=performance.now()-t;
 diagnostics.calibration=canCheck;
 // Avoid keeping the temporary WASM heap alive. Only the generated render buffers survive.
 state.e=null;state.masks=null;
 return {module,buffers,maps:cache,read:readExportTexture(gl)};
}
function readExportTexture(gl){
 const f=gl.createFramebuffer();
 return (tex,w,h)=>{
  const old=gl.getParameter(gl.READ_FRAMEBUFFER_BINDING),fb=gl.READ_FRAMEBUFFER;
  gl.bindFramebuffer(fb,f);
  try{
   gl.framebufferTexture2D(fb,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,tex,0);
   const data=new Uint16Array(w*h*4);
   gl.readPixels(0,0,w,h,gl.RGBA,gl.UNSIGNED_SHORT,data);
   if(gl.getError())throw Error('导出纹理时出错');
   return data;
  }finally{gl.bindFramebuffer(fb,old);}
 };
}
async function init(){
 report(.01,'读取 Phoenix 工程','正在生成纹理和网格，请保持页面可见');
 const canvas=Q('stage'),gl=canvas.getContext('webgl2',{alpha:false,depth:true,antialias:false,powerPreference:'high-performance',preserveDrawingBuffer:true});
 if(!gl||!gl.getExtension('EXT_color_buffer_float'))throw Error('需要 WebGL 2 和浮点渲染目标');
 const world=await buildWorld(gl,layout);
 report(.97,'编译场景材质与后期效果');await tickUI();
 engine=startEngine(canvas,layout,world);
 report(.99,'准备播放');await preloadMusic();
 start();attachInspector(world);report(1,'');
 document.body.dataset.ready='true';
 diagnostics.ready=performance.now();
 console.info('Clean Slate · Phoenix',JSON.stringify(diagnostics.ms),diagnostics.different);
}
init().catch(err=>{
 document.body.dataset.error='true';Q('notice').textContent=err.message;
 Q('hint').textContent='建议使用开启硬件加速的桌面 Chrome 或 Edge。';console.error(err);
});
