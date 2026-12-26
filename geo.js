// Phoenix returns a frame packet and a per-draw material table in WASM memory.
function readShot(frame,frameData){
 const {ints,floats,materials,fx}=frameData(frame),ptr=0;
 if(ints[ptr]!==-1||ints[ptr+1]!==frame)throw Error('时间索引与场景记录不一致');
 const shot={fx:(pass)=>fx.subarray(16*pass,16*pass+16),tick:frame,fog:[.056488,.10712,.5],overlay:[0,0,0,0],stripes:false,bloom:[.094118,.15294,.96078,.039216],flare:[.15686,0.,.40784],lights:new Float32Array(120),batches:[],instances:0,area:[0,0,0,0],radiance:[0,0,0],count:0};
 const groups=new Map();
 let p=ptr+2;
 while(p<ints.length&&ints[p]!==-1){
  const tag=ints[p++];
  if(tag===-2){
   const scene=ints[p++],count=ints[p++];shot.camera=floats.subarray(p,p+36);p+=36;
   if(count){shot.lights.set(floats.subarray(p,p+120));shot.count=count;}
   p+=192;
  }else if(tag===-3){
   const id=ints[p++],map=ints[p++];
   if(id===7)shot.fog=floats.subarray(p+6,p+9);
   if(id===15)shot.stripes=true;
   if(id===19&&(map===90||map===91))shot.flash={map,tint:floats.subarray(p+6,p+10)};
   if(id===19&&[0,1,44].includes(map))shot.overlay[map===44?2:map]=floats[p+9];
   if(id===10){shot.bloom=[floats[p],floats[p+1],floats[p+4],floats[p+5]];shot.overlay[3]=floats[p+4];}
   if(id===11)shot.flare=floats.subarray(p,p+3);
   p+=12;
  }else{
   const a=tag*24,mesh=materials.i[a+7],tech=materials.i[a+5];
   if(tech===0){
    shot.lightBasis=floats.slice(p,p+9);shot.area=[floats[p+9],floats[p+10],floats[p+11],Math.hypot(floats[p],floats[p+1],floats[p+2])*.5];
    shot.radiance=materials.f.subarray(a+8,a+11);
   }else if(tech!==6){
    let group=groups.get(mesh);
    if(!group){
     group={id:mesh,kind:tech,maps:materials.i.subarray(a,a+5),data:[],bg:mesh===11||mesh===12||mesh===10};
     groups.set(mesh,group);
    }
    group.data.push(p,a+8);
    shot.instances++;
   }
   p+=12;
  }
 }
 // 先绘制不透明物体，然后绘制透明的贴图层。
 for(const group of groups.values()){
  let j=0;
  const values=new Float32Array(14*group.data.length);
  for(let i=0;i<group.data.length;i+=2){
   const m=group.data[i],a=group.data[i+1];
   values.set(floats.subarray(m,m+12),j);
   values.set(materials.f.subarray(a,a+16),j+12);
   j+=28;
  }
  group.data=values;shot.batches.push(group);
 }
 function order(g){return g.kind===20?3:g.kind===5?2:g.id===131?1:0;}
 shot.batches.sort((a,b)=>order(a)-order(b));
 return shot;
}
const instancedVertex=common+`
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec2 coord;
layout(location=3) in vec3 offsetCoord;
layout(location=4) in vec3 a;
layout(location=5) in vec3 b;
layout(location=6) in vec3 c;
layout(location=7) in vec3 origin;
layout(location=8) in vec4 u0;
layout(location=9) in vec4 u1;
layout(location=10) in vec4 u2;
layout(location=11) in vec4 u3;
uniform mat4 view,proj;
uniform vec4 lamps[30];
uniform int kind;
uniform bool shadowPass;
uniform sampler2D heightMap;
out vec3 P,N0,lightPos;
out vec2 uv;
flat out vec4 params,misc,control;
void main(){
 params=u0;misc=u1;control=u2;
 vec3 v=position;
 uv=coord;
 if(kind==1){
  float f=textureLod(heightMap,offsetCoord.xy+u2.xy,0.).r;
  v+=f*(1.-offsetCoord.z)*(vec3(u2.zw,u3.x)+normalize(normal)*u3.y);
  if(!shadowPass)uv+=u1.zw;
 }
 mat3 world=mat3(a,b,c);
 P=world*v+origin;
 vec3 r=cross(b,c),s=cross(c,a),q=cross(a,b);
 N0=kind==13?world*normal:mat3(r,s,q)*normal*sign(dot(a,r));
 vec3 z=normalize(lamps[0].xyz),x=normalize(cross(vec3(0,1,0),z)),y=cross(z,x);
 vec3 rel=P-lamps[4].xyz;
 vec3 ls=vec3(2.*dot(x,rel)/max(lamps[1].w,.001),2.*dot(y,rel)/max(lamps[2].w,.001),-dot(z,rel)*.01);
 lightPos=vec3(ls.xy*.5+.5,ls.z);
 vec4 clip=shadowPass?vec4(ls,1.):proj*view*vec4(P,1.);
 gl_Position=vec4(clip.xy,clip.z*2.-clip.w,clip.w);
}`;
const cutout=common+`
in vec2 uv;
flat in vec4 misc;
uniform sampler2D emission;
void main(){if(texture(emission,uv).a>misc.y)discard;}`;
// 将 Phoenix 的每条边展开为两个三角形，以保留宽度、边缘衰减及生长动画。
const ribbonVertex=common+`
layout(location=0) in vec3 p0;
layout(location=1) in vec3 n0;
layout(location=2) in vec2 uv0;
layout(location=3) in vec3 p1;
layout(location=4) in vec3 n1;
layout(location=5) in vec2 uv1;
uniform mat4 view,proj;
uniform vec3 world[4];
uniform sampler2D anim;
uniform vec4 widths;
uniform vec2 control;
out float side;
flat out float coverage;
vec4 project(vec3 p,vec3 n){
 mat3 basis=mat3(world[0],world[1],world[2]);
 vec3 pos=basis*p+world[3];
 vec3 normal=normalize(basis*n+world[3]);
 return proj*view*vec4(pos+normal*control.y,1.+control.y);
}
void main(){
 float t=(textureLod(anim,uv0,0.).x+textureLod(anim,uv1,0.).x)*.475;
 coverage=sat((control.x-t)*20.);
 vec4 a=project(p0,n0),b=mix(a,project(p1,n1),coverage);
 vec2 dir=b.xy/b.w-a.xy/a.w;
 vec2 off=vec2(-dir.y,dir.x)*(.05*widths.x/max(length(dir),1.e-9));
 int k=gl_VertexID;
 side=(k==0||k==3||k==5)?1.:-1.;
 vec4 p=(k==0||k==1||k==3)?a:b;
 gl_Position=vec4(p.xy+side*off*p.w,p.z*2.-p.w,p.w);
}`;
const ribbonPixel=common+`
in float side;
flat in float coverage;
uniform vec4 color,widths;
layout(location=0) out vec4 lit;
layout(location=1) out vec4 vectors;
layout(location=2) out vec4 surface;
void main(){
 float weight=pow(max(0.,1.-abs(side)),1.+widths.y*30.);
 if(weight<=1./255.)discard;
 lit=color*(weight*coverage*(1.+widths.z*10.));
 vectors=vec4(0.);surface=vec4(0.);
}`;
