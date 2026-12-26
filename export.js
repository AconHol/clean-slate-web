// Decompose a sheared world basis as two transforms. Orthogonal columns are
// legal in a glTF matrix. A right-side Jacobi rotation preserves each vertex.
function placeNode(doc,mesh,name,m){
 const x=[Array.from(m.slice(0,3)),Array.from(m.slice(3,6)),Array.from(m.slice(6,9))];
 const v=[[1,0,0],[0,1,0],[0,0,1]];
 const dot=(a,b)=>a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
 const matrix=(a,p)=>[...a[0],0,...a[1],0,...a[2],0,...p,1];
 const shift=Array.from(m.slice(9,12));
 let changed=false;
 for(let pass=0;pass<14;pass++){
  let done=true;
  for(const [i,j] of [[0,1],[0,2],[1,2]]){
   const aa=dot(x[i],x[i]),bb=dot(x[j],x[j]),ab=dot(x[i],x[j]);
   if(Math.abs(ab)<=Math.sqrt(aa*bb)*(pass===0?1e-7:1e-13))continue;
   done=false;changed=true;
   const angle=.5*Math.atan2(2*ab,bb-aa);
   const c=Math.cos(angle),s=Math.sin(angle);
   for(const a of [x,v])for(let k=0;k<3;k++){
    const l=a[i][k],r=a[j][k];
    a[i][k]=l*c-r*s;a[j][k]=l*s+r*c;
   }
  }
  if(done)break;
 }
 const raw=Array.from(m);
 let node={mesh,name,matrix:matrix(x,shift),extras:{sourceMatrix3x4:raw}};
 if(x.some(axis=>dot(axis,axis)<1e-20)){
  node={name,mesh,translation:shift,scale:[0,0,0],extras:{sourceMatrix3x4:raw}};
 }else if(changed){
  const rotation=v.map((_,j)=>v.map(column=>column[j]));
  const child=doc.nodes.push({mesh,name:name+' · local',matrix:matrix(rotation,[0,0,0])})-1;
  node.children=[child];delete node.mesh;
 }
 doc.scenes[0].nodes.push(doc.nodes.push(node)-1);
}
function tangentSpace(pos,norm,uv,faces){
 const n=pos.length/3,du=new Float32Array(pos.length),dv=new Float32Array(pos.length),out=new Float32Array(n*4);
 for(let i=0;i<faces.length;i+=3){
  const a=faces[i],b=faces[i+1],c=faces[i+2];
  const u1=uv[2*b]-uv[2*a],u2=uv[2*c]-uv[2*a],v1=uv[2*b+1]-uv[2*a+1],v2=uv[2*c+1]-uv[2*a+1],det=u1*v2-u2*v1;
  if(Math.abs(det)<1e-12)continue;
  for(let j=0;j<3;j++){
   const x=pos[b*3+j]-pos[a*3+j],y=pos[c*3+j]-pos[a*3+j];
   const t=(x*v2-y*v1)/det,r=(y*u1-x*u2)/det;
   for(let k=i;k<i+3;k++){du[3*faces[k]+j]+=t;dv[3*faces[k]+j]+=r;}
  }
 }
 for(let i=0;i<n;i++){
  const j=i*3,nx=norm[j],ny=norm[j+1],nz=norm[j+2],l=nx*du[j]+ny*du[j+1]+nz*du[j+2];
  let x=du[j]-nx*l,y=du[j+1]-ny*l,z=du[j+2]-nz*l,len=Math.hypot(x,y,z);
  if(len<1e-9){if(Math.abs(nx)>.7){x=-ny;y=nx;z=0;}else{x=0;y=-nz;z=ny;}len=Math.hypot(x,y,z);}
  const sign=(ny*z-nz*y)*dv[j]+(nz*x-nx*z)*dv[j+1]+(nx*y-ny*x)*dv[j+2];
  out.set([x/len,y/len,z/len,sign<0?-1:1],4*i);
 }
 return out;
}
// Static scene export. Keep original UVs, convert the D3D triangle winding to glTF.
async function buildGLB(groups,source,tick){
 const doc={asset:{version:'2.0',generator:'Clean Slate / WebGL scene exporter',copyright:'Visual assets © Conspiracy 2021'},scene:0,scenes:[{name:'Clean Slate · '+tick,nodes:[]}],nodes:[],meshes:[],buffers:[{}],bufferViews:[],materials:[],accessors:[],images:[],textures:[],extras:{tick,rate:120,source:'https://github.com/ConspiracyHu/apEx-public',license:'https://creativecommons.org/licenses/by-nc/4.0/',modifications:'Repacked geometry, approximated PBR materials and affine pose'}};
 const chunks=[],textures=new Map(),models=new Map();
 const clamp=x=>Math.min(1,Math.max(0,x));
 let off=0;
 function view(arr,target){
  const v={buffer:0,byteOffset:off,byteLength:arr.byteLength};
  if(target)v.target=target;
  const pad=(4-arr.byteLength%4)%4;chunks.push(arr,new Uint8Array(pad));off+=arr.byteLength+pad;
  return doc.bufferViews.push(v)-1;
 }
 function accessor(a,type,box=false){
  const d=type==='SCALAR'?1:type==='VEC2'?2:type==='VEC4'?4:3;
  const item={bufferView:view(a,d===1?34963:34962),type,count:a.length/d,componentType:d===1?5125:5126};
  if(box){
   item.min=[Infinity,Infinity,Infinity];item.max=[-Infinity,-Infinity,-Infinity];
   for(let i=0;i<a.length;i++){const j=i%3;item.min[j]=Math.min(item.min[j],a[i]);item.max[j]=Math.max(item.max[j],a[i]);}
  }
  return doc.accessors.push(item)-1;
 }
 const lut=Array.from({length:256},(_,k)=>{const x=k/255;return Math.round(255*(x<=.0031308?12.92*x:1.055*x**(1/2.4)-.055));});
 function texels(id){
  const m=layout.textures[id];
  if(!m)return null;
  const [w,h,b,n]=m.slice(-4);
  return {w,h,rgba:Uint8Array.from(new Uint16Array(source(m),b,n),v=>Math.round(v/257))};
 }
 async function picture(a,b,kind){
  const key=a+'/'+b+'/'+kind;
  if(textures.has(key))return textures.get(key);
  const t=texels(a),u=texels(b);
  const width=Math.max(t?.w||1,u?.w||1),height=Math.max(t?.h||1,u?.h||1);
  const canvas=document.createElement('canvas');canvas.width=width;canvas.height=height;
  const ctx=canvas.getContext('2d'),img=ctx.createImageData(width,height),pixels=img.data;
  for(let y=0,p=0;y<height;y++)for(let x=0;x<width;x++,p+=4){
   const i=t?4*(Math.floor(y*t.h/height)*t.w+Math.floor(x*t.w/width)):0;
   if(kind==='mr'){
    const j=u?4*(Math.floor(y*u.h/height)*u.w+Math.floor(x*u.w/width)):0;
    pixels[p]=255;pixels[p+1]=u?u.rgba[j+3]:255;pixels[p+2]=t?t.rgba[i+3]:0;
   }else for(let c=0;c<3;c++){
    const v=t.rgba[i+c];pixels[p+c]=kind==='color'?lut[v]:v;
   }
   pixels[p+3]=255;
  }
  ctx.putImageData(img,0,0);
  const png=await new Promise(resolve=>canvas.toBlob(resolve,'image/png'));
  const bufferView=view(new Uint8Array(await png.arrayBuffer()));
  const sourceIndex=doc.images.push({bufferView,mimeType:'image/png',name:key})-1;
  const result={index:doc.textures.push({source:sourceIndex})-1};
  textures.set(key,result);return result;
 }
 for(const g of groups){
  const o=layout.objects[g.id],buf=source(o),stride=o.stride||8;
  const v=new Float32Array(buf,...o.vertices),n=v.length/stride;
  const pos=new Float32Array(n*3),norm=new Float32Array(n*3),uv=new Float32Array(n*2);
  for(let j=0;j<n;j++){
   const p=j*stride;
   let x=v[p+3],y=v[p+4],z=v[p+5];
   const len=Math.hypot(x,y,z);
   if(len>1e-10){x/=len;y/=len;z/=len;}else{x=0;y=1;z=0;}
   norm.set([x,y,z],3*j);pos.set(v.subarray(p,p+3),3*j);uv.set(v.subarray(p+6,p+8),2*j);
  }
  const src=whole?new Uint32Array(buf,...o.indices):new Uint16Array(buf,...o.indices);
  const faces=new Uint32Array(src);
  for(let i=0;i<faces.length;i+=3){const k=faces[i+1];faces[i+1]=faces[i+2];faces[i+2]=k;}
  const indices=accessor(faces,'SCALAR');
  const attributes={POSITION:accessor(pos,'VEC3',true),NORMAL:accessor(norm,'VEC3'),TEXCOORD_0:accessor(uv,'VEC2')};
  const [a,b]=g.maps;
  if([1,2].includes(g.kind)&&layout.textures[b]&&b!==36)attributes.TANGENT=accessor(tangentSpace(pos,norm,uv,faces),'VEC4');
  const name=o.name||(g.id===11?'striped':g.id===12?'solid':'Mesh '+g.id);
  for(let j=0;j<g.data.length;j+=28){
   const m=g.data.subarray(j,j+12),p=g.data.subarray(j+12,j+28);
   const key=g.id+'-'+Array.from(p).join(',');
   if(!models.has(key)){
    const tint=g.kind===2?p.subarray(6,9):g.kind===5?p.subarray(4,7):g.kind===13?p.subarray(0,3):[1,1,1];
    const props={baseColorFactor:[...Array.from(tint,clamp),1],metallicFactor:0,roughnessFactor:.6};
    const mat={name,pbrMetallicRoughness:props,doubleSided:true,extras:{phoenixParameters:Array.from(p),operators:Array.from(g.maps)}};
    if(layout.textures[a])props.baseColorTexture=await picture(a,-1,'color');
    if([1,2].includes(g.kind)){
     props.metallicFactor=clamp(p[1]*255/127);props.roughnessFactor=clamp(p[0]*255/127);
     if(layout.textures[b]&&b!==36)mat.normalTexture=await picture(b,-1,'normal');
     if(layout.textures[a]||layout.textures[b])props.metallicRoughnessTexture=await picture(a,b,'mr');
    }
    const material=doc.materials.push(mat)-1;
    models.set(key,doc.meshes.push({name,primitives:[{indices,attributes,material}]})-1);
   }
   placeNode(doc,models.get(key),name+' · '+(j/28+1),m);

  }
 }
 if(!doc.images.length){delete doc.images;delete doc.textures;}
 doc.cameras=[{name:'Phoenix',type:'perspective',perspective:{aspectRatio:16/9,yfov:2*Math.atan(1/layout.camera[21]),znear:.01,zfar:2000}}];
 doc.scenes[0].nodes.push(doc.nodes.push({name:'Camera',camera:0,translation:layout.camera.slice(32,35)})-1);
 doc.buffers[0].byteLength=off;
 const json=new TextEncoder().encode(JSON.stringify(doc)),pad=(4-json.length%4)%4;
 const header=new Uint32Array([0x46546c67,2,28+json.length+pad+off,json.length+pad,0x4E4F534A]);
 return new Blob([header,json,new Uint8Array(pad).fill(32),new Uint32Array([off,0x004E4942]),...chunks],{type:'model/gltf-binary'});
}
