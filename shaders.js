// Clean Slate · Coin. GLSL ES 3.00 adaptation of the visual material graph.
const common=`#version 300 es
precision highp float;
precision highp int;
precision highp sampler2D;
precision highp sampler2DShadow;
#define PI 3.14159265359
float sat(float x){return clamp(x,0.,1.);}
`;
const frag=common+`
in vec3 P,N0,lightPos;
in vec2 uv;
uniform vec3 eye;
flat in vec4 params,misc,control;
uniform int kind,meshId,lightCount;
uniform sampler2D emission;


#define blur misc.x

uniform vec4 lamps[30];

uniform bool castShadow,studio,flatView;
uniform sampler2D albedo,bump,env,topEnv,baseEnv;
uniform sampler2DShadow depthMap;
layout(location=0) out vec4 lit;
layout(location=1) out vec4 vectors;
layout(location=2) out vec4 surface;
float shadow(){
 if(!castShadow)return 1.;
 float s=0.;
 for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++)
  s+=texture(depthMap,lightPos+vec3(vec2(i,j)*.02*blur,-.01*(params.w-.5)));
 return s*.04;
}
vec3 perturb(vec3 n,vec3 map){
 vec3 a=dFdx(P),b=-dFdy(P),p=cross(b,n),q=cross(n,a);
 vec2 u=dFdx(uv),v=-dFdy(uv);
 vec3 T=p*u.x+q*v.x,B=p*u.y+q*v.y;
 return normalize((map.x*T+map.y*B)*inversesqrt(max(1e-20,max(dot(T,T),dot(B,B))))+map.z*n);
}
float modulate(float v,float m){float p=127./255.;return m<=p?v*m/p:mix(v,1.,(m-p)/(1.-p));}
float G(float c,float k){return c/(c*(1.-k)+k);}
float D(float a2,float nh){float z=nh*nh*(a2-1.)+1.;return a2/(PI*z*z);}
vec3 fresnel(vec3 f,float c){return mix(f,vec3(1.),pow(1.-sat(c),5.));}
vec2 decube(vec3 v){
 vec3 a=abs(v);float m=max(max(a.x,a.y),a.z);
 return .5+.5*(a.z==m?v.xy:a.y==m?v.xz:v.zy)/m;
}
float radical(int i){
 uint b=uint(i);
 b=((b&85u)<<1u)|((b&170u)>>1u);
 b=((b&51u)<<2u)|((b&204u)>>2u);
 b=((b&15u)<<4u)|((b&240u)>>4u);
 return float(b)/256.;
}
vec3 environment(vec3 n,vec3 v,vec3 f0,vec3 base,float rough,float metal,float k){
 vec3 result=(1.-fresnel(f0,dot(normalize(v+n),v)))*(1.-metal)*base*textureLod(env,vec2(.5),8.).rgb/PI;
 vec3 x=normalize(cross(n,abs(n.z)<.999?vec3(0,0,1):vec3(1,0,0)));
 mat3 frame=mat3(x,normalize(cross(x,n)),n);
 float nv=sat(dot(n,v))+.0001,g=G(nv,k);
 float r4=rough*rough*rough*rough;
 int samples=studio?12:64;
 for(int i=0;i<64;i++){
  if(i>=samples)break;
  float xi=radical(i), phi=2.*PI*float(i)/float(samples);
  float ct=sqrt((1.-xi)/(1.+(r4-1.)*xi));
  vec3 h=frame*vec3(vec2(cos(phi),sin(phi))*sqrt(max(0.,1.-ct*ct)),ct);
  vec3 l=reflect(-v,h);
  float nl=sat(dot(n,l)),nh=sat(dot(n,h)),vh=sat(dot(v,h));
  if(nl<=0.||nh<=0.)continue;
  float pdf=D(rough*rough,nh)*nh/(4.*vh);
  float lod=max(.5*log2((6.*256.*256.)/(4.*PI*64.*pdf)),0.);
  vec2 st=decube(l);
  vec3 c=abs(l.y)>=max(abs(l.x),abs(l.z))?(l.y>0.?textureLod(topEnv,st,lod):textureLod(baseEnv,st,lod)).rgb:textureLod(env,st,lod).rgb;
  result+=c*fresnel(f0,vh)*g*G(nl,k)*vh/(nh*nv*float(samples));
 }
 return result;
}
void main(){
 vec4 b=texture(albedo,uv),m=texture(bump,uv);
 vec3 rawNormal=length(N0)>.00000001?normalize(N0):vec3(0.,0.,1.);
 vec3 dir=normalize(eye-P);
 if(kind==13||kind==5||kind==20){
  vec4 result;
  if(kind==13){
   float f=sat(dot(dir,rawNormal));
   result=vec4(mix(params.rgb,vec3(params.a,misc.xy),pow(max(f,.0001),max(misc.z,.001))),1.);

  }else if(kind==5){
   if(params.x>b.a*255./256.)discard;
   result=b*misc;
   
  }else{
   if(control.x<b.r*.95)discard;
   result=vec4(params.rgb,(meshId==10?.12:.94)*params.a);
  }
  lit=flatView?vec4(.6,.8,1.,1.):result;
  vectors=meshId==130?vec4(0.):vec4(rawNormal,1.);surface=vec4(0.);
  return;
 }
 vec4 em=texture(emission,uv);
 if(misc.y<em.a)discard;
 vec3 tint=kind==1?vec3(1.):vec3(misc.zw,control.x);
 vec3 base=b.rgb*tint;
 float rough=max(.036,modulate(m.w,params.x)),metal=modulate(b.w,params.y);
 if(kind==1)rawNormal=normalize(cross(dFdx(P),dFdy(P)));
 vec3 n=perturb(rawNormal,dot(m.rgb,m.rgb)>0.?m.xyz*2.-1.:vec3(0.,0.,1.));
 if(params.z>.5&&dot(n,dir)<0.)n=-n;
 vec3 v=normalize(eye-P),f0=mix(vec3(.04),base,metal);
 float nv=sat(dot(n,v)),k=(rough+1.)*(rough+1.)/8.;
 vec3 color=em.rgb;
 float s=shadow();
 for(int i=0;i<5;i++){
  if(i>=lightCount)break;
  vec4 p=lamps[6*i];
  vec3 ray=p.xyz-P*p.w,l=normalize(ray),h=normalize(l+v);
  vec3 radiance=lamps[6*i+2].rgb/(p.w==0.?1.:dot(ray,ray));
  if(p.w>.5&&lamps[i*6+5].y>0.){
   float k0=lamps[i*6+5].y;
   radiance*=pow(sat((-dot(lamps[i*6+4].xyz,l)-k0)/max(1.-k0,.0001)),lamps[i*6+5].x);
  }
  float nl=sat(dot(n,l)),d=D(pow(rough,4.),sat(dot(n,h)));
  vec3 f=fresnel(f0,dot(h,v)),kd=(1.-f)*(1.-metal);
  vec3 spec=d*G(nv,k)*G(nl,k)*f/max(4.*nv*nl,.001);
  color+=(kd*base/PI+spec)*radiance*nl*(i==0?s:1.);
 }
 surface=vec4(base,metal);
 if(flatView)color=vec3(.08,.24,.34)+.25*n;
 else color+=environment(n,v,f0,base,rough,metal,k);
 lit=vec4(clamp(color,vec3(0.),vec3(5000.)),1.);
 vectors=vec4(n,rough);
}`;
const screen=common+`
out vec2 st;
void main(){
 vec2 a=vec2((gl_VertexID<<1)&2,gl_VertexID&2);
 st=a;gl_Position=vec4(a*2.-1.,0.,1.);
}`;
