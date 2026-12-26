// Frame packets are valid until the next call to evaluate().
struct Packet {int maps[5],tech,layer,mesh;float data[16];};
static int output[262144],pos,used;
static Packet packets[16384];
static void put(int k){if(pos>=262144)__builtin_trap();output[pos++]=k;}
static void copyFloats(const void*src,int n){if(pos+n>262144)__builtin_trap();memcpy(output+pos,src,4*n);pos+=n;}
static int textureID(ID3D11ShaderResourceView*p){return int(p)-1;}
void emitPost(CphxMaterialTechnique*t,CphxMaterialPassConstantState*p){
 int id=t-demo.Techniques;
 if(id!=7&&id!=19&&id!=15&&id!=10&&id!=11)return;
 put(-3);put(id);put(textureID(p->Textures[0]));
 float f[12]={};
 memcpy(f,p->ConstantData,min(p->ConstantDataSize,24));
 memcpy(f+6,p->AnimatedData,min(p->AnimatedDataSize,24));
 copyFloats(f,12);
}
void CphxScene::Render(bool,bool,int){
 bool start=true;
 for(int l=1;l<LayerCount;l++){
  auto &list=RenderLayers[l]->RenderInstances;
  for(int j=0;j<list.NumItems();j++){
   auto ri=list[j];
   if(start){
    start=false;put(-2);put(int(this-demo.Scenes));put(LightCount);
    copyFloats(&phxViewMatrix,16);copyFloats(&phxProjectionMatrix,16);copyFloats(&phxCameraPos,4);copyFloats(Lights,192);
   }
   if(!ri->VertexBuffer||!ri->TriIndexCount)continue;
   if(used>=16384)__builtin_trap();
   Packet &p=packets[used];
   p.tech=int(ri->PS)-1;p.layer=l;p.mesh=int(ri->VertexBuffer)-1;
   for(int j=0;j<5;j++)p.maps[j]=textureID(ri->Textures[j]);
   for(int j=0;j<16;j++)p.data[j]=isfinite(ri->MaterialData[j])?ri->MaterialData[j]:0;
   put(used++);
   for(int j=0;j<4;j++)copyFloats(ri->Matrices[0].m[j],3);
  }
 }
}
#define EXPORT(k) extern "C" __attribute__((export_name(#k)))
// Each effect receives a 16-float row keyed by 10 * technique + pass.
// The last four entries carry source/dest blend, event time, and map 1.
static float effects[256][16];
void emitEffects(CphxMaterialTechnique*tech,CphxMaterialPassConstantState**state,float t){
 if(simOnly)return;
 const int k=10*(tech-demo.Techniques);
 for(int j=0;j<tech->PassCount;j++){
  const auto p=state[j];auto row=effects[k+j];
  memcpy(row,p->ConstantData,min(p->ConstantDataSize,48));
  const int offset=min(p->ConstantDataSize/4,12);
  memcpy(row+offset,p->AnimatedData,min(p->AnimatedDataSize,(12-offset)*4));
  row[12]=p->blendCode&15;row[13]=p->blendCode>>4;row[14]=t;row[15]=textureID(p->Textures[1]);
 }
}
EXPORT(effectTable) float* effectTable(){return effects[0];}
EXPORT(advance) void advance(int a,int b){simOnly=true; for(int i=a;i<b;i++){pos=used=0;demo.Timeline.Render(i,true,false);}simOnly=false;}
EXPORT(init) int init(){demo.LoadProject();return demo.Timeline.EventCount;}
EXPORT(materials) Packet* materials(){return packets;}
EXPORT(size) int size(){return pos;}
EXPORT(count) int count(){return used;}
EXPORT(evaluate) int* evaluate(int tick){
 memset(effects,0,sizeof(effects));pos=used=0;put(-1);put(tick);demo.Timeline.Render((float)tick,true,false);return output;
}
