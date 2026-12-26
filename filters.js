// Port of the 28 Phoenix filters in the supplied Clean Slate shader stream.
// Input surfaces use D3D row order. Raster row zero is also texture row zero.
const filterVS=`#version 300 es
void main(){gl_Position=vec4(vec2((gl_VertexID<<1)&2,gl_VertexID&2)*2.-1.,0.,1.);}`;
const filterHead=`#version 300 es
precision highp float;
precision highp int;
precision highp sampler2D;
uniform sampler2D A,B,C;
uniform vec4 m,s,u,v;
uniform vec2 invSize;
layout(location=0) out vec4 dst;
#define PI 3.141592653589793
vec4 randTex(vec2 p){
 vec2 q=p*256.*(max(1.,m.x)*(1.+m.y));
 return texelFetch(B,ivec2(mod(q,256.)),0);
}
float box(vec2 p,vec4 bounds){
 bounds.xz-=floor(bounds.x);
 vec2 q=p+vec2(1.,0.);
 return (all(greaterThan(p,bounds.xy))&&all(lessThan(p,bounds.zw)))||
        (all(greaterThan(q,bounds.xy))&&all(lessThan(q,bounds.zw)))?1.:0.;
}
vec2 decal(vec2 p,vec4 data){
 float a=sin(data.w*6.),b=cos(data.w*6.);
 vec2 d=(p-data.xy)/mix(s.y,s.z,data.z);
 return clamp(vec2(d.x*b-d.y*a,d.y*b+d.x*a)+.5,0.,1.);
}
vec4 cubic(vec4 a,vec4 b,vec4 c,vec4 d,float t){
 vec4 e=d-c-(a-b);
 return ((e*t+(a-b-e))*t+(c-a))*t+b;
}
void main(){
 vec2 p=gl_FragCoord.xy*invSize;
 int k=int(s.x*256.);
 vec4 a=texture(A,p);
`;
const filterBodies=[
 // 0 separable blur, three passes per axis
 `vec2 dir=m.x<2.5?vec2(s.x,0.):vec2(0.,s.y);
  vec2 f=dir*-.5;dst=vec4(0.);
  for(int i=0;i<24;i++){dst+=texture(A,p+f);f+=dir/24.;}dst/=24.;`,
 `dst=mix(s,u,a[int(v.x*256.)]);`,
 `vec4 b=texture(B,p);dst=a+b;
  if(k==1)dst=a-b;
  if(k==2)dst=a*b;
  if(k==3)dst=a*(1.-b.w)+b*b.w;
  if(k==4)dst=min(a,b);
  if(k==5)dst=max(a,b);
  if(k==6)dst=a/(1.-b);
  if(k==7)dst=1.-(1.-a)/b;
  if(k==8)dst=1.-(1.-a)*(1.-b);
  if(k==9)dst=mix(1.-2.*(1.-a)*(1.-b),2.*a*b,lessThan(a,vec4(.5)));`,
 `dst=vec4(textureLod(B,vec2(a.x,0.),0.).x,textureLod(B,vec2(a.y,0.),0.).y,
           textureLod(B,vec2(a.z,0.),0.).z,textureLod(B,vec2(a.w,0.),0.).w);`,
 `float theta=texture(B,p)[k]*PI*2.;vec2 d=vec2(cos(theta),sin(theta));
  dst=vec4(0.);for(int i=1;i<21;i++)dst+=texture(A,p+d*float(i)*s.y*.03);dst/=(21.-1.);`,
 `dst=vec4(1.+(s.y-length((p-.5)/(s.zw*s.x)))/(s.x-s.y));`,
 `vec2 d=abs(p-.5);float t=0.;
  if(k==0)t=1.-length(d)*2./sqrt(2.);
  if(k==1)t=1.-max(d.x,d.y)*2.;
  if(k==2)t=p.x;if(k==3)t=p.y;if(k==4)t=1.-abs(1.-p.x*2.);if(k==5)t=1.-abs(1.-p.y*2.);
  dst=vec4(t);`,
 `dst=1.-a;`,
 `dst=texture(A,p*(s.xy*255.));`,
 `dst=texture(A,p+texture(B,p)[k]*s.yz);`,
 `vec2 q=.5-abs(p-.5);dst=texture(A,s.x>0.?vec2(p.x,q.y):vec2(q.x,p.y));`,
 `dst=mix(a,texture(B,p),s.x);`,
 `dst=mix(a,texture(B,p),texture(C,p)[k]);`,
 // 13 multi-octave value noise
 `int octave=int(m.x+.5-(s.x*255.-1.));float t=exp2(-m.x-2.);
  vec2 f=mod(p,t),q=p-f;f/=t;
  if(s.w==0.)f*=f*(3.-2.*f);
  vec2 n=fract(q+t);
  vec4 e=mix(randTex(q),randTex(vec2(n.x,q.y)),f.x);
  vec4 r=mix(randTex(vec2(q.x,n.y)),randTex(n),f.x);
  dst=(mix(e,r,f.y)-.5)*(octave!=0?pow(abs(s.z),float(octave)):1.);
  if(octave>0)dst+=a;else dst+=.5;if(m.x+.5>s.y*255.)dst=a;`,
 `float h=.5/4096.,t=(1.-s.y*255./256.)*1.2;t*=t;t*=t;
  vec3 n=vec3(texture(A,p+vec2(h,0.))[k]-texture(A,p-vec2(h,0.))[k],
              texture(A,p+vec2(0.,h))[k]-texture(A,p-vec2(0.,h))[k],t/8.);
  dst=vec4(normalize(n)*.5+.5,1.);`,
 `vec2 d=1./(s.xy*255.);dst=textureLod(A,p-mod(p,d)+d*.5,0.);`,
 `vec2 q=abs((s.xy-p+.5/255.)/s.zw/((1.+u.x)/2.));
  float d=u.x==0.?(max(q.x,q.y)<1.?0.:1.):clamp(sqrt(pow(q.x,2./u.x)+pow(q.y,2./u.x)),0.,1.);
  dst=vec4(u.y==0.?float(d<.5):pow(abs(1.-d+.5),10./u.y));`,
 `dst=vec4(a.xyz,texture(B,p).x);`,
 `vec2 d=p-s.zw*255./256.;float theta=s.x*255./256.*PI*2.;
  vec2 cs=vec2(cos(theta),sin(theta));vec2 q=vec2(dot(d,cs),d.y*cs.x-d.x*cs.y)*(.25/(s.y*255./256.))+.5;
  dst=texture(A,q);`,
 `dst=mix(s,u,a);`,
 `dst=s;`,
 // 21 scatter a source image at random positions, including wraparound
 `dst=vec4(0.);
  for(int i=0;i<int(s.x*255.);i++){
   vec4 r=randTex(vec2(float(i)/255.));
   for(int x=0;x<3;x++)for(int y=0;y<3;y++){
    vec4 v0=texture(A,decal(p+vec2(x,y)-1.,r));dst=mix(dst,v0,v0.a);
   }
  }`,
 `float t=exp2(-(s.x*255.+1.));vec2 f=mod(p,t);
  dst=randTex(p-f);
  if(m.x>0.){
   vec2 d=m.x<1.5?vec2(t,0.):vec2(0.,t);float r=(m.x<1.5?f.x:f.y)/t;
   vec4 b=texture(A,p+d),c=texture(A,p+d*2.),e=texture(A,p+d*3.);
   dst=s.y>0.?mix(b,c,r):cubic(a,b,c,e,r);
  }`,
 `dst=a;`,
 `ivec2 count=ivec2(s.xy*255.);float total=float(count.x*count.y);vec2 size=1./vec2(count),origin=vec2(0.);
  float r=min(size.x,size.y)*s.w,idx=1.,f=0.;
  for(int j=0;j<count.y;j++){for(int i=0;i<count.x;i++){
    f+=box(p,vec4(origin+r,origin+size-r))*(idx/total);origin.x+=size.x;idx++;
   }origin.x+=s.z*size.x;origin.y+=size.y;
  }dst=vec4(f);`,
 `vec2 q=p;if(s.y!=0.)q.y=1.-q.y;
  if(s.x==0.)q=vec2(atan(q.x-.5,q.y-.5)/(2.*PI),clamp(length(q-.5)*2.,0.,1.));
  else{float angle=q.x*PI*2.;q=q.y*.5*vec2(sin(angle),cos(angle))+.5;}
  dst=textureLod(A,q,0.);`,
 `vec2 q=p;if(s.x>0.){float t=PI/4.;q=mat2(cos(t),sin(t),-sin(t),cos(t))/sqrt(2.)*((p-.5)*2.)*.5+.5;}
  dst=texture(A,q+s.yz*255./256.);`,
 `float theta=texture(B,p)[k]*PI*2.;dst=texture(A,p+vec2(cos(theta),sin(theta))*s.y);`
];
