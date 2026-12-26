const fs=require('fs'),crypto=require('crypto'),zlib=require('zlib');
const old=zlib.gunzipSync(Buffer.from(fs.readFileSync(process.argv[2],'utf8').match(/packedEngine="(.*?)"/)[1],'base64'));
function create(code){let e=new WebAssembly.Instance(new WebAssembly.Module(code)).exports;e._initialize();if(e.init()!=213)throw Error('init');return e}
const a=create(old),b=create(fs.readFileSync('../src/phoenix.wasm'));
const result={old:old.length,slim:fs.statSync('../src/phoenix.wasm').size,checked:0,drawDiff:0,materialDiff:0,postDiff:0,samples:[]};
const h=crypto.createHash('sha256');
function packet(e,f){
 let at=e.evaluate(f);
 let bytes=(addr,n)=>Buffer.from(e.memory.buffer,addr,n*4);
 return [bytes(at,e.size()),bytes(e.materials(),e.count()*24),bytes(e.effectTable(),4096)];
}
for(let j=0;j<33620;j++){
 let x=packet(a,j),y=packet(b,j);
 for(let k=0;k<3;k++){
  h.update(y[k])
  if(!x[k].equals(y[k])){
   result[['drawDiff','materialDiff','postDiff'][k]]++;
   if(result.samples.length<3)result.samples.push([j,k,x[k].length,y[k].length])
  }
 }
 result.checked++;
}
result.digest=h.digest('hex');console.log(result);
fs.writeFileSync('timeline.json',JSON.stringify(result,null,2))
