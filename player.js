let active=false,current=0,mode='all',rate=1,loop=true,handle;
const whole=!!layout.segments;
const fps=120,total=whole?layout.total:512;
const pad=(n,k=2)=>String(n).padStart(k,'0');
function clock(sec){
 const n=Math.round(sec*1000);
 return pad(Math.floor(n/60000))+':'+pad(Math.floor(n/1000)%60)+'.'+pad(n%1000,3);
}
const cuts=whole?[{frame:0,name:'序幕'},...layout.events.map(e=>({frame:e.start,name:e.name+'  /  '+e.clip}))]:[{frame:0,name:'A　浅绿棚景'},{frame:284,name:'B　蓝色斜纹'}];
const tickAt=f=>whole?f:f<284?10467+f:27305+f-284;
function show(f){
 current=Math.min(total-1,Math.max(0,Math.floor(f)));
 const count=engine.draw(current,mode);
 Q('seek').value=current;
 Q('seek').style.setProperty('--fill',(100*current/(total-1))+'%');
 Q('now').textContent=clock(current/fps);
 Q('time').textContent='原片 '+clock(tickAt(current)/120);
 Q('metric').textContent=(whole?count+' 个实例　':'')+'帧 '+(current+1)+' / '+total;
 let i=cuts.length-1;
 while(i>0&&cuts[i].frame>current)i--;
 Q('jump').selectedIndex=i;
}
// 原作以 120 Hz 为视觉时间轴。声音以 44100 Hz 合成。
// 只让音频设备推进播放进度，渲染过慢时直接取当前音频所在的帧。
const duration=total/fps;
let audio,volumeNode,voice,muted=false,token=0,head=0,spans=[],lastOut=0;

function outputTime(){
 // 直接用设备输出位置。只在两个输出时间戳之间用性能时钟插值。
 const t=audio.getOutputTimestamp?.(),rendered=audio.currentTime;
 let now=rendered-(audio.baseLatency||0)-(audio.outputLatency||0);
 if(t?.performanceTime>0&&audio.state==='running'){
  const age=(performance.now()-t.performanceTime)/1000;
  // 部分 Windows 音频设备会给出未来的 performanceTime，不能向过去外推。
  if(age<.25)now=t.contextTime+Math.max(0,age);
 }
 lastOut=Math.max(lastOut,Math.min(now,rendered));
 return lastOut;
}
function position(){
 if(!voice||!spans.length)return head;
 const out=outputTime()*Hz;
 while(spans.length>1&&spans[1].when<=out)spans.shift();
 const span=spans[0],sample=span.from+Math.max(0,out-span.when)*span.speed;
 return (span.loop?sample%countSamples:Math.min(countSamples,sample))/Hz;
}
function seek(f){
 pause();show(Number.isFinite(f)?f:0);head=current/fps;
 Q('launch').hidden=true;
}
function cycle(){
 if(!active||!voice)return;
 const sec=position();
 if(sec>=duration){pause();head=duration;show(total-1);return;}
 requestMusic(sec);
 const next=Math.floor(sec*fps+1e-8);
 if(next!==current)show(next);
 handle=requestAnimationFrame(cycle);
}
function icon(){
 Q('play').innerHTML='<svg viewBox="0 0 24 24">'+(active?'<path d="M6 4h4v16H6zm8 0h4v16h-4z"/>':'<path d="M6 3l14 9-14 9Z"/>')+'</svg>';
 Q('play').setAttribute('aria-label',active?'暂停':'播放');
}
function setVolume(){
 const level=muted?0:+Q('volume').value/100;
 if(volumeNode)volumeNode.gain.setTargetAtTime(level,audio.currentTime,.005);
 Q('mute').classList.toggle('silent',!level);
 Q('mute').title=level?'静音（M）':'取消静音（M）';
 Q('mute').setAttribute('aria-label',Q('mute').title);
}
function pause(){
 if(!active)return;
 head=position();active=false;token++;cancelAnimationFrame(handle);
 if(voice)voice.port.postMessage({pause:true});
 if(worker&&!completed){watermark=generated;worker.postMessage({until:generated});}
 spans=[];progressAudio();
 const f=Math.min(total-1,Math.floor(head*fps+1e-8));
 if(f!==current)show(f);
 icon();
}
async function toggle(){
 if(active){pause();return;}
 if(head>=duration){head=0;show(0);}
 Q('launch').hidden=true;
 active=true;icon();
 const id=++token;
 try{
  spans=[];
  await wire();
  if(id!==token||!active)return;
  head=Math.round(head*Hz)/Hz;
  voice.port.postMessage({play:true,id,from:Math.round(head*Hz),rate,loop});
  requestMusic(head);progressAudio();handle=requestAnimationFrame(cycle);
 }catch(e){console.error(e);if(id===token)audioFail(e.message);}
}
function updateSpeed(){
 if(active&&voice)voice.port.postMessage({change:true,rate,loop});
}
function changeRate(){rate=+Q('speed').value;updateSpeed();}
function changeLoop(){loop=!loop;Q('loop').classList.toggle('active',loop);updateSpeed();}

