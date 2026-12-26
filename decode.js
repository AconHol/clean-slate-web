// Raw LZMA1 with lc=3, lp=0, pb=2. The output size is known in advance.
function inflate(b,size){
 let code=0,range=4294967295,i=0,p=0,state=0,r0=0,r1=0,r2=0,r3=0;
 const out=new Uint8Array(size),model=new Uint16Array(10000).fill(1024);
 for(;i<5;)code=(code*256+b[i++])>>>0;
 function bit(j){
  const q=model[j],k=(range>>>11)*q;
  let v;
  if(code<k){v=0;range=k;model[j]=q+((2048-q)>>5)}
  else{v=1;range-=k;code-=k;model[j]=q-(q>>5)}
  if(range<16777216){range*=256;code=code*256+b[i++]}
  return v
 }
 function tree(o,n){
  let a=1;
  for(let j=0;j<n;j++)a=2*a+bit(o+a);
  return a-(1<<n)
 }
 function back(o,n){
  let a=1,r=0;
  for(let j=0;j<n;j++){let d=bit(o+a);a=a*2+d;r+=d<<j}
  return r
 }
 function length(o,z){
  if(!bit(o))return 2+tree(o+2+8*z,3);
  if(!bit(o+1))return 10+tree(o+34+8*z,3);
  return 18+tree(o+66,8)
 }
 while(p<size){
  const z=p&3;
  let n;
  if(!bit(state*4+z)){
   const base=1500+768*((out[p-1]||0)>>5);
   let a=1;
   if(state>=7){
    let m=out[p-r0-1];
    do{
     const d=(m>>7)&1;m<<=1;
     const v=bit(base+256+d*256+a);
     a=2*a+v;if(v!==d)break
    }while(a<256)
   }
   while(a<256)a=a*2+bit(base+a);
   out[p++]=a-256;state=state<4?0:state<10?state-3:state-6;
   continue
  }
  if(bit(48+state)){
   if(!bit(60+state)){
    if(!bit(96+state*4+z)){state=state<7?9:11;out[p]=out[p-r0-1];p++;continue}
   }else{
    let d;
    if(!bit(72+state))d=r1;
    else{
     if(!bit(84+state))d=r2;
     else{d=r3;r3=r2}
     r2=r1
    }
    r1=r0;r0=d
   }
   n=length(480,z);state=state<7?8:11
  }else{
   r3=r2;r2=r1;r1=r0;
   n=length(150,z);state=state<7?7:10;
   const s=tree(820+64*Math.min(n-2,3),6);
   if(s<4)r0=s;
   else{
    let k=(s>>1)-1;
    r0=(2+(s&1))<<k;
    if(s<14)r0+=back(1080+r0-s-1,k);
    else{
     let a=0;
     while(k-->4){
      range>>>=1;a*=2;
      if(code>=range){code-=range;a++}
      if(range<16777216){range*=256;code=code*256+b[i++]}
     }
     r0+=a*16+back(1200,4)
    }
   }
  }
  if(r0>=p||p+n>size||i>b.length)throw Error('Invalid LZMA stream');
  for(let j=0;j<n;j++){out[p]=out[p-r0-1];p++}
 }
 return out.buffer
}
