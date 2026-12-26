// Clean Slate MVX. The build specializes the original DSP and the 46-machine score.
// Addressable state stays in one arena. A fresh module starts from zero.
using u8=unsigned char;using u16=unsigned short;using u32=unsigned;using u64=unsigned long long;
using s8=signed char;using s16=short;using s32=int;using s64=long long;
using f4=float __attribute__((vector_size(16)));using i4=s32 __attribute__((vector_size(16)));
using d2=double __attribute__((vector_size(16)));using i2=s32 __attribute__((vector_size(8)));
using v8=u8 __attribute__((vector_size(16)));using v16=u16 __attribute__((vector_size(16)));
union X{u32 lo;u64 q;float f;double d;f4 fs;i4 is;d2 ds;v8 b;v16 w;};
#define API(n) extern "C" __attribute__((export_name(#n)))
#define IMPORT(n) extern "C" __attribute__((import_module("math"),import_name(#n)))
IMPORT(sin) double sn(double);
IMPORT(cos) double co(double);
IMPORT(pow) double pw(double,double);
IMPORT(mod) double md(double,double);
#ifdef TRACE
IMPORT(log) void trace(int,int,int);
#else
#define trace(a,b,c) ((void)0)
#endif
static u8 mem[80u<<20] __attribute__((aligned(16)));
using m32=u32 __attribute__((aligned(1)));using m16=u16 __attribute__((aligned(1)));using m64=u64 __attribute__((aligned(1)));
using mf=float __attribute__((aligned(1)));using mdouble=double __attribute__((aligned(1)));
using mvec=f4 __attribute__((aligned(1)));
#define M(t,addr) (*reinterpret_cast<t*>(mem+(u32)(addr)))
#define U(a) M(m32,a)
#define H(a) M(m16,a)
#define B(a) M(u8,a)
#define F(a) M(mf,a)
#define D(a) M(mdouble,a)
static u32 eax,ebx,ecx,edx,esp,ebp,esi,edi;
static X xmm0,xmm1,xmm2,xmm3,xmm4,xmm5,xmm6,xmm7;
static double fp[16];static int top;
static u32 allocpos=0x600000,bank=0x280000;
static inline u32 alloc(u32 n){
 u32 a=allocpos;n=(n+31)&~15u;
 if(n>sizeof(mem)-a){trace(88,a,n);__builtin_trap();}
 allocpos+=n;return a;
}
static inline void push(u32 a){esp-=4;U(esp)=a;}
static inline u32 pop(){u32 a=U(esp);esp+=4;return a;}
static inline void loadSample(u32 to,u32 tag){
 const u32 n=U(bank+4);
 trace(5,U(bank),n);
 if((tag&&U(bank)!=tag)||n>50000)__builtin_trap();
 U(to+12)=n;U(to+8)=alloc(n*2+16);
 __builtin_memcpy(mem+U(to+8),mem+bank+8,2*n);
 bank+=8+n*2;
}
static inline s32 cv(double f){
 return (f>=-2147483648.0&&f<2147483648.0)?(s32)f:(s32)0x80000000;
}
static inline f4 minimum(f4 a,f4 b){return __builtin_elementwise_min(a,b);}
static inline f4 maximum(f4 a,f4 b){return __builtin_elementwise_max(a,b);}
static void render(u32);
static void oscCall(u32);

