"""Build the self-contained Clean Slate player using only the Python standard library."""
import gzip,re,base64,sys,lzma,hashlib,json
from pathlib import Path
import codec
p=Path(__file__).resolve().parent
def read(name):return (p/name).read_text(encoding='utf8')
def make():
 html=read('template.html')
 page=html[html.index('<title>'):html.index('<script src=')].replace('</head>','').replace('<body>','')
 parts=[(p/'src'/x).read_bytes() for x in ['phoenix.wasm','fonts.bin','mvx/mvx.wasm','mvx/step010.mvm','mvx/instruments.bin','mvx/values.bin']]
 parts[4]=codec.bank(parts[4])
 sparse=[]
 def diff(m):
  parts.append(gzip.decompress(base64.b64decode(m[1])))
  idx=len(parts)-1
  if 6<=idx<26 and idx not in [12,13,22]:
   parts[idx]=codec.compress(parts[idx])
   sparse.append(idx)
  return str(idx)
 def module(name):
  s=read(name)
  if name=='generate.js':
   s='async function unpack(i){return window.parts[i]}\n'+s[s.index('async function prepareGenerators'):]
  if name=='precision.js':
   s=re.sub(r'"(H4sI[A-Za-z0-9+/=]+)"',diff,s)
   def convert(m):
    hashes.extend(bytes.fromhex(m[1]));return 'h()'
   hashes=bytearray()
   s=re.sub(r'"([a-f0-9]{64})"',convert,s)
   s='let hh=0;const hd=new Uint8Array(window.parts[%d]),h=()=>Array.from(hd.subarray(hh,hh+=32),x=>x.toString(16).padStart(2,"0")).join("");'%len(parts)+s
   parts.append(bytes(hashes))
  return s
 js='const packedEngine=0,packedFonts=1,mvxBlocks=[2,3,4,5];\n;\n'+'\n;\n'.join(module(f) for f in re.findall('<script src="([^"]+)"></script>',html))
 assert len(parts)==37
 js=read("codec.js")+"\nwindow.parts[4]=expandBank(window.parts[4]);for(const i of "+json.dumps(sparse)+")window.parts[i]=expandSparse(window.parts[i]);\n"+js
 return [page.encode(),js.encode(),*parts]
def encode(s):
 s=s.replace(b'\xff',b'\xffc').replace(b'\x00',b'\xffa').replace(b'\r',b'\xffb')
 assert not any(a in s.lower()for a in (b'</script',b'<!--',b'<script'))
 return s
def pack(dst):
 parts=make()
 lengths=[len(x)for x in parts]
 raw=b''.join(parts)
 opts=dict(id=lzma.FILTER_LZMA1,preset=9|lzma.PRESET_EXTREME,dict_size=1<<22,lc=3,lp=0,pb=2)
 blob=lzma.compress(raw,format=lzma.FORMAT_RAW,filters=[opts])
 assert lzma.decompress(blob,format=lzma.FORMAT_RAW,filters=[opts])==raw
 header='''<!doctype html><html lang=zh-CN><meta charset=windows-1252><meta name=viewport content="width=device-width,initial-scale=1"><title>Clean Slate / Phoenix + MVX</title>
<!-- Clean Slate (2021), Conspiracy. BoyC / Zoom / Gargaj. Adapted for WebGL 2 and WebAssembly.
https://conspiracy.hu/release/64k/clean_slate/ | https://github.com/ConspiracyHu/apEx-public | CC BY-NC 4.0 https://creativecommons.org/licenses/by-nc/4.0/ -->
<body><script id=blocks type="application/octet-stream">'''
 loader='''</script><script>
(async()=>{
DECODE
let d=new TextDecoder("windows-1252").decode(Uint8Array.from({length:256},(_,i)=>i)),s=document.getElementById("blocks").textContent,n=0;
let b=Uint8Array.from(s.replace(/\\xff([abc])/g,(_,k)=>k=="a"?"\\0":k=="b"?"\\r":"\\xff"),c=>d.indexOf(c));
let r=inflate(b,SIZE);
if(crypto.subtle&&Array.from(new Uint8Array(await crypto.subtle.digest("SHA-256",r)),x=>x.toString(16).padStart(2,"0")).join("")!="DIGEST")throw Error("File checksum failed");
const [page,code,...data]=LENGTHS.map(l=>r.slice(n,n+=l)),utf=new TextDecoder();
document.body.innerHTML=utf.decode(page);window.parts=data;
const title=document.body.querySelector("title");document.title=title.textContent;title.remove();
const a=document.createElement("script");a.textContent=utf.decode(code);document.body.append(a);
})().catch(e=>{document.body.dataset.error="true";document.body.textContent=e.message;console.error(e)});
</script></html>'''
 loader=loader.replace('DECODE',re.sub(r'^\s+','',read('decode.js'),flags=re.M)).replace('SIZE',str(len(raw))).replace('DIGEST',hashlib.sha256(raw).hexdigest()).replace('LENGTHS',json.dumps(lengths,separators=(',',':')))
 data=header.encode()+encode(blob)+loader.encode()
 dst.write_bytes(data)
 print('raw',sum(lengths),'lzma',len(blob),'html',len(data),'SHA256',hashlib.sha256(data).hexdigest())
if __name__=='__main__':pack(Path(sys.argv[1])if len(sys.argv)>1 else p.parent/'CleanSlate-MVX.html')
