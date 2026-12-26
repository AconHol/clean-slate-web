import struct
# Context-coded sparse RGBA corrections. A separate model is used per texture.
def sparse(x):
 a={};j=m=v=0;off=None
 for b in x:
  v+=(b&127)<<m
  if b>=128:m+=7;continue
  if off is None:off=v
  else:
   j+=off;a.setdefault(j//4,[0]*4)[j%4]=v;off=None
  m=v=0
 return a

def compress(x):
 model={}
 data=bytearray()
 hi=4294967295;lo=0
 def bit(ctx,b):
  nonlocal lo,hi
  a,c=model.get(ctx,(1,1))
  assert 0<hi-lo<2**32
  mid=lo+((hi-lo+1)*a//(a+c))
  assert lo<mid<=hi
  if b:
   lo=mid;c+=4
  else:hi=mid-1;a+=4
  if a+c>512:a=(a+1)//2;c=(c+1)//2
  model[ctx]=a,c
  while hi>>24==lo>>24:
   data.append(lo>>24);lo=(lo<<8)&4294967295;hi=((hi<<8)|255)&4294967295
 def num(ctx,n):
  k=n.bit_length()-1
  for i in range(k):bit(ctx*512+i,1)
  bit(ctx*512+k,0)
  for i in reversed(range(k)):bit(ctx*512+32+k*16+i,(n>>i)&1)
 pix=sparse(x);last=-1;pm=0;pv=0;lg=0
 for j,v in pix.items():
  gap=j-last;last=j
  num(lg,gap)
  lg=min(4,gap.bit_length()-1)
  mask=sum((1<<k)for k in range(4)if v[k])
  for k in range(4):bit((8+pm+lg*16)*512+((mask+16)>>(4-k)),(mask>>(3-k))&1)
  pm=mask;prev=0
  for k,b in enumerate(v):
   if not b:continue
   ctx=k*16+min(7,prev.bit_length())+(0 if gap==1 else 8)
   num(100+ctx,(b+1)//2)
   bit(200000+k*128+(prev%2)*64+min((b+1)//2,15)*4+(0 if prev else 2)+(pv%2),b&1)
   pv=prev=b
 return len(pix).to_bytes(4,'little')+data+lo.to_bytes(4,'big')

def bank(x):
 # First difference of signed PCM16, zig-zag and transpose the bit planes.
 out=bytearray();i=0
 while i<len(x):
  k,n=struct.unpack_from('<II',x,i)
  out.extend(x[i:i+8]);i+=8
  t=0;a=bytearray();b=bytearray()
  for sample, in struct.iter_unpack('<h',x[i:i+2*n]):
   w=((sample-t+32768)&65535)-32768;t=sample
   w=(w<<1)^(w>>31)
   w=((w<<4)|(w>>12))&65535
   a.append(w&255);b.append(w>>8)
  i+=n*2;out.extend(a);out.extend(b)
 return bytes(out)
