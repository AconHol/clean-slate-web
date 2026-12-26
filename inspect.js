// Encode the unsigned normalized words directly. Canvas.toBlob would quantize to 8 bits.
async function png16(raw,w,h){
 const be=n=>new Uint8Array([n>>>24,n>>>16,n>>>8,n]);
 const table=Uint32Array.from({length:256},(_,c)=>{
  for(let i=0;i<8;i++)c=(c>>>1)^((c&1)?0xedb88320:0);
  return c;
 });
 function chunk(name,data){
  const tag=new TextEncoder().encode(name);
  let crc=0xffffffff;
  for(const buf of [tag,data])for(let i=0;i<buf.length;i++)crc=(crc>>>8)^table[(crc^buf[i])&255];
  return [be(data.length),tag,data,be(~crc)];
 }
 const header=new Uint8Array([...be(w),...be(h),16,6,0,0,0]);
 // Stream scanlines to bound memory usage for 4096² images. Use the PNG Sub filter.
 let y=0;
 const src=new ReadableStream({pull(c){
  if(y>=h){c.close();return;}
  const end=Math.min(y+32,h),block=new Uint8Array((end-y)*(8*w+1));
  let off=0;
  for(;y<end;y++){
   block[off++]=1;
   for(let x=0;x<w*4;x++){
    const i=4*w*y+x,v=raw[i],a=x>=4?raw[i-4]:0;
    block[off++]=(v>>>8)-(a>>>8);block[off++]=v-a;
   }
  }
  c.enqueue(block);
 }});
 const data=new Uint8Array(await new Response(src.pipeThrough(new CompressionStream('deflate'))).arrayBuffer());
 return new Blob([new Uint8Array([137,80,78,71,13,10,26,10]),...chunk('IHDR',header),...chunk('IDAT',data),...chunk('IEND',new Uint8Array())],{type:'image/png'});
}
function attachInspector(world){
 const dlg=Q('inspector'),pick=Q('surface'),canvas=Q('swatch'),view=Q('channel'),download=Q('raw');
 const d=diagnostics;
 const num=v=>v.toLocaleString('en-US'),counts=layout.objects.reduce(([a,b],o)=>[a+o.n,b+o.count/3],[0,0]);
 const dims=Object.values(layout.textures);
 for(const [i,w,h] of dims)pick.add(new Option('纹理 '+String(i).padStart(3,'0')+'　'+w+' × '+h,i));
 pick.value='100';
 Q('built').textContent=num(d.nodes)+' 个节点，'+num(d.passes)+' 次滤镜运算，生成 '+d.textures+' 张纹理。渲染时保留 '+dims.length+' 张，可在下方检查。';
 Q('modelCount').textContent='98 个模型，'+d.meshCount+' 个网格，'+num(counts[0])+' 个顶点，'+num(counts[1])+' 个三角形。';
 Q('calibration').textContent=!d.calibration?'当前使用原始生成值，未启用数值校正。':
  '已校正 '+d.adjusted.filter(s=>s[0]==='t').length+' 张纹理和 '+d.adjusted.filter(s=>s[0]==='m').length+' 个网格。'+
  (d.different.length?'部分生成值与校正基准不同，已保留设备原值。':'')+
  (verifyOutputs?' 全量校验通过 '+d.verified.length+'/152 张纹理、'+d.meshes.length+'/197 组顶点及 '+d.indices.length+'/197 组索引。':'');
 let raw=null,last=-1,run=0;
 function update(){
  const [id,w,h]=layout.textures[pick.value];
  if(last!==id){
   raw=null;last=-1;
   raw=world.read(world.maps[id],w,h);last=id;
   const token=++run;
   Q('result').textContent='设备生成值';
   if(d.calibration){
    Q('result').textContent='正在校验…';
    sha(raw).then(hash=>{
     if(token===run)Q('result').textContent=hash===texHashes[id]?'与原生数据一致':'与原生数据有差异';
    }).catch(()=>{if(token===run)Q('result').textContent='无法校验';});
   }
  }
  const scale=Math.min(1,768/Math.max(w,h)),u=canvas.width=w*scale,v=canvas.height=h*scale;
  const ctx=canvas.getContext('2d',{alpha:false}),frame=ctx.createImageData(u,v),a=frame.data;
  const k=+view.value;
  for(let y=0;y<v;y++)for(let x=0;x<u;x++){
   const i=(Math.floor(y/scale)*w+Math.floor(x/scale))*4,p=(y*u+x)*4;
   for(let j=0;j<3;j++)a[p+j]=raw[i+(k<0?j:k)]/257;
   a[p+3]=255;
  }
  ctx.putImageData(frame,0,0);
 }
 pick.onchange=view.onchange=update;
 Q('inspect').onclick=()=>{
  pause();dlg.showModal();Q('cost').textContent='生成耗时 '+(d.ms.mesh/1000).toFixed(1)+' 秒　·　WASM 内存 '+(d.heap/1048576).toFixed(1)+' MiB';
  update();
 };
 dlg.onclose=()=>{run++;raw=null;last=-1;};
 download.onclick=async()=>{
  const [id,w,h]=layout.textures[pick.value],name=download.textContent;
  download.disabled=true;download.textContent='编码中…';
  try{save(await png16(raw,w,h),'Phoenix-'+id+'-'+w+'x'+h+'-RGBA16.png');}
  catch(e){Q('result').textContent=e.message;}
  finally{download.disabled=false;download.textContent=name;}
 };
}

