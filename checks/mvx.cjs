// Run from any directory with Node.js. Render the original tracker sequence without saving audio.
const fs=require('node:fs'),crypto=require('node:crypto'),path=require('node:path');
const read=n=>fs.readFileSync(path.join(__dirname,'../src/mvx',n));
const e=new WebAssembly.Instance(new WebAssembly.Module(read('mvx.wasm')),{math:{
  sin:Math.sin,cos:Math.cos,pow:Math.pow,mod:(a,b)=>a%b
}}).exports;
for (const [name,get] of [['step010.mvm',e.getScore],['instruments.bin',e.getBank],['values.bin',e.constants]]) {
 const src=read(name);
 new Uint8Array(e.memory.buffer,get(),src.length).set(src);
}
const start=performance.now(),expected='431a5414a6a60a60adb604cd7c2f1bfe2e6233c2c26c6060446ca17d3807b650';
if(e.init()!==2336)throw Error('MVX init');
let frames=0,blocks=0;
const h=crypto.createHash('sha256');
for(let n;(n=e.next())!==0;){
 if(n<0||n>8192)throw Error('invalid block');
 h.update(new Uint8Array(e.memory.buffer,e.output(),4*n));frames+=n;blocks++;
}
const hash=h.digest('hex');
console.log(JSON.stringify({frames,blocks,hash,elapsed:(performance.now()-start)/1000},null,2));
if(hash!==expected||frames!==12355350)throw Error('Native PCM comparison failed');

