// Phoenix data streams. One record is 16 words, including three signed input references.
struct Operator {
 int filter, width,height,passes,lookup,randSeed, parents[3],textKey;
 unsigned char parameters[16];
 int inputCount,parameterCount;
};
static_assert(sizeof(Operator)==64);
static Operator nodes[986];
static CphxSpline_float16* curves[986][4];
static unsigned short response[4096*4];
static unsigned char randomMap[256*256*4];
static float arguments[20];
EXPORT(graph) Operator* graph(){
 for(int i=0;i<StreamCount;i++)datastreams[i]=visual+((unsigned int*)visual)[i];
 readdword(Stream_Main);
 datastreams[Stream_Main]+=2*visual[79];
 int layers=readbyte(Stream_Main);
 for(int i=0;i<layers;i++){int n=readbyte(Stream_Main)&63;datastreams[Stream_Main]+=n;}
 skiptext(Stream_Shaders);
 int count=readbyte(Stream_Main);if(count!=28)__builtin_trap();
 int desc[28];
 for(int i=0;i<count;i++){desc[i]=readshort(Stream_Main);skiptext(Stream_Shaders);}
 int fonts=readbyte(Stream_Main);for(int i=0;i<fonts;i++)skiptext(Stream_ASCIIZ);
 if(readshort(Stream_Main)!=986 || readshort(Stream_Main)!=152)__builtin_trap();
 int pages=readbyte(Stream_Main),j=0;
 for(int i=0;i<pages;i++){
  int res=readbyte(Stream_Main),num=readshort(Stream_Main);
  for(int k=0;k<num;k++,j++){
   auto&n=nodes[j];
   n.width=1<<(res>>4);n.height=1<<(res&15);
   n.filter=readbyte(Stream_MaterialParam)&127;int f=desc[n.filter];
   n.parameterCount=(f>>3)&31;n.inputCount=(f>>1)&3;n.passes=f>>8&15;n.lookup=f>>12;
   for(int l=0;l<n.parameterCount;l++)n.parameters[l]=readbyte(Stream_Main);
   if(f&1)n.randSeed=readbyte(Stream_Main);
   for(int l=0;l<3;l++)n.parents[l]=l<n.inputCount?(short)readshort(Stream_TextureOperatorReference):-1;
   if(n.lookup==2){
    n.textKey=datastreams[Stream_Main]-visual;
    datastreams[Stream_Main]+=5;skiptext(Stream_ASCIIZ);
   }
   if(n.lookup==3)for(int l=0;l<4;l++)ImportSpline(curves[j][l]=new CphxSpline_float16);
  }
 }
 if(j!=986)__builtin_trap();
 for(int i=0;i<StreamCount;i++)if(datastreams[i]!=visual+offsets[0][i])__builtin_trap();
 return nodes;
}
EXPORT(shaderParams) float* shaderParams(){return arguments;}
EXPORT(preparePass) void* preparePass(int id,int pass){
 const auto&n=nodes[id];
 if(!pass)srand(n.randSeed);
 void*lookup=nullptr;
 if(n.lookup==3){
  for(int i=0;i<4096;i++)for(int k=0;k<4;k++){
   auto c=curves[id][k];c->CalculateValue(i/4095.f);
   response[i*4+k]=(unsigned short)(min(1,max(0,c->Value[0]))*65535);
  }
  lookup=response;
 }
 if(n.lookup==4){
  unsigned x=rand(),y=362436069,z=521288629;
  for(int i=0;i<256*256;i++)for(int k=0;k<4;k++){
   x^=x<<16;x^=x>>5;x^=x<<1;
   unsigned t=x;x=y;y=z;z=t^x^y;
   randomMap[4*i+(k==0?2:k==2?0:k)]=z;
  }
  lookup=randomMap;
 }
 arguments[0]=pass;
 for(int k=1;k<4;k++)arguments[k]=rand()/(float)RAND_MAX;
 for(int k=0;k<16;k++)arguments[k+4]=n.parameters[k]/255.f;
 return lookup;
}
EXPORT(releaseTint) void releaseTint(int id){
 delete[] sources[id].texels;sources[id]={};
}
EXPORT(needsTint) int needsTint(int id,int i){
 {
  auto&model=demo.Models[i];
  for(int j=0;j<model.Objects.NumItems();j++){
   auto o=model.Objects[j];if(o->Primitive==Mesh_Clone)continue;
   auto m=(CphxModelObject_Mesh*)o;
   for(int k=0;k<m->FilterCount;k++){
    auto&f=m->FilterData[k];
    if(f.Type==ModelFilter_TintMesh&&*(unsigned short*)f.filtertransform==id)return 1;
   }
  }
 }
 return 0;
}