function step(d){pause();seek(current+d);}
function save(blob,name){
 const a=document.createElement('a');a.href=URL.createObjectURL(blob);a.download=name;a.click();
 setTimeout(()=>URL.revokeObjectURL(a.href),10000);
}
function start(){
 Q('lamp').onclick=()=>{document.querySelector('[data-mode="all"]').click();seek(31457);};
 const opts=new URLSearchParams(location.search);
 const h=Number(opts.get('h'));
 if([360,540,720,1080,1440,2160].includes(h))Q('size').value=h*16/9;
 Q('seek').max=total-1;
 Q('length').textContent=clock(total/fps);
 cuts.forEach((item,i)=>Q('jump').add(new Option((whole?clock(item.frame/fps).slice(0,5)+'　':'')+item.name,i)));
 Q('jump').onchange=()=>{pause();seek(cuts[Q('jump').selectedIndex].frame);};
 Q('seek').oninput=()=>seek(+Q('seek').value);
 Q('speed').onchange=changeRate;
 Q('aa').onchange=()=>show(current);
 Q('volume').oninput=()=>{muted=false;setVolume();};
 Q('mute').onclick=()=>{muted=!muted;if(!+Q('volume').value){Q('volume').value=75;muted=false;}setVolume();};
 Q('launch').onclick=toggle;
 document.querySelectorAll('select').forEach(el=>el.addEventListener('change',()=>el.blur()));
 setVolume();
 Q('size').onchange=()=>{engine.resize(+Q('size').value);show(current);};
 Q('play').onclick=toggle;Q('stage').onclick=toggle;
 Q('prev').onclick=()=>step(-1);
 Q('next').onclick=()=>step(1);
 Q('loop').onclick=changeLoop;
 const full=()=>document.fullscreenElement?document.exitFullscreen():Q('panel').requestFullscreen();
 Q('fs').onclick=full;
 Q('stage').ondblclick=full;
 Q('save').onclick=()=>{pause();Q('launch').hidden=true;Q('stage').toBlob(blob=>save(blob,'CleanSlate-'+tickAt(current)+'.png'));};
 Q('download').onclick=async()=>{
  pause();Q('launch').hidden=true;const el=Q('download'),old=el.innerHTML;el.disabled=true;el.textContent='导出中…';
  try{
   const f=current;
   const {groups,source}=engine.snapshot(f,mode);
   if(!groups.length){alert('此帧在当前图层没有可导出的网格。');return;}
   const blob=await buildGLB(groups,source,tickAt(f));
   save(blob,'CleanSlate-'+tickAt(f)+'-'+mode+'.glb');
  }catch(e){console.error(e);alert('导出失败。'+e.message);}
  finally{el.innerHTML=old;el.disabled=false;}
 };
 document.querySelectorAll('[data-mode]').forEach(b=>b.onclick=()=>{
  Q('launch').hidden=true;mode=b.dataset.mode;
  document.querySelectorAll('[data-mode]').forEach(x=>x.classList.toggle('active',x===b));
  show(current);
 });
 document.addEventListener('keydown',e=>{
  if(Q('inspector').open||e.altKey||e.metaKey||e.ctrlKey||e.target.tagName==='SELECT')return;
  if(e.code==='Space')toggle();
  else if(e.code==='ArrowLeft')step(-1);
  else if(e.code==='ArrowRight')step(1);
  else if(e.code==='KeyF')full();
  else if(e.code==='KeyM')Q('mute').click();
  else if(e.code==='Home'){pause();seek(0);}
  else return;
  e.preventDefault();
 });
 document.addEventListener('visibilitychange',()=>{if(document.hidden)pause();});
 Q('stage').addEventListener('webglcontextlost',()=>{pause();document.body.removeAttribute('data-ready');Q('notice').textContent='显卡上下文已丢失，请刷新页面重新载入。';});
 engine.resize(+Q('size').value);
 seek(Math.round(Number(opts.get('t')||0)*fps));icon();
 if(!opts.has('pause')&&!opts.has('t')){
  const cover=Q('cover'),stage=Q('stage');
  cover.width=stage.width;cover.height=stage.height;
  engine.draw(whole?3285:429,'all');
  cover.getContext('2d',{alpha:false}).drawImage(stage,0,0);
  show(0);
  Q('launch').hidden=false;
 }
}
