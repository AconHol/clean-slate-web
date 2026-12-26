const post=common+`
in vec2 st;
uniform sampler2D src,depth,normals;
uniform bool striped,opening;
uniform vec2 focal,plane;
uniform vec3 dof;
out vec4 pixel;
// Phoenix's first material pass. Clip the apparent light disc against
// the receiver's tangent plane and integrate its visible boundary.
uniform sampler2D properties;
uniform mat3 lightBasis;
uniform vec3 lightPoint,energy;
float edgeFlux(vec3 a,vec3 b,vec3 n){
 float x=dot(a,b),y=abs(x);
 float v=(.8543985+(.4965155+.0145206*y)*y)/(3.417594+(4.1616724+y)*y);
 return -dot(cross(a,b),n)*(x>0.?v:.5*inversesqrt(max(1.-x*x,.0000001))-v);
}
vec3 areaLighting(vec3 p,vec3 n){
 vec4 albedo=textureLod(properties,st,0.);
 // The HLSL accumulator is scalar, so the red channel is used here too.
 float reflectance=albedo.r*(1.-albedo.a);
 if(reflectance<=0.||dot(n,n)<.5)return vec3(0.);
 vec3 q=inverse(lightBasis)*(p-lightPoint);
 float d=length(q);
 if(d<=.5)return vec3(0.);
 vec3 w=q/d;
 float c=-w.y,s=sqrt(max(0.,1.-c*c)),t=1.-c;
 vec2 axis=length(w.xz)>1.e-6?normalize(vec2(-w.z,w.x)):vec2(1.,0.);
 float x=axis.x,z=axis.y,scale=d*inversesqrt(4.*d*d-1.);
 vec3 u=lightBasis*vec3(t*x*x+c,s*z,t*x*z)*scale;
 vec3 v=lightBasis*vec3(t*x*z,-s*x,t*z*z+c)*scale;
 vec3 center=lightPoint-p;
 float planeDist=dot(n,center),span=length(vec2(dot(n,u),dot(n,v)));
 if(planeDist<=-span)return vec3(0.);
 vec3 first=vec3(0.),last=vec3(0.),a=center+u;
 float za=dot(n,a),sum=0.;
 bool started=false;
 for(int j=1;j<=12;j++){
  float r=float(j)*(PI/6.);
  vec3 b=center+cos(r)*u+sin(r)*v;
  float zb=dot(n,b);
  if(za>0.){
   vec3 dir=normalize(a);
   if(started)sum+=edgeFlux(last,dir,n);else first=dir;
   started=true;last=dir;
  }
  if((za>0.)!=(zb>0.)){
   vec3 dir=normalize(mix(a,b,za/(za-zb)));
   if(started)sum+=edgeFlux(last,dir,n);else first=dir;
   started=true;last=dir;
  }
  a=b;za=zb;
 }
 if(started)sum+=edgeFlux(last,first,n);
 return energy*reflectance*sum;
}

float hash(vec2 p){vec3 a=fract(p.xyx*.1031);a+=dot(a,a.yzx+33.33);return fract((a.x+a.y)*a.z);}
float zAt(vec2 t){return plane.y/(textureLod(depth,t,0.).x+plane.x);}
vec3 pos(vec2 t){return vec3((t*2.-1.)/focal,-1.)*zAt(t);}
void main(){
 vec4 raw=textureLod(src,st,0.);

 vec3 p=pos(st);vec4 nr=textureLod(normals,st,0.);
 vec3 n=dot(nr.xyz,nr.xyz)>.00000001?normalize(nr.xyz):vec3(0.);
 vec3 color=raw.rgb;
 if(energy.r>0.)color+=areaLighting(p,n);
 if(striped&&nr.w<.97){
  vec3 ray=reflect(normalize(p),n)*(.75294/80.);
  vec3 u=p;vec2 uv=st;
  for(int i=0;i<80;i++){
   u+=ray;
   uv=.5-.5*u.xy*focal/u.z;
   if(any(lessThan(uv,vec2(0.)))||any(greaterThan(uv,vec2(1.))))break;
   float dz=-u.z-zAt(uv);
   if(dz>0.&&dz<.0196){u-=ray;ray*=.5;}
  }
  float fade=min(sat(1.-length(uv*2.-1.)),1.-sat(pow(length(p-u)/.75294,16.)));
  color+=textureLod(src,uv,nr.w*16.).rgb*fade*(1.-nr.w);
 }
 float angle=hash(gl_FragCoord.xy)*6.283;
 float ao=0.;
 int cnt=opening?35:40;
 float width=opening?.04862745:.07215686;
 float bias=opening?.01960784:.03921569;
 float dist=opening?.301961:.32549;
 for(int j=0;j<40;j++){
  if(j>=cnt)break;
  vec2 uv=st+vec2(sin(angle),cos(angle))*width*float(j+1)/float(cnt);
  vec3 d=pos(uv)-p;
  float r=length(d);
  ao+=max(0.,dot(n,d)/max(.000001,r)-bias)*(1.-smoothstep(.5*dist,dist,r))/(1.+r);
  angle+=2.4;
 }
 color*=sat(1.-ao*(opening?.168627:.729412)/float(cnt));
 float focus=max(.0001,dof.x*10.),f=dof.y*.1;
 float c=.2*dof.z*abs(-p.z-focus)/(-p.z)*f/(focus-f);
 pixel=vec4(color,clamp(c/.024,.0001,.12)*.3);
}`;
// 光圈、抗锯齿与镜头光学。坐标使用 WebGL 的左下原点。
const blurShader=common+`
in vec2 st;
uniform sampler2D src,depth;
uniform vec2 samples[64];
uniform bool refine,transition;
out vec4 pixel;
void main(){
 vec4 c=textureLod(src,st,0.);
 float center=textureLod(depth,st,0.).r;
 vec4 sum=vec4(0.);
 float weight=0.;
 for(int i=0;i<64;i++){
  if(refine&&i>=9)break;
  vec2 off=refine?vec2(i%3-1,i/3-1)*.085:samples[i];
  vec2 uv=st+off*c.a;
  if(!refine&&any(notEqual(clamp(uv,0.,1.),uv)))continue;
  vec4 a=textureLod(src,uv,0.);
  float w=1.;
  if(c.a>a.a+.00627451&&textureLod(depth,uv,0.).r<center)w=sat(a.a*40.);
  sum+=a*w;weight+=w;
 }
 vec4 col=weight>.00001?sum/weight:c;
 if(!refine||transition){pixel=col;return;}
 vec3 encoded=pow(clamp(col.rgb,0.,1.),vec3(1./2.4))*1.055-.055;
 pixel=vec4(encoded,dot(clamp(encoded,0.,1.),vec3(1./3.)));
}`;

