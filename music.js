// Render one tracker tick at a time in an isolated Worker. Send only requested
// data, always in order. The cache lives in the worklet, so seeks do not copy it.
function mvxWorker(){
 let e,pcm,limit=0,pending=false,produced=0,ended=false;
 function pump(){
  pending=false;
  if(!e||ended||produced>=limit)return;
  const t=performance.now();
  do{
   let n=e.next();
   if(!n||n>8192)throw Error('MVX 音频块长度异常');
   const samples=pcm.slice(0,n*2);
   produced+=n;
   postMessage({samples,produced},[samples.buffer]);
   if(produced===12355350){
    ended=true;postMessage({complete:true});self.close();return;
   }
  }while(produced<limit&&performance.now()-t<40);
  if(produced<limit){pending=true;setTimeout(pump,0);}
 }
 onmessage=({data:d})=>{
  if(d.code){
   e=new WebAssembly.Instance(d.code,{math:{pow:Math.pow,sin:Math.sin,cos:Math.cos,mod:(a,b)=>a%b}}).exports;
   for(let [key,src]of [['getScore',d.score],['getBank',d.bank],['constants',d.constants]])
    new Uint8Array(e.memory.buffer,e[key](),src.byteLength).set(new Uint8Array(src));
   if(e.init()!==2336)throw Error('MVX 原始工程读取失败');
   pcm=new Int16Array(e.memory.buffer,e.output(),16384);
   postMessage({ready:true});
  }
  if('until'in d)limit=d.until;
  if(!pending)pump();
 };
}
function mvxAudio(){
 class Live extends AudioWorkletProcessor{
  constructor(){
   super();this.pos=0;this.available=0;this.run=false;this.playing=false;
   this.data=new Int16Array(12355350*2);this.epoch=0;this.speed=1;this.loop=false;
   this.port.onmessage=({data:d})=>{
    if(d.samples){
     if(d.produced!==this.available+d.samples.length/2)throw Error('采样顺序错误');
     this.data.set(d.samples,this.available*2);this.available=d.produced;
    }
    if(d.play){
     this.pos=d.from;this.run=true;this.playing=false;this.epoch=d.id;
     this.speed=d.rate;this.loop=d.loop;this.signal=true;
    }
    if(d.pause){this.playing=this.run=false;this.signal=false;}
    if(d.change){this.speed=d.rate;this.loop=d.loop;this.signal=true;}
   };
  }
  report(at,why){
   this.port.postMessage({id:this.epoch,when:at,from:this.pos,speed:this.playing?this.speed:0,loop:this.loop,why});
   this.signal=false;
  }
  process(_,outs){
   if(!this.run)return true;
   const total=12355350,src=this.data,L=outs[0][0],R=outs[0][1];
   if(!this.playing){
    if(this.available<Math.min(total,this.pos+44100*1.25))return true;
    this.playing=true;this.signal=true;
   }
   if(this.signal)this.report(currentFrame,'start');
   const v=this.speed;
   for(let i=0;i<L.length;i++){
    if(this.pos>=total){
     if(this.loop)this.pos-=total;
     else{this.pos=total;this.run=this.playing=false;this.report(currentFrame+i,'end');break;}
    }
    const k=this.pos|0;
    if(k+1>=this.available&&this.available<total){
     this.playing=false;this.report(currentFrame+i,'wait');break;
    }
    const f=this.pos-k,a=k*2,b=k+1<total?a+2:this.loop?0:a;
    L[i]=(src[a]+(src[b]-src[a])*f)/32768;
    R[i]=(src[a+1]+(src[b+1]-src[a+1])*f)/32768;
    this.pos+=v;
   }
   return true;
  }
 }
 registerProcessor('clean-mvx',Live);
}
const countSamples=12355350,Hz=44100;
let worker,generated=0,watermark=0,setupMusic,completed=false,stalls=0;
function progressAudio(){
 const el=Q('audioWait'),status=spans[spans.length-1];
 const need=Math.min(countSamples,Math.ceil(status?.from??head*Hz)+55125);
 el.hidden=!active||!!status&&status.why!=='wait'||generated>=need;
 if(!el.hidden)el.textContent='正在定位原声　'+Math.min(99,Math.floor(generated*100/need))+'%';
 Q('audioInfo').textContent='MVX　·　44.1 kHz　·　'+(completed?'已合成全曲':clock(generated/Hz)+' 已合成');
}
function requestMusic(at){
 if(completed||!active)return;
 const end=Math.min(countSamples,Math.ceil(at*Hz)+Hz*5);
 if(end>watermark+Hz||end===countSamples&&end>watermark||end<watermark-Hz){
  watermark=end;worker.postMessage({until:end});
 }
}
function audioFail(message){
 pause();
 Q('audioWait').hidden=false;
 Q('audioWait').textContent='音频错误　'+message;
}
async function preloadMusic(){
 if(Math.round(duration*Hz)!==countSamples)throw Error('MVX 时长校验失败');
 const [raw,score,bank,constants]=await Promise.all(mvxBlocks.map(unpack));
 const code=await WebAssembly.compile(raw);
 const url=URL.createObjectURL(new Blob(['('+mvxWorker.toString()+')()'],{type:'text/javascript'}));
 worker=new Worker(url);URL.revokeObjectURL(url);
 await new Promise((resolve,reject)=>{
  worker.onerror=ev=>reject(Error(ev.message));
  worker.onmessage=ev=>{if(ev.data.ready)resolve();};
  worker.postMessage({code,score,bank,constants},[score,bank,constants]);
 });
 worker.onerror=ev=>audioFail(ev.message);
 worker.onmessage=({data:d})=>{
  if(d.samples){
   generated=d.produced;
   voice.port.postMessage(d,[d.samples.buffer]);progressAudio();
  }
  if(d.complete){completed=true;progressAudio();}
 };
 progressAudio();
}
async function wire(){
 if(!audio){
  audio=new AudioContext({sampleRate:Hz,latencyHint:'interactive'});
  if(audio.sampleRate!==Hz)throw Error('当前设备无法建立 44.1 kHz 上下文');
  volumeNode=audio.createGain();volumeNode.gain.value=muted?0:+Q('volume').value/100;volumeNode.connect(audio.destination);
 }
 await audio.resume();
 if(!setupMusic)setupMusic=audio.audioWorklet.addModule('data:text/javascript;charset=utf-8,'+encodeURIComponent('('+mvxAudio.toString()+')()')).catch(e=>{setupMusic=null;throw e;});
 await setupMusic;
 if(voice)return;
 voice=new AudioWorkletNode(audio,'clean-mvx',{numberOfInputs:0,numberOfOutputs:1,outputChannelCount:[2]});
 voice.onprocessorerror=()=>audioFail('AudioWorklet 已停止');
 voice.port.onmessage=({data:d})=>{
  if(!active||d.id!==token)return;
  if(d.why==='wait')stalls++;
  spans.push(d);progressAudio();
 };
 voice.connect(volumeNode);
}
