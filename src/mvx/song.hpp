// Audio ABI. Inputs are fixed, verified blocks from the build.
static constexpr u32 score=0x100000,buf=0x300000,pcm=0x340000;
static u32 pos;
API(getScore) u8* getScore(){return mem+score;}
API(getBank) u8* getBank(){return mem+0x280000;}
API(constants) u8* constants(){return mem+0x360000;}
API(output) u8* output(){return mem+pcm;}
API(used) u32 used(){return allocpos;}
API(cursor) u32 cursor(){return pos;}
API(state) u32 state(){return top;}
API(init) int init(){
 __builtin_memcpy(mem+0x40d2a0,constants(),0x290);
 __builtin_memcpy(mem+0x40f000,constants()+0x290,0x104);
 esp=0x3f0000;ecx=score;edx=985429;
 push(0);f401c10();trace(1,eax,bank);
 if(eax!=1||U(0x40f458)!=46||U(0x40f494)!=2336||bank!=0x280000+126554)return -1;
 push(0);f4018a0();trace(2,allocpos,esp);
 return U(0x40f494);
}
API(next) int next(){
 u32 j=U(0x40f484),n=3920;
 if(pos>=12355350)return 0;
 if(j<2336){
  for(u32 k=0;k<46;k++){
   ecx=U(U(0x40f464)+4*k);
   if(ecx){push(0);tick(U(U(ecx)));}
  }
  U(0x40f484)++;
  u32 vol=B(U(0x40f470)+j),tpb=B(U(0x40f474)+j),bpm=B(U(0x40f478)+j);
  if(vol!=255)B(0x40f000)=vol;
  if(tpb!=255)U(0x40f480)=tpb;
  if(bpm!=255)U(0x40f47c)=bpm;
  n=U(0x40f498)=2646000/(U(0x40f47c)*U(0x40f480));
 }else if(pos+n>12355350)n=12355350-pos;
 if(n>8192||!n)__builtin_trap();
 trace(3,n,esp);
 ecx=buf;edx=n;push(0);f401960();
 ecx=buf;edx=pcm;push(2*n);push(0);f401b30();
 trace(4,esp,top);
 pos+=n;
 return n;
}