// FXAA 的亮度存放在 alpha 中。沿轮廓两侧查找端点并做亚像素校正。
const fxaa=common+`
in vec2 st;
uniform sampler2D src,mask;
uniform bool enabled;
out vec4 pixel;
float l(vec2 q){return textureLod(src,q,0.).a;}
vec3 filtered(){
 vec2 rx=vec2(1.,0.)/vec2(textureSize(src,0));
 vec2 ry=vec2(0.,-1.)/vec2(textureSize(src,0));
 vec4 mid=textureLod(src,st,0.);
 if(!enabled)return mid.rgb;
 float m=mid.a,n=l(st-ry),s=l(st+ry),e=l(st+rx),w=l(st-rx);
 float high=max(m,max(max(n,s),max(e,w)));
 float range=high-min(m,min(min(n,s),min(e,w)));
 if(range<max(1.e-6,high*.063))return mid.rgb;
 float nw=l(st-rx-ry),ne=l(st+rx-ry),se=l(st+rx+ry),sw=l(st-rx+ry);
 float hx=2.*abs(n+s-2.*m)+abs(ne+se-2.*e)+abs(nw+sw-2.*w);
 float hy=2.*abs(w+e-2.*m)+abs(nw+ne-2.*n)+abs(sw+se-2.*s);
 float v=sat(abs((2.*(n+s+w+e)+nw+ne+sw+se)/12.-m)/range);
 float sub=smoothstep(0.,1.,v);sub*=sub;
 bool horiz=hx>=hy;
 vec2 along=horiz?rx:ry,across=horiz?ry:rx;
 float neg=horiz?n:w,pos=horiz?s:e;
 bool useNeg=abs(neg-m)>=abs(pos-m);
 if(useNeg)across=-across;
 float other=useNeg?neg:pos,ref=.5*(other+m),slope=abs(other-m)*.25;
 vec2 base=st+.5*across;
 const float gap[12]=float[12](1.,1.,1.,1.,1.,1.5,2.,2.,2.,2.,4.,8.);
 vec2 dist=vec2(1.);
 vec2 edge=vec2(l(base-along),l(base+along))-ref;
 for(int i=1;i<12;i++){
  bvec2 expand=lessThan(abs(edge),vec2(slope));
  if(!any(expand))break;
  dist+=vec2(expand)*gap[i];
  if(i==11)break;
  if(expand.x)edge.x=l(base-dist.x*along)-ref;
  if(expand.y)edge.y=l(base+dist.y*along)-ref;
 }
 float nearEdge=dist.x<dist.y?edge.x:edge.y;
 float offset=(nearEdge<0.)!=(m<ref)?.5-min(dist.x,dist.y)/(dist.x+dist.y):0.;
 return textureLod(src,st+across*max(offset,sub),0.).rgb;
}
void main(){
 vec3 c=pow((clamp(filtered(),0.,1.)+.055)/1.055,vec3(2.4));
 pixel=vec4(c*(1.-texture(mask,vec2(st.x,1.-st.y)).a),1.);
}`;

