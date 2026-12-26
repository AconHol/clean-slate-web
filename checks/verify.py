"""Offline Chrome checks. Run from here with the path to an existing standalone page."""
from playwright.sync_api import sync_playwright
import sys,time,json
from pathlib import Path
ref='431a5414a6a60a60adb604cd7c2f1bfe2e6233c2c26c6060446ca17d3807b650'
f=Path(sys.argv[1]).resolve()
mode=sys.argv[2] if len(sys.argv)>2 else 'new'
report=Path(mode+'.json')
def write():
 report.write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf8')
def log(*a):print(*a,flush=True)
with sync_playwright() as p:
 b=p.chromium.launch(channel='chrome',headless=True,args=['--enable-gpu','--use-angle=d3d11','--ignore-gpu-blocklist','--disable-extensions','--disable-gpu-watchdog','--mute-audio'])
 page=b.new_page(viewport=dict(width=1440,height=970),device_scale_factor=1,offline=True)
 errors=[]
 def err(e):
  errors.append(str(e)[:350]);log('error',errors[-1])
 page.on('pageerror',err)
 page.on('console',lambda m:err(m.text) if m.type=='error' else None)
 page.goto(f.as_uri()+'?verify&h=720',timeout=120000)
 ev=page.evaluate
 page.wait_for_function("document.body.dataset.ready||document.body.dataset.error",timeout=220000)
 assert ev('!!document.body.dataset.ready'), (ev("document.body.innerText.slice(0,400)"),errors)
 data=ev("""()=>{const d=diagnostics,g=engine.gl,v=g.getExtension('WEBGL_debug_renderer_info');
 return {ms:d.ready,heap:d.heap,textures:d.textures,meshes:d.meshCount,calibration:d.calibration,adjusted:d.adjusted.length,retried:d.retried||[],different:d.different,
 full:[d.verified.length,d.meshes.length,d.indices.length],gpu:v?g.getParameter(v.UNMASKED_RENDERER_WEBGL):'',browser:navigator.userAgent,
 size:[g.drawingBufferWidth,g.drawingBufferHeight],aa:Q('aa').value}}""")
 data['errors']=errors
 log(data);write()
 assert data['full']==[152,197,197] and not data['different'] and data['adjusted']==30
 if mode!='playback':
  if mode=='new':
   page.screenshot(path='check.png')
  data['images']=ev("""async frames=>{let hashes={};const g=engine.gl;const a=new Uint8Array(g.drawingBufferWidth*g.drawingBufferHeight*4);
  for(let f of frames){seek(f);g.readPixels(0,0,g.drawingBufferWidth,g.drawingBufferHeight,g.RGBA,g.UNSIGNED_BYTE,a);hashes[f]=await sha(a)}
  if(g.getError()!==0)throw Error('readback');return hashes}""",[0,3285,10467,16810,27305,31456,31457,32283,33619])
  ev('seek(0);Q("launch").hidden=false')
  write()
  if mode!='baseline':
   assert data['images']==json.loads(Path('baseline.json').read_text(encoding='utf8'))['images'],'frame mismatch'
   log('9 frames match')
   data['resolutions']=ev("""()=>{let sizes=[];for(const width of [1920,3840,1280]){
    Q('size').value=width;Q('size').onchange();seek(31457);const g=engine.gl;
    let pix=new Uint8Array(4);g.readPixels(g.drawingBufferWidth/2,g.drawingBufferHeight/2,1,1,g.RGBA,g.UNSIGNED_BYTE,pix);
    sizes.push([g.drawingBufferWidth,g.drawingBufferHeight,g.getError()])}
    seek(0);Q('launch').hidden=false;return sizes}""")
   assert data['resolutions']==[[1920,1080,0],[3840,2160,0],[1280,720,0]]
   page.locator('#inspect').click()
   page.locator('#surface').select_option("100")
   page.wait_for_function("Q('result').textContent.includes('一致')")
   data['inspector']=ev("Q('result').textContent")
   ev("Q('inspector').close()")
 if mode=='retry':
  assert set([106,109,131])<=set(data['retried'])
 if mode not in ('baseline','retry'):
  ev("""()=>{window.hashbuf=new Int16Array(countSamples*2);const cb=worker.onmessage;worker.onmessage=e=>{
   const {samples,produced}=e.data;if(samples)hashbuf.set(samples,produced*2-samples.length);cb(e)};
   window.anchors=[];window.monitor=[];}""")
  if mode=='playback':
   ev("""()=>{const create=wire;window.capture=new Int16Array(2*countSamples);window.firstFrame=-1;window.lastFrame=-1;window.discontinuities=0;
   wire=async()=>{
    await create();
    const source=`class Monitor extends AudioWorkletProcessor{
     constructor(){super();this.a=new Int16Array(16384);this.i=0}
     process(inputs){
      let l=inputs[0][0],r=inputs[0][1];if(!l||!r)return true;
      if(!this.i)this.start=currentFrame;
      for(let i=0;i<l.length;i++){this.a[this.i++]=l[i]*32768;this.a[this.i++]=r[i]*32768}
      if(this.i===this.a.length){this.port.postMessage({start:this.start,pcm:this.a});this.i=0}
      return true
     }
    } registerProcessor('monitor-node',Monitor);`;
    await audio.audioWorklet.addModule("data:text/javascript,"+encodeURIComponent(source));
    const m=window.testCapture=new AudioWorkletNode(audio,'monitor-node');
    m.port.onmessage=({data:d})=>{
     if(firstFrame<0&&spans.length)firstFrame=spans[0].when;
     if(firstFrame<0)return;
     const start=2*(d.start-firstFrame),end=Math.min(start+d.pcm.length,capture.length);
     if(end<=0||start>=capture.length)return;
     const at=Math.max(start,0);
     if(at!==Math.max(0,lastFrame))discontinuities++;
     capture.set(d.pcm.subarray(at-start,end-start),at);lastFrame=end;
    };
    voice.connect(m);m.connect(audio.destination)
   };
   const draw=show;window.syncStats={draws:0,maxTicks:0,over2:0};
   show=f=>{if(active&&spans.length){const gap=Math.abs(f-Math.floor(position()*120+1e-8));
   syncStats.draws++;syncStats.maxTicks=Math.max(gap,syncStats.maxTicks);if(gap>2)syncStats.over2++}draw(f)};
   }""")
  t=time.monotonic()
  page.locator('#launch').click()
  page.wait_for_function('active&&current>24',timeout=15000)
  data['startSeconds']=round(time.monotonic()-t,3)
  ev("""()=>{window.testNode=audio.createAnalyser();volumeNode.connect(testNode);
  let h=voice.port.onmessage;voice.port.onmessage=e=>{anchors.push(e.data);h(e)};
  window.rms=()=>{let arr=new Float32Array(testNode.fftSize);testNode.getFloatTimeDomainData(arr);
    return Math.sqrt(arr.reduce((s,x)=>s+x*x,0)/arr.length)};}""")
  page.wait_for_function("rms()>0.0001",timeout=12000)
  data['initial']=ev("({rms:rms(),sampleRate:audio.sampleRate,frame:current,generated,first:spans[0]})")
  log(data['initial']);write()
  if mode=='playback':
   for i in range(64):
    page.wait_for_timeout(5000)
    v=ev('({frame:current,sec:position(),stalls,generated,completed,active,rms:rms()})')
    if i%5==0:log(v)
    data.setdefault('playback',[]).append(v)
    assert v['active']
    if v['completed'] and v['frame']<1500:break
   assert v['completed'] and v['frame']<1500 and v['stalls']==0
   page.wait_for_timeout(450)
   data['worklet']=ev("async()=>({pcm:await sha(capture),firstFrame,lastFrame,discontinuities,syncStats})")
   log(data['worklet']);write()
   assert data['worklet']['pcm']==ref and data['worklet']['discontinuities']==0
  else:
   ev("Q('mute').click()")
   page.wait_for_function("rms()<1e-6",timeout=3000)
   ev("Q('mute').click()")
   page.wait_for_function("rms()>1e-4",timeout=5000)
   ev("Q('speed').selectedIndex=0;changeRate()")
   page.wait_for_timeout(650)
   data['rate']=ev("({requested:rate,actual:spans[0].speed,frame:current,head:position()})")
   assert data['rate']['requested']==data['rate']['actual']
   ev("pause();rate=1")
   n=ev("current")
   page.wait_for_timeout(350)
   assert ev('current')==n
   ev("seek(3);toggle()")
   page.wait_for_function("active&&current>10&&current<150",timeout=5000)
   ev("pause();Q('speed').value=2;changeRate();seek(0);toggle()")
   page.wait_for_function("active&&spans.length&&spans[0].speed===2&&current>90",timeout=5000)
   ev("pause();Q('speed').value=1;changeRate()")
   t=time.monotonic()
   ev("seek(total-120);toggle()")
   page.wait_for_function("completed&&active&&current<480",timeout=210000)
   data['seekLoopSeconds']=round(time.monotonic()-t,3)
   ev("pause();changeLoop();seek(total-60);toggle()")
   page.wait_for_function('!active&&current===total-1',timeout=5000)
   data['endFrame']=ev('current')
  data['audio']=ev("async()=>({pcm:await sha(hashbuf),stalls,generated,completed,anchors,active})")
  log(data['audio']);write()
  assert data['audio']['pcm']==ref and data['audio']['stalls']==0
 assert not errors,errors
 log('passed',mode)
 write()
 b.close()

