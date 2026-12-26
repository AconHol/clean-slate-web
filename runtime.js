// Run the original scene loader once. Replay simulation ticks on seeks.
// No network or WASI imports. The embedded module works over file:// as well.
function startPhoenix(module){
 let e,last=-1,packet;
 function reset(){
  e=new WebAssembly.Instance(module).exports;
  e._initialize();
  if(e.init()!==213)throw Error('Phoenix 工程读取失败');
  last=-1;
 }
 reset();
 return function(frame){
  if(last===frame)return packet;
  if(frame<last)reset();
  if(frame>last+1)e.advance(last+1,frame);
  const ptr=e.evaluate(frame),len=e.size(),buf=e.memory.buffer,table=e.materials(),words=e.count()*24;
  last=frame;
  return packet={fx:new Float32Array(buf,e.effectTable(),4096),ints:new Int32Array(buf,ptr,len),floats:new Float32Array(buf,ptr,len),
   materials:{i:new Int32Array(buf,table,words),f:new Float32Array(buf,table,words)}};
 };
}