const bloomPass=common+`
in vec2 st;
uniform sampler2D src;
uniform vec2 axis,thresholdGain;
uniform bool firstPass;
out vec4 pixel;
void main(){
 vec3 sum=vec3(0.);
 for(int i=0;i<24;i++){
  vec3 c=textureLod(src,st+(float(i)-11.5)*axis/96.,0.).rgb;
  if(firstPass){
   float tr=thresholdGain.x;
   c=step(vec3(tr),c)*((c-tr)*(1.+thresholdGain.y*1000.)+tr);
  }
  sum+=c;
 }
 pixel=vec4(sum/24.,1.);
}`;
const combine=common+`
in vec2 st;
uniform sampler2D src,bright;
uniform vec3 tint;
uniform bool attenuate;
out vec4 pixel;
void main(){
 vec3 glow=texture(bright,st).rgb*tint;
 pixel=vec4(texture(src,st).rgb*(attenuate?1.-glow:vec3(1.))+glow*glow,1.);
}`;
const ghosts=common+`
in vec2 st;
uniform sampler2D src;
uniform vec3 factors;
out vec4 pixel;
vec3 lens(vec2 uv){
 vec3 c=texture(src,uv).rgb;
 vec2 v=uv*2.-1.;
 float a=sat(1.-dot(v,v));
 return clamp(c-.5,0.,1.)*a*a*step(factors.y*4.,dot(c,vec3(.299,.587,.114)));
}
void main(){
 const float dist[8]=float[8](.5,.7,1.03,1.35,1.55,1.62,2.2,3.9);
 vec2 d=.5-st;
 vec3 c=vec3(0.);
 for(int i=0;i<8;i++){
  vec2 off=d*dist[i]*factors.z*2.;
  c+=vec3(lens(st+off*1.01).r,lens(st+off).g,lens(st+off*.99).b);
 }
 vec2 h=vec2(1.,16./9.);
 vec2 r=d*.4/max(length(d/h),1.e-7);
 vec3 ring=vec3(texture(src,st+.98*r).r,texture(src,st+r).g,texture(src,st+1.02*r).b);
 pixel=vec4((c+clamp(ring-.5,0.,1.))*1.5,1.);
}`;
const haloBlur=common+`
in vec2 st;
uniform sampler2D src;
uniform vec2 samples[64];
uniform float radius;
uniform bool disc;
out vec4 pixel;
void main(){
 vec3 c=vec3(0.);
 for(int i=0;i<64;i++){
  if(!disc&&i>=9)break;
  vec2 uv=disc?samples[i]:vec2(i%3-1,i/3-1)*vec2(9./16.,1.);
  c+=textureLod(src,st+uv*radius,0.).rgb;
 }
 pixel=vec4(c/(disc?64.:9.),1.);
}`;
const chromatic=common+`
in vec2 st;
uniform sampler2D src;
out vec4 pixel;
vec3 sRGB(vec3 c){return mix(12.92*c,1.055*pow(max(c,vec3(0.)),vec3(1./2.4))-.055,step(.0031308,c));}
void main(){
 vec2 delta=(st-.5)*(.047058824/200.);
 vec3 c=textureLod(src,st,0.).rgb;
 for(int i=1;i<18;i++){
  c.r+=textureLod(src,st+delta*float(i),0.).r;
  c.b+=textureLod(src,st-delta*float(i),0.).b;
 }
 c.rb/=18.;
 pixel=vec4(sRGB(c),1.);
}`;

