function expandSparse(buffer){
 const x=new Uint8Array(buffer),y=[],N=new DataView(buffer).getUint32(0,true);
 let hi=4294967295,lo=0,code=0,j=4;
 for(;j<8;)code=code*256+x[j++];
 const model=new Uint32Array(201000);
 function bit(ctx){
  const t=model[ctx];let a=t?t>>>16:1,c=t?t&65535:1;
  const mid=lo+Math.floor((hi-lo+1)*a/(a+c)),v=code>=mid;
  if(v){lo=mid;c+=4}else{hi=mid-1;a+=4}
  if(a+c>512){a=(a+1)>>1;c=(c+1)>>1}
  model[ctx]=a*65536+c;
  while(hi>>>24===lo>>>24){
   lo=(lo<<8)>>>0;hi=((hi<<8)|255)>>>0;code=((code<<8)|x[j++])>>>0
  }
  return +v
 }
 function num(ctx){
  let k=0,n=1;
  while(bit(ctx*512+k))if(++k>26)throw Error("Correction length");
  for(let i=k-1;i>=0;--i)n=n*2+bit(ctx*512+32+k*16+i);
  return n
 }
 function emit(n){while(n>127){y.push(128+(n&127));n>>>=7}y.push(n)}
 let pixel=-1,pm=0,pv=0,lg=0,prevPos=0;
 for(let i=0;i<N;i++){
  const gap=num(lg);pixel+=gap;lg=Math.min(4,31-Math.clz32(gap));
  let m=1;
  for(let k=0;k<4;k++)m=m*2+bit((8+pm+lg*16)*512+m);
  pm=m-16;let prev=0;
  for(let k=0;k<4;k++)if(pm&(1<<k)){
   const ctx=k*16+Math.min(7,32-Math.clz32(prev))+(gap===1?0:8);
   const mag=num(100+ctx),sign=bit(200000+k*128+(prev%2)*64+Math.min(mag,15)*4+(prev?0:2)+(pv%2));
   const pos=pixel*4+k;pv=prev=2*mag-sign;
   emit(pos-prevPos);emit(prev);prevPos=pos
  }
 }
 if(j!==x.length)throw Error("Correction data");
 return new Uint8Array(y).buffer
}
function expandBank(buffer){
 const x=new Uint8Array(buffer),out=x.slice(),v=new DataView(out.buffer);
 for(let i=0;i<x.length;){
  const n=v.getUint32(i+4,true);i+=8;let t=0;
  for(let j=0;j<n;j++){
   let w=x[i+j]+x[i+n+j]*256;
   w=(w>>>4)|((w&15)<<12);t=(t+((w>>>1)^-(w&1)))&65535;v.setUint16(i+2*j,t,true)
  }
  i+=2*n
 }
 return out.buffer
}
