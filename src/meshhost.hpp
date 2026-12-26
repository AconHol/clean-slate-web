// Instead of locking D3D buffers, return the generated streams to JS.
struct BufferSet{
 PHXVERTEXDATA* vertices;int* indices;int* wires;
 int vertexCount,indexCount,wireCount;
};
static BufferSet generated[197];
static int activeID;
struct TintSource{int dwWidth,dwHeight;unsigned short* texels;};
static TintSource sources[152];
EXPORT(tint) unsigned short* tint(int i,int w,int h){
 auto&s=sources[i];s.dwWidth=w;s.dwHeight=h;return s.texels=new unsigned short[w*h*4];
}
EXPORT(streams) BufferSet* streams(int i){return &generated[i];}
EXPORT(release) void release(int i){
 auto&g=generated[i];delete[] g.vertices;delete[] g.indices;delete[] g.wires;g={};
}
// Only the system glyph outline points and GLU face topology are platform specific.
// Extrusion, positioning, normals and the rest of the model go through Phoenix.
static unsigned char* glyphs;
static int glyphsize;
EXPORT(allocateGlyphs) unsigned char* allocateGlyphs(int n){glyphsize=n;return glyphs=new unsigned char[n];}
void CphxMesh::CreateText(unsigned char font,char*text,unsigned char deviation){
 for(auto p=glyphs;p<glyphs+glyphsize;){
  int*header=(int*)p;
  int count=header[3],n=header[4];
  float*points=(float*)(p+20);
  unsigned short*corners=(unsigned short*)(points+count*2);
  p=(unsigned char*)(corners+n);
  if(header[0]!=text-(char*)visual)continue;
  if(header[1]!=font||header[2]!=deviation)__builtin_trap();
  for(int i=0;i<count;i++){
   AddVertex(points[2*i],points[2*i+1],0);
   AddVertex(points[2*i],points[2*i+1],1);
  }
  for(int i=0;i<n;i+=3){
   int ids[3]={corners[i]&~1,corners[i+1]&~1,corners[i+2]&~1};
   AddPolygon(ids[2],ids[1],ids[0]);
   AddPolygon(ids[0]+1,ids[1]+1,ids[2]+1);
   for(int j=0;j<3;j++)if(corners[i+j]&1){
    int a=ids[j],b=ids[(j+1)%3];AddPolygon(b,b+1,a+1,a);
   }
  }
  float minimum=0,maximum=0;
  for(int j=0;j<Vertices.NumItems();j++){
   auto&v=Vertices[j].Position;v.x*=.1f;v.y*=.1f;
   minimum=min(minimum,v.x);maximum=max(maximum,v.x);
  }
  for(int j=0;j<Vertices.NumItems();j++)Vertices[j].Position.x-=(maximum+minimum)*.5f;
  return;
 }
 __builtin_trap();
}