const finish=common+`
in vec2 st;
uniform sampler2D src,lut,ghostMap,logo,border;
uniform vec4 overlay,grain;
uniform float power,grainTime;
uniform bool isolate,lateGrain;
out vec4 pixel;
vec3 aces(vec3 rgb){
 vec3 t=rgb*mat3(.59719,.35458,.04823,.076,.90834,.01566,.02840,.13383,.83777);
 vec3 q=(t*(t+.0245786)-.000090537)/(t*(.983729*t+.432951)+.238081);
 return clamp(q*mat3(1.60475,-.53108,-.07367,-.10208,1.10813,-.00605,-.00327,-.07276,1.07602),0.,1.);
}
vec3 grade(vec3 c){
 vec3 a=aces(c);
 return vec3(texture(lut,vec2(a.r,.5)).r,texture(lut,vec2(a.g,.5)).g,texture(lut,vec2(a.b,.5)).b);
}
// 原工程的胶片颗粒只在 Z 为整数的三个截面取样。
vec4 randomVec(vec2 tc){
 float v=sin(dot(tc+grainTime,vec2(12.9898,78.233)))*43758.5453;
 return fract(v*vec4(1.,1.2154,1.3453,1.3647))*2.-1.;
}
float grainAt(vec2 uv,float layer,float angle){
 vec2 pt=vec2(textureSize(src,0))*uv/(1.5+grain.z);
 vec2 p=mat2(cos(angle),sin(angle),-sin(angle),cos(angle))*pt;
 vec2 cell=(floor(p)+.5)/256.,frac=fract(p);
 vec2 fade=frac*frac*frac*(frac*(frac*6.-15.)+10.);
 vec4 n;
 for(int i=0;i<4;i++){
  vec2 ofs=vec2(i%2,i/2);
  float seed=randomVec(cell+ofs/256.).a;
  vec2 g=randomVec(vec2(seed,(layer+.5)/256.)).xy*4.-1.;
  n[i]=dot(g,frac-ofs);
 }
 return mix(mix(n.x,n.y,fade.x),mix(n.z,n.w,fade.x),fade.y);
}
vec3 filmGrain(vec3 c){
 vec2 uv=vec2(st.x,1.-st.y);
 vec3 n=vec3(grainAt(uv,0.,grainTime+1.425),grainAt(uv,1.,grainTime+3.892),grainAt(uv,2.,grainTime+5.835));
 float light=dot(c,vec3(.3,.587,.114))*grain.y;
 float lum=1.-smoothstep(0.,.2,light)+light;
 return c+mix(n.rrr,n,grain.x)*(1.-pow(lum,4.))*grain.w*.1;
}
void main(){
 vec3 flare=texture(ghostMap,st).rgb*power;
 vec3 c=texture(src,st).rgb+flare*flare;
 if(!isolate&&overlay.x>0.){
  vec4 text=texture(logo,vec2(st.x,1.-st.y));
  c+=text.rgb*text.w*overlay.x;
 }
 if(!lateGrain)c=filmGrain(c);
 vec3 film=grade(max(c,vec3(0.)));
 if(!isolate){
  film*=1.-overlay.y*texture(border,vec2(st.x,1.-st.y)).a;
  film*=1.-sat(overlay.z);
 }
 if(lateGrain)film=filmGrain(film);
 pixel=vec4(max(film,vec3(0.)),1.);
}`;

// 原作七处条纹跳切，位移和混合模式取自 Phoenix 逐帧参数。
const distortion=common+`
in vec2 st;
uniform sampler2D src,pattern,flash;
uniform vec2 power;
uniform vec4 tint;
uniform bool additive;
out vec4 pixel;
void main(){
 vec2 uv=vec2(st.x,1.-st.y);
 vec2 offset=step(vec2(.50001),texture(pattern,uv).rg);
 vec4 base=texture(src,st);
 vec3 c=base.rgb;
 if(any(greaterThan(offset,vec2(0.)))){
  vec3 next=textureLod(src,fract(st+offset*power*vec2(1.,-1.)),0.).rgb;
  c=additive?next*next+c*(1.-base.a):next*c+c*(1.-c);
 }
 if(tint.w>0.){
  vec3 q=texture(flash,uv).rgb*tint.rgb;
  c=q*q+c*c;
 }
 vec3 encoded=pow(clamp(c,0.,1.),vec3(1./2.4))*1.055-.055;
 pixel=vec4(encoded,dot(clamp(encoded,0.,1.),vec3(1./3.)));
}`;

