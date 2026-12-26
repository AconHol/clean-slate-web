function startEngine(canvas,layout,world){
 const gl=canvas.getContext('webgl2',{alpha:false,depth:true,antialias:false,powerPreference:'high-performance',preserveDrawingBuffer:true});
 if(!gl||!gl.getExtension('EXT_color_buffer_float'))throw Error('此浏览器需要开启 WebGL 2 和浮点渲染目标支持。');
 const af=gl.getExtension('EXT_texture_filter_anisotropic');
 const T=gl.TEXTURE_2D, FB=gl.FRAMEBUFFER;
 function program(v,f){
  const p=gl.createProgram();
  for(const [type,text] of [[gl.VERTEX_SHADER,v],[gl.FRAGMENT_SHADER,f]]){
   const s=gl.createShader(type);gl.shaderSource(s,text);gl.compileShader(s);
   if(!gl.getShaderParameter(s,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(s));
   gl.attachShader(p,s);gl.deleteShader(s);
  }
  gl.linkProgram(p);
  if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p));
  let locations={};return {p,u:n=>locations[n]??(locations[n]=gl.getUniformLocation(p,n))};
 }
 const strokes=program(ribbonVertex,ribbonPixel);
 const depthPass=program(instancedVertex,cutout), pbr=program(instancedVertex,frag), effects=program(screen,post), lens=program(screen,blurShader), palette=program(screen,finish);
 let u;
 function use(o){gl.useProgram(o.p);u=o.u;}
 function tex(t,n,i){
  gl.activeTexture(gl.TEXTURE0+i);gl.bindTexture(T,t);gl.uniform1i(u(n),i);
 }
 function texture(w,h,fmt=gl.RGBA16F,depth=false,pixels=null,mips=false,wrap=false){
  const t=gl.createTexture();gl.bindTexture(T,t);
  gl.texImage2D(T,0,fmt,w,h,0,depth?gl.DEPTH_COMPONENT:gl.RGBA,depth?gl.UNSIGNED_INT:pixels?(pixels instanceof Uint16Array?gl.UNSIGNED_SHORT:pixels instanceof Float32Array?gl.FLOAT:gl.UNSIGNED_BYTE):gl.HALF_FLOAT,pixels);
  gl.texParameteri(T,gl.TEXTURE_WRAP_S,wrap?gl.REPEAT:gl.CLAMP_TO_EDGE);gl.texParameteri(T,gl.TEXTURE_WRAP_T,wrap?gl.REPEAT:gl.CLAMP_TO_EDGE);
  gl.texParameteri(T,gl.TEXTURE_MIN_FILTER,mips?gl.LINEAR_MIPMAP_LINEAR:depth?gl.NEAREST:gl.LINEAR);
  gl.texParameteri(T,gl.TEXTURE_MAG_FILTER,depth?gl.NEAREST:gl.LINEAR);
  if(mips)gl.generateMipmap(T);
  if(af&&mips&&pixels)gl.texParameterf(T,af.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(16,gl.getParameter(af.MAX_TEXTURE_MAX_ANISOTROPY_EXT)));
  return t;
 }
 const maps=world.maps,storage='RGBA16 UNORM';
 Q('format').textContent=storage;
 const unbound=texture(1,1,gl.RGBA8,false,new Uint8Array(4));
 const meshes=layout.objects.map(o=>{
  const vao=gl.createVertexArray();gl.bindVertexArray(vao);
  const page=world.buffers[o.block];
  gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());
  gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(page,...o.vertices),gl.STATIC_DRAW);
  for(let i=0;i<(o.stride>8?4:3);i++){
   gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,i===2?2:3,gl.FLOAT,false,4*o.stride,[0,12,24,32][i]);
  }
  const ix=new Uint32Array(page,...o.indices);
  const tri=gl.createBuffer();gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,tri);
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,ix,gl.STATIC_DRAW);
  const instances=gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER,instances);
  for(let j=0;j<8;j++){
   const attr=4+j;gl.enableVertexAttribArray(attr);
   gl.vertexAttribPointer(attr,j<4?3:4,gl.FLOAT,false,112,4*(j<4?3*j:12+(j-4)*4));
   gl.vertexAttribDivisor(attr,1);
  }
  if(o.wire){
   const lines=gl.createBuffer();gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,lines);
   gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,new Uint32Array(o.wire),gl.STATIC_DRAW);
   const strokesVAO=gl.createVertexArray();gl.bindVertexArray(strokesVAO);
   const vertices=new Float32Array(page,...o.vertices),v=new Float32Array(o.wire.length*8);
   o.wire.forEach((id,n)=>v.set(vertices.subarray(id*8,id*8+8),n*8));
   gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,v,gl.STATIC_DRAW);
   for(let i=0;i<6;i++){
    gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,i%3===2?2:3,gl.FLOAT,false,64,4*[0,3,6,8,11,14][i]);
    gl.vertexAttribDivisor(i,1);
   }
   return {vao,tri,instances,count:ix.length,ix,lines,lineCount:o.wire.length,strokesVAO};
  }
  return {vao,tri,instances,count:ix.length,ix};
 });
 gl.bindVertexArray(null);
 const frameData=startPhoenix(world.module);
 const sceneAt=f=>readShot(f,frameData);
 function target(w,h,count,hasDepth,mips){
  let f=gl.createFramebuffer();gl.bindFramebuffer(FB,f);
  let colors=[],out=[];
  for(let i=0;i<count;i++){
   let t=texture(w,h,gl.RGBA16F,false,null,mips&&i===0);colors.push(t);
   gl.framebufferTexture2D(FB,gl.COLOR_ATTACHMENT0+i,T,t,0);out.push(gl.COLOR_ATTACHMENT0+i);
  }
  let depth;
  if(hasDepth){
   depth=texture(w,h,gl.DEPTH_COMPONENT24,true);
   gl.framebufferTexture2D(FB,gl.DEPTH_ATTACHMENT,T,depth,0);
   if(!count){
    gl.texParameteri(T,gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE);gl.texParameteri(T,gl.TEXTURE_COMPARE_FUNC,gl.LESS);
    gl.texParameteri(T,gl.TEXTURE_MIN_FILTER,gl.LINEAR);gl.texParameteri(T,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
    gl.readBuffer(gl.NONE);
   }
  }
  gl.drawBuffers(out.length?out:[gl.NONE]);
  if(gl.checkFramebufferStatus(FB)!==gl.FRAMEBUFFER_COMPLETE)throw Error('无法创建渲染目标');
  return {f,colors,depth,w,h,clear(){gl.bindFramebuffer(FB,f);gl.viewport(0,0,w,h);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);},
   free(){gl.deleteFramebuffer(f);for(const t of colors)gl.deleteTexture(t);if(depth)gl.deleteTexture(depth);}};
 }
 const bloom=program(screen,bloomPass),flare=program(screen,ghosts),soft=program(screen,haloBlur);
 const distort=program(screen,distortion);
 const aaPass=program(screen,fxaa),mixLight=program(screen,combine),output=program(screen,chromatic);
 let all=[],shadow,scene,linear,focus,smoothed,aa,light,chain,ghost,blurred,graded;
 function resize(w){
  canvas.width=w;const h=canvas.height=w*9/16;
  for(const t of all)t.free();
  shadow=target(w,h,0,true,false);
  scene=target(w,h,3,true,true);
  const surface=(x=w,y=h,mip=false)=>target(x|0,y|0,1,false,mip);
  linear=surface();focus=surface();smoothed=surface();aa=surface();
  light=surface(w,h,true);
  chain=Array.from({length:6},(_,i)=>surface(w>>(1+(i>>1)),h>>[0,1,1,3,2,3][i]));
  ghost=linear;blurred=surface(w/4,h/8);
  graded=surface();
  all=[shadow,scene,linear,focus,smoothed,aa,light,...chain,blurred,graded];
 }
 // 与原引擎的 8×8 方格到单位圆采样一致。
 const points=[];
 for(let x=0;x<8;x++)for(let y=0;y<8;y++){
  const a=(x+.5)/4-1,b=(y+.5)/4-1,side=a*a>b*b;
  const r=side?a:b,phi=Math.PI/4*(side?b/a:2+a/b);
  points.push(r*Math.cos(phi)*9/16,r*Math.sin(phi));
 }
 function draw(frame,mode='all'){
  const shot=sceneAt(frame),wire=mode==='wire',onlyBG=mode==='bg',onlyCoin=mode==='coin';
  const cam=shot.camera||layout.camera;
  const proj=cam.slice(16,32),view=cam.slice(0,16),eye=cam.slice(32,35);
  const groups=shot.batches.filter(g=>{
   if(onlyBG&&!g.bg||onlyCoin&&g.bg)return false;
   if((g.id===11||g.id===12)&&g.data[11]>5.)return false;
   return true;
  });
  const casting=shot.lights[7]*shot.lights[11]>.01&&!onlyCoin&&!wire;
  for(const g of groups){
   const mesh=meshes[g.id];gl.bindBuffer(gl.ARRAY_BUFFER,mesh.instances);
   gl.bufferData(gl.ARRAY_BUFFER,g.data,gl.DYNAMIC_DRAW);
  }
  function geometry(isShadow){
   use(isShadow?depthPass:pbr);
   gl.uniform1i(u('shadowPass'),isShadow);gl.uniform4fv(u('lamps[0]'),shot.lights);
   gl.uniformMatrix4fv(u('proj'),false,proj);gl.uniformMatrix4fv(u('view'),false,view);
   gl.enable(gl.CULL_FACE);gl.cullFace(gl.FRONT);
   if(!isShadow){
    gl.uniform3fv(u('eye'),eye);gl.uniform1i(u('lightCount'),shot.count);
    
    tex(shadow.depth,'depthMap',2);tex(maps[7],'env',3);tex(maps[35],'topEnv',4);tex(maps[43],'baseEnv',5);
    gl.uniform1i(u('castShadow'),casting);gl.uniform1i(u('flatView'),wire);
   }
   for(const g of groups){
    const mesh=meshes[g.id],k=g.kind;
    const cull=layout.objects[g.id].shadowCull;
    if(isShadow&&!cull)continue;
    if(k===20&&!wire){
     use(strokes);gl.bindVertexArray(mesh.strokesVAO);
     gl.disable(gl.CULL_FACE);gl.enable(gl.BLEND);gl.blendFunc(gl.SRC_ALPHA,gl.ONE);
     gl.depthMask(false);gl.depthFunc(gl.LEQUAL);
     gl.uniformMatrix4fv(u('proj'),false,proj);gl.uniformMatrix4fv(u('view'),false,view);
     tex(maps[g.maps[0]],'anim',0);
     for(let j=0;j<g.data.length;j+=28){
      gl.uniform3fv(u('world[0]'),g.data.subarray(j,j+12));
      gl.uniform4fv(u('color'),g.data.subarray(j+12,j+16));
      gl.uniform4fv(u('widths'),g.data.subarray(j+16,j+20));
      gl.uniform2fv(u('control'),g.data.subarray(j+20,j+22));
      gl.drawArraysInstanced(gl.TRIANGLES,0,6,mesh.lineCount/2);
     }
     use(pbr);continue;
    }
    gl.uniform1i(u('kind'),k);
    tex(maps[g.maps[2]]||unbound,'emission',6);tex(maps[g.maps[4]]||unbound,'heightMap',7);
    if(!isShadow){
     gl.disable(gl.BLEND);gl.depthMask(true);gl.depthFunc(gl.LESS);
     gl.uniform1i(u('meshId'),g.id);
     tex(maps[g.maps[0]]||maps[47],'albedo',0);tex(maps[g.maps[1]]||unbound,'bump',1);
     gl.uniform1i(u('studio'),g.bg||g.id===172);
     if(k===5||k===20||[54,70,113,130,136].includes(g.id)){
      gl.enable(gl.BLEND);
      if(g.id===157)gl.blendFunc(gl.SRC_COLOR,gl.ONE_MINUS_SRC_COLOR);
      else gl.blendFunc(gl.SRC_ALPHA,gl.ONE);
      if(k===20)gl.depthFunc(gl.LEQUAL);
      gl.depthMask([54,70,105,113,130,136,160].includes(g.id));
     }
    }
    if(isShadow){
     if(cull===1)gl.disable(gl.CULL_FACE);
     else {gl.enable(gl.CULL_FACE);gl.cullFace(cull===2?gl.BACK:gl.FRONT);}
    }else if(wire||k===20||[5,55,76,82,83,84,133,137,141,142,150,151,153,161,191,193,194,195,196].includes(g.id))gl.disable(gl.CULL_FACE);
    else gl.enable(gl.CULL_FACE);
    gl.bindVertexArray(mesh.vao);
    const edge=wire||k===20;
    if(edge&&!mesh.lines){
     const idx=mesh.ix,edges=new Uint32Array(idx.length*2);
     for(let j=0;j<idx.length;j+=3){
      const i=2*j;edges[i]=edges[i+5]=idx[j];edges[i+1]=edges[i+2]=idx[j+1];edges[i+3]=edges[i+4]=idx[j+2];
     }
     mesh.lines=gl.createBuffer();gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,mesh.lines);
     gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,edges,gl.STATIC_DRAW);
    }
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,edge?mesh.lines:mesh.tri);
    gl.drawElementsInstanced(edge?gl.LINES:gl.TRIANGLES,edge?(mesh.lineCount||mesh.count*2):mesh.count,gl.UNSIGNED_INT,0,g.data.length/28);
   }
   gl.depthFunc(gl.LESS);gl.disable(gl.BLEND);gl.disable(gl.CULL_FACE);gl.depthMask(true);
  }
  gl.enable(gl.DEPTH_TEST);gl.depthFunc(gl.LESS);
  shadow.clear();if(casting)geometry(true);
  scene.clear();geometry(false);
  gl.bindVertexArray(null);gl.disable(gl.DEPTH_TEST);

  const tri=()=>gl.drawArrays(gl.TRIANGLES,0,3);
  function mip(t){gl.bindTexture(T,t);gl.generateMipmap(T);}
  const tick=shot.tick;
  linear.clear();mip(scene.colors[0]);
  use(effects);tex(scene.colors[0],'src',0);tex(scene.depth,'depth',1);tex(scene.colors[1],'normals',2);
  tex(scene.colors[2],'properties',3);
  gl.uniform3fv(u('energy'),wire||!shot.lightBasis?[0,0,0]:shot.radiance);
  if(shot.lightBasis){
   gl.uniformMatrix3fv(u('lightBasis'),false,shot.lightBasis);
   gl.uniform3f(u('lightPoint'),shot.area[0]-eye[0],shot.area[1]-eye[1],shot.area[2]-eye[2]);
  }
  gl.uniform2f(u('focal'),proj[0],proj[5]);gl.uniform2f(u('plane'),proj[10],proj[14]);
  gl.uniform1i(u('opening'),tick<5461);
  gl.uniform1i(u('striped'),shot.stripes&&!wire&&!onlyCoin);gl.uniform3fv(u('dof'),shot.fog);tri();
  const transition=shot.fx(120);
  const shift=mode==='all'&&transition[12]!==0;
  use(lens);gl.uniform1i(u('transition'),!!shift);gl.uniform2fv(u('samples[0]'),points);tex(scene.depth,'depth',1);
  focus.clear();tex(linear.colors[0],'src',0);gl.uniform1i(u('refine'),false);tri();
  smoothed.clear();tex(focus.colors[0],'src',0);gl.uniform1i(u('refine'),true);tri();
  if(shift){
   linear.clear();use(distort);
   tex(smoothed.colors[0],'src',0);tex(maps[transition[15]]||maps[90],'pattern',1);tex(maps[shot.flash?.map||90],'flash',2);
   gl.uniform2f(u('power'),transition[0],transition[1]);gl.uniform1i(u('additive'),transition[12]===3);
   gl.uniform4fv(u('tint'),shot.flash?.tint||[0,0,0,0]);tri();
  }
  aa.clear();use(aaPass);tex((shift?linear:smoothed).colors[0],'src',0);tex(maps[2],'mask',1);
  gl.uniform1i(u('enabled'),Q('aa').value!=='off');tri();
  const bloomParams=shot.bloom,flareParams=shot.flare;
  const isolate=mode!=='all';
  if(!isolate){
   use(bloom);
   gl.uniform2f(u('thresholdGain'),bloomParams[2],bloomParams[3]);
   for(let i=0;i<6;i++){
    chain[i].clear();
    tex((i?chain[i-1]:aa).colors[0],'src',0);
    gl.uniform1i(u('firstPass'),i===0);
    gl.uniform2f(u('axis'),i%2?0:bloomParams[0],i%2?bloomParams[1]:0);tri();
   }
   light.clear();use(mixLight);gl.uniform1i(u('attenuate'),shot.fx(106)[13]===4);
   tex(aa.colors[0],'src',0);tex(chain[5].colors[0],'bright',1);
   gl.uniform3fv(u('tint'),shot.fx(106).subarray(4,7));
   tri();
   ghost.clear();mip(light.colors[0]);use(flare);tex(light.colors[0],'src',0);
   gl.uniform3fv(u('factors'),flareParams);tri();
   use(soft);gl.uniform2fv(u('samples[0]'),points);
   for(let i=0;i<3;i++){
    (i===1?ghost:i===2?focus:blurred).clear();tex((i===1?blurred:ghost).colors[0],'src',0);
    gl.uniform1i(u('disc'),i===1);gl.uniform1f(u('radius'),[.1,.2,.02][i]*flareParams[0]);tri();
   }
  }
  graded.clear();use(palette);
  tex((isolate?aa:light).colors[0],'src',0);tex(maps[26],'lut',1);
  tex(focus.colors[0],'ghostMap',2);
  gl.uniform1f(u('power'),isolate?0:shot.fx(113)[1]);
  const grain=shot.fx(80);
  gl.uniform4fv(u('grain'),grain.subarray(0,4));
  gl.uniform1f(u('grainTime'),grain[14]);
  gl.uniform1i(u('lateGrain'),grain[0]>.9);
  tex(maps[0],'logo',3);tex(maps[1],'border',4);
  gl.uniform4fv(u('overlay'),shot.overlay);gl.uniform1i(u('isolate'),isolate);
  tri();
  gl.bindFramebuffer(FB,null);gl.viewport(0,0,canvas.width,canvas.height);
  use(output);tex(graded.colors[0],'src',0);tri();
  return shot.instances;
 }
 function snapshot(f,mode){
  const groups=sceneAt(f).batches.filter(g=>{
   if(mode==='bg'&&!g.bg||mode==='coin'&&g.bg)return false;
   return !((g.id===11||g.id===12)&&g.data[11]>5.);
  });
  return {groups,source:o=>Array.isArray(o)?world.read(maps[o[0]],o[1],o[2]).buffer:world.buffers[o.block]};
 }
 return {gl,resize,draw,snapshot,storage};
}
