// Scalar D3DX-compatible math for the Phoenix WASM scene runtime.
// Vectors are rows. Translation lives in row 3.
#include <stdint.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#define PHX_MINIMAL_BUILD
#define DEBUGLOG(...)
#define MAX_LIGHT_COUNT 8
#define MATERIALDATASIZE 256
void* operator new(size_t n){void*p=calloc(1,n?n:1);if(!p)__builtin_trap();return p;}
void* operator new[](size_t n){return ::operator new(n);}
void operator delete(void*p)noexcept{free(p);}
void operator delete[](void*p)noexcept{free(p);}
void operator delete(void*p,size_t)noexcept{free(p);}
void operator delete[](void*p,size_t)noexcept{free(p);}
extern "C" void __cxa_pure_virtual(){__builtin_trap();}
static uint32_t seed=1;
#undef RAND_MAX
#define RAND_MAX 32767
#define srand(n) (::seed=(n))
#define rand() ((int)(((::seed=214013u*::seed+2531011u)>>16)&32767))
#define min(x,y) ((x)<(y)?(x):(y))
#define max(x,y) ((x)>(y)?(x):(y))
struct D3DXFLOAT16{
 uint16_t bits;
 operator float()const{
  unsigned e=(bits>>10)&31,f=bits&1023;
  if(!e)return ((bits&32768)?-1.f:1.f)*f*0x1p-24f;
  uint32_t u=((bits&32768u)<<16)|((e+112)<<23)|(f<<13);
  float value;memcpy(&value,&u,4);return value;
 }
};
struct V {
 float x,y,z;
 V()=default;
 V(const D3DXFLOAT16*p):V(p[0],p[1],p[2]){}
 V(float a,float b,float c):x(a),y(b),z(c){}
 V(const float*p):V(p[0],p[1],p[2]){}
 operator float*(){return &x;}
 operator const float*()const{return &x;}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(float f)const{return {x*f,y*f,z*f};}
 V operator/(float f)const{return *this*(1.f/f);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator-=(V b){return *this=*this-b;}
 V& operator*=(float f){return *this=*this*f;}
};
static V rand3(){float x=rand()/32767.f-.5f,y=rand()/32767.f-.5f,z=rand()/32767.f-.5f;return {x,y,z};}
inline V operator*(float f,V a){return a*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V norm(V a){float n=sqrtf(dot(a,a));return n?a/n:V(0,0,0);}
float D3DXVec3LengthSq(const V*a){return dot(*a,*a);}
float D3DXVec3Length(const V*a){return sqrtf(dot(*a,*a));}
V* D3DXVec3Cross(V*r,const V*a,const V*b){*r=cross(*a,*b);return r;}
V* D3DXVec3Normalize(V*r,const V*a){*r=norm(*a);return r;}
struct Q {
 float x,y,z,w;
 Q()=default;
 Q(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
 Q(V v,float w):Q(v.x,v.y,v.z,w){}
 Q(const float*p):Q(p[0],p[1],p[2],p[3]){}
 Q(const D3DXFLOAT16*p):Q(p[0],p[1],p[2],p[3]){}
 operator float*(){return &x;}
 operator const float*()const{return &x;}
 V v()const{return V(x,y,z);}
 Q operator*(float f)const{return {x*f,y*f,z*f,w*f};}
 Q operator+(Q b)const{return {x+b.x,y+b.y,z+b.z,w+b.w};}
 Q operator-(Q b)const{return {x-b.x,y-b.y,z-b.z,w-b.w};}
};
using D3DXQUATERNION=Q; using D3DXVECTOR4=Q; using D3DXVECTOR3=V;
struct M{
 float m[4][4];
 operator float*(){return m[0];}
 float& operator()(int i,int j){return m[i][j];}
};
using D3DXMATRIX=M;
Q* D3DXVec4Lerp(Q*r,const Q*a,const Q*b,float t){*r=*a+(*b-*a)*t;return r;}
Q* D3DXVec3Transform(Q*r,const V*a,const M*m){
 for(int j=0;j<4;j++)(*r)[j]=m->m[0][j]*a->x+m->m[1][j]*a->y+m->m[2][j]*a->z+m->m[3][j];
 return r;
}
M* D3DXMatrixIdentity(M*r){*r={};for(int i=0;i<4;i++)r->m[i][i]=1;return r;}
M* D3DXMatrixMultiply(M*r,const M*a,const M*b){
 M t={};for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++)t.m[i][j]+=a->m[i][k]*b->m[k][j];
 *r=t;return r;
}
M* D3DXMatrixTranspose(M*r,const M*m){
 M t;for(int i=0;i<4;i++)for(int j=0;j<4;j++)t.m[i][j]=m->m[j][i];*r=t;return r;
}
M* D3DXMatrixInverse(M*r,float*det,const M*m){
 V a=m->m[0],b=m->m[1],c=m->m[2],t=m->m[3];
 float d=dot(a,cross(b,c));if(det)*det=d;if(d==0)return nullptr;
 V v[]={cross(b,c)/d,cross(c,a)/d,cross(a,b)/d};
 D3DXMatrixIdentity(r);
 for(int i=0;i<3;i++){for(int j=0;j<3;j++)r->m[j][i]=v[i][j];r->m[3][i]=-dot(t,v[i]);}
 return r;
}
float dot(Q a,Q b){return dot(a.v(),b.v())+a.w*b.w;}
Q mul(Q a,Q b){return Q(a.v()*b.w+b.v()*a.w+cross(a.v(),b.v()),a.w*b.w-dot(a.v(),b.v()));}
Q* D3DXQuaternionMultiply(Q*r,const Q*a,const Q*b){*r=mul(*b,*a);return r;}
Q* D3DXQuaternionRotationAxis(Q*r,const V*v,float f){
 *r=Q(norm(*v)*sinf(.5f*f),cosf(.5f*f));return r;
}
Q slerp(Q a,Q b,float t){
 float d=dot(a,b),x=1-t,y=t;if(d<0){d=-d;b=b*(-1.f);}
 if(1-d>1e-5f){float f=acosf(d),s=sinf(f);x=sinf((1-t)*f)/s;y=sinf(t*f)/s;}
 return a*x+b*y;
}
Q* D3DXQuaternionSlerp(Q*r,const Q*a,const Q*b,float t){*r=slerp(*a,*b,t);return r;}
Q* D3DXQuaternionSquad(Q*r,const Q*a,const Q*b,const Q*c,const Q*d,float t){
 *r=slerp(slerp(*a,*d,t),slerp(*b,*c,t),2*t*(1-t));return r;
}
V qlog(Q q){return fabsf(q.w)<1.f?q.v()*(acosf(q.w)/sqrtf(1.f-q.w*q.w)):q.v();}
Q tangent(Q p,Q q,Q n){
 Q inv=Q(-q.v(),q.w)*(1.f/dot(q,q));V v=(qlog(mul(inv,p))+qlog(mul(inv,n)))*(-.25f);
 float a=sqrtf(dot(v,v));return mul(q,Q(a?v*(sinf(a)/a):v,cosf(a)));
}
void D3DXQuaternionSquadSetup(Q*a,Q*b,Q*c,const Q*p,const Q*q,const Q*r,const Q*s){
 Q u=dot(*p,*q)<0?*p*(-1.f):*p;*c=dot(*q,*r)<0?*r*(-1.f):*r;
 Q v=dot(*c,*s)<0?*s*(-1.f):*s;*a=tangent(u,*q,*c);*b=tangent(*q,*c,v);
}
M* D3DXMatrixRotationQuaternion(M*r,const Q*q){
 float x=q->x,y=q->y,z=q->z,w=q->w;
 *r={{{1-2*(y*y+z*z),2*(x*y+z*w),2*(x*z-y*w),0},
 {2*(x*y-z*w),1-2*(x*x+z*z),2*(y*z+x*w),0},
 {2*(x*z+y*w),2*(y*z-x*w),1-2*(x*x+y*y),0},{0,0,0,1}}};return r;
}
Q* D3DXQuaternionRotationMatrix(Q*q,const M*m){
 auto&a=m->m;float t=1+a[0][0]+a[1][1]+a[2][2];
 if(t>1){float s=2*sqrtf(t);*q=Q((a[1][2]-a[2][1])/s,(a[2][0]-a[0][2])/s,(a[0][1]-a[1][0])/s,s*.25f);}
 else{int i=a[1][1]>a[0][0]?1:0;if(a[2][2]>a[i][i])i=2;int j=(i+1)%3,k=(j+1)%3;
 float s=2*sqrtf(1+a[i][i]-a[j][j]-a[k][k]);(*q)[i]=s*.25f;(*q)[j]=(a[i][j]+a[j][i])/s;(*q)[k]=(a[i][k]+a[k][i])/s;q->w=(a[j][k]-a[k][j])/s;}
 return q;
}
M* D3DXMatrixRotationAxis(M*r,const V*v,float f){Q q;return D3DXMatrixRotationQuaternion(r,D3DXQuaternionRotationAxis(&q,v,f));}
M* D3DXMatrixTransformation(M*r,void*,void*,const V*s,void*,const Q*q,const V*t){
 D3DXMatrixRotationQuaternion(r,q);
 for(int i=0;i<3;i++){for(int j=0;j<3;j++)r->m[i][j]*=(*s)[i];r->m[3][i]=t?(*t)[i]:0;}return r;
}
M* D3DXMatrixLookAtRH(M*r,const V*eye,const V*at,const V*up){
 V z=norm(*eye-*at),x=norm(cross(*up,z)),y=norm(cross(z,x));
 *r={{{x.x,y.x,z.x,0},{x.y,y.y,z.y,0},{x.z,y.z,z.z,0},{-dot(x,*eye),-dot(y,*eye),-dot(z,*eye),1}}};return r;
}
M* D3DXMatrixPerspectiveOffCenterRH(M*r,float l,float u,float b,float t,float n,float f){
 *r={{{2*n/(u-l),0,0,0},{0,2*n/(t-b),0,0},{(l+u)/(u-l),(t+b)/(t-b),f/(n-f),-1},{0,0,n*f/(n-f),0}}};return r;
}
