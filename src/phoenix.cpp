// Adapted from Conspiracy apEx / Phoenix, CC BY-NC 4.0. See ../NOTICE.md.
#include "portable.hpp"
struct CphxRenderTarget {};
class CphxVertex;
class CphxPolygon;
bool phxDone,simOnly;
using D3D11_COMPARISON_FUNC=int;
using D3D11_CULL_MODE=int;
using ID3D11BlendState=int;
using ID3D11Buffer=int;
using ID3D11DepthStencilState=int;
using ID3D11DomainShader=int;
using ID3D11GeometryShader=int;
using ID3D11HullShader=int;
using ID3D11PixelShader=int;
using ID3D11RasterizerState=int;
using ID3D11ShaderResourceView=int;
using ID3D11Texture2D=int;
using ID3D11VertexShader=int;

// Phoenix/PhoenixConfig.h

#define PHX_MESH_CUBE
#define PHX_MESH_SPHERE
#define PHX_MESH_PLANE
#define PHX_MESH_CONE
#define PHX_MESH_CYLINDER
#define PHX_MESH_ARC
#define PHX_MESH_LINE
#define PHX_MESH_SPLINE
#define PHX_MESH_LOFT
#define PHX_MESH_COPY
#define PHX_MESH_CREATEGEOSPHERE
#define PHX_MESH_CREATETEXT
#define PHX_MESH_SCATTER
#define PHX_MESH_MERGE
#define PHX_MESH_CALCULATETINT
#define PHX_MESH_CALCULATETINTSHAPE
#define PHX_MESH_MAPXFORM
#define PHX_MESH_BEVEL
#define PHX_MESH_REPLICATE
#define PHX_MESH_SMOOTH
#define PHX_MESH_NORMALDEFORM
#define PHX_MESH_CSG
#define PHX_MESH_GREEBLE
#define PHX_MESH_INVERT
#define PHX_MESH_SAVEPOS2
#define PHX_MESH_UV_HAS_CLIPPING
#define PHX_OBJ_MODEL
#define PHX_OBJ_LIGHT
#define PHX_OBJ_CAMEYE
#define PHX_OBJ_DUMMY
#define PHX_OBJ_SUBSCENE
#define PHX_OBJ_EMITTER
#define PHX_OBJ_EMITTERCPU
#define PHX_OBJ_PARTICLEDRAG
#define PHX_OBJ_PARTICLEGRAVITY
#define PHX_OBJ_PARTICLETURBULENCE
#define PHX_OBJ_PARTICLEVORTEX
#define PHX_OBJ_LOGICOBJECT
#define PHX_HAS_STANDARD_PARTICLES
#define PHX_HAS_MESH_PARTICLES
#define PHX_HAS_SUBSCENE_PARTICLES
#define PHX_HAS_PARTICLE_SORTING
#define PHX_EVENT_ENDDEMO
#define PHX_EVENT_RENDERDEMO
#define PHX_EVENT_SHADERTOY
#define PHX_EVENT_RENDERSCENE
#define PHX_EVENT_PARTICLECALC
#define PHX_EVENT_CAMOVERRIDE
#define SPLINE_INTERPOLATION_CONSTANT
#define SPLINE_INTERPOLATION_LINEAR
#define SPLINE_INTERPOLATION_CUBIC
#define SPLINE_INTERPOLATION_BEZIER
#define SPLINE_INTERPOLATION_SLERP
#define SPLINE_INTERPOLATION_SQUAD
#define SPLINE_WAVEFORM_SIN
#define SPLINE_WAVEFORM_SQUARE
#define SPLINE_WAVEFORM_TRIANGLE
#define SPLINE_WAVEFORM_SAWTOOTH
#define SPLINE_WAVEFORM_NOISE
#define SPLINE_WAVEFORM_HASADDITIVE
#define SPLINE_HASZEROKEYEXPORT
#define HAS_TECH_PARAMS
#define PHX_SPLINE_WAVEFORM_SUPPORT
#define PHX_ARBARO_HAVE_HELIX_SUPPORT
#define PHX_ARBARO_HAVE_PRUNING
#define PHX_ARBARO_HAVE_FAN_LEAVES
#define PHX_ARBARO_HAVE_NEGATIVE_TRUNK_ROTANGLE
#define PHX_ARBARO_HAS_SHAPE_CONICAL
#define PHX_ARBARO_HAS_SHAPE_SPHERICAL
#define PHX_ARBARO_HAS_SHAPE_HEMISPHERICAL
#define PHX_ARBARO_HAS_SHAPE_CYLINDRICAL
#define PHX_ARBARO_HAS_SHAPE_TAPERED_CYLINDRICAL
#define PHX_ARBARO_HAS_SHAPE_FLAME
#define PHX_ARBARO_HAS_SHAPE_INVERSE_CONICAL
#define PHX_ARBARO_HAS_SHAPE_TEND_FLAME
#define PHX_SCATTER_HAS_VERTEX_SUPPORT
#define PHX_SCATTER_HAS_EDGE_SUPPORT
#define PHX_SCATTER_HAS_POLY_SUPPORT
#define PHX_SCATTER_HAS_POLY_MORE_THAN_1_INSTANCE_SUPPORT
#define PHX_SCATTER_HAS_ORIENTATION_ORIGINAL
#define PHX_SCATTER_HAS_ORIENTATION_NORMAL
#define PHX_SCATTER_HAS_ORIENTATION_NORMALROTATE
#define PHX_SCATTER_HAS_ORIENTATION_FULLROTATE
#define PHX_QUATERNION_HAS_QUADRATIC
#define PHX_HAS_NON_DEMO_RELATIVE_RENDERTARGETS
#define PHX_HAS_SCENE_OBJECT_HIERARCHIES
#define LTC1
#define LTC2


// Phoenix/phxarray.h

#ifdef PHX_MINIMAL_BUILD
#else
#endif
template <typename ItemType> class CphxArray
{
protected:
  int Capacity;
  void Expand( int AddedItemCount )
  {
    ItemType *NewArray = new ItemType[ Capacity + AddedItemCount ];
    for ( int x = 0; x < ItemCount; x++ )
      NewArray[ x ] = Array[ x ];
    if ( Array )
      delete[] Array;
    Array = NewArray;
    Capacity += AddedItemCount;
  }
#ifndef PHX_MINIMAL_BUILD
   int GetCapacity() const
  {
    return Capacity;
  }
#endif
public:
  ItemType *Array;
  int ItemCount;
  typedef int( __cdecl *ARRAYSORTCALLBACK )( ItemType *a, ItemType *b );
  CphxArray()
  {
    Capacity = 0;
    ItemCount = 0;
    Array = 0;
  }
#ifndef PHX_MINIMAL_BUILD
  CphxArray( int Size )
  {
    Array = new ItemType[ Size ];
    Capacity = Size;
    ItemCount = 0;
  }
#endif
  CphxArray( const CphxArray<ItemType> &original )
  {
    Capacity = original.Capacity;
    ItemCount = original.NumItems();
    Array = new ItemType[ Capacity ];
    for ( int x = 0; x < ItemCount; x++ )
      Array[ x ] = original[ x ];
  }
  ~CphxArray()
  {
    if ( Array ) delete[] Array;
    Capacity = ItemCount = 0;
    Array = 0;
  }
  int NumItems() const
  {
    return ItemCount;
  }
  void Flush()
  {
    if ( Array ) delete[] Array;
    Array = new ItemType[ Capacity ];
    ItemCount = 0;
  }
  void FlushFast()
  {
    ItemCount = 0;
  }
  void Add( const ItemType &Item )
  {
    if ( ItemCount == Capacity || !Array ) Expand( Capacity + 1 );
    Array[ ItemCount ] = Item;
    ItemCount++;
  }
  CphxArray<ItemType> &operator= ( const CphxArray<ItemType> &a )
  {
    if ( &a == this ) return *this;
    Flush();
    for ( int i = 0; i < a.NumItems(); i++ )
      Add( a[ i ] );
    return *this;
  }
  CphxArray<ItemType> &operator+= ( const ItemType &i )
  {
    Add( i );
    return *this;
  }
  CphxArray<ItemType> &operator+= ( const CphxArray<ItemType> &i )
  {
    for ( int x = 0; x < i.NumItems(); x++ )
      Add( i[ x ] );
    return *this;
  }
  CphxArray<ItemType> &operator-= ( const ItemType &i )
  {
    Delete( i );
    return *this;
  }
  void AddUnique( const ItemType &Item )
  {
    if ( Find( Item ) != -1 ) return;
    Add( Item );
  }
  ItemType &operator[]( const int idx )
  {
    return Array[ idx ];
  }
  const ItemType &operator[]( const int idx ) const
  {
    return Array[ idx ];
  }
  ItemType &Last()
  {
    return Array[ ItemCount - 1 ];
  }
  int const Find( const ItemType &i ) const
  {
    for ( int x = 0; x < ItemCount; x++ )
      if ( Array[ x ] == i ) return x;
    return -1;
  }
  void DeleteByIndex( const int idx )
  {
    if ( idx < 0 || idx >= ItemCount ) return;
    ItemCount--;
    for ( int x = idx; x < ItemCount; x++ )
      Array[ x ] = Array[ x + 1 ];
  }
  void Delete( const ItemType &i )
  {
    DeleteByIndex( Find( i ) );
  }
  void FreeByIndex( const int idx )
  {
    if ( idx < 0 || idx >= ItemCount ) return;
    delete Array[ idx ];
    ItemCount--;
    for ( int x = idx; x < ItemCount; x++ )
      Array[ x ] = Array[ x + 1 ];
  }
  void Free( const ItemType &i )
  {
    FreeByIndex( Find( i ) );
  }
  void FreeAByIndex( const int idx )
  {
    if ( idx < 0 || idx >= ItemCount ) return;
    delete[] Array[ idx ];
    ItemCount--;
    for ( int x = idx; x < ItemCount; x++ )
      Array[ x ] = Array[ x + 1 ];
  }
  void FreeA( const ItemType &i )
  {
    FreeAByIndex( Find( i ) );
  }
  void Swap( const int a, const int b )
  {
    ItemType temp = Array[ a ];
    Array[ a ] = Array[ b ];
    Array[ b ] = temp;
  }
  void Sort( ARRAYSORTCALLBACK SortFunct )
  {
    qsort( Array, ItemCount, sizeof( ItemType ), ( int( _cdecl* )( const void*, const void* ) )SortFunct );
  }
  ItemType *GetPointer( const int idx )
  {
    return &Array[ idx ];
  }
  void FreeArray()
  {
    for ( int x = NumItems() - 1; x >= 0; x-- )
      if ( Array[ x ] )
        delete Array[ x ];
    FlushFast();
  }
  void FreeArrayA()
  {
    for ( int x = NumItems() - 1; x >= 0; x-- )
      if ( Array[ x ] )
        delete[] Array[ x ];
    FlushFast();
  }
  void TrimHead( int count )
  {
    if ( count < 0 ) return;
    if ( count >= ItemCount )
    {
      FlushFast();
      return;
    }
    for ( int x = 0; x < ItemCount - count; x++ )
      Array[ x ] = Array[ x + count ];
    ItemCount -= count;
  }
};

// Phoenix/phxSpline.h

#ifdef PHX_MINIMAL_BUILD
#else
#endif
#define SPLINEPOSITIONCALC( t ) ( t ? ( t + 1.0f ) / 256.0f : 0 )
class CphxSplineKey
{
public:
  unsigned char t;
  D3DXFLOAT16 Value[ 4 ];
  D3DXFLOAT16 controlvalues[ 6 ]; 
  unsigned char controlpositions[ 2 ]; 
  float GetTime() { return SPLINEPOSITIONCALC( t ); }
  void GetValue( float v[ 4 ] );
};
enum SPLINEINTERPOLATION
{
  INTERPOLATION_CONSTANT = 0,
  INTERPOLATION_LINEAR = 1,
  INTERPOLATION_CUBIC = 2,
  INTERPOLATION_BEZIER = 3,
};
enum SPLINEWAVEFORM
{
  WAVEFORM_NONE = 0,
  WAVEFORM_SIN = 1,
  WAVEFORM_SQUARE = 2,
  WAVEFORM_TRIANGLE = 3,
  WAVEFORM_SAWTOOTH = 4,
  WAVEFORM_NOISE = 5,
};
enum DEFAULTSPLINETYPE
{
  DEFAULTSPLINE_NOT_DEFAULT = 0,
  DEFAULTSPLINE_ZERO = 1,              
  DEFAULTSPLINE_ONE = 2,              
  DEFAULTSPLINE_CONSTANTVALUE = 3,     
  DEFAULTSPLINE_UNKNOWN,               
};
#define WAVEFORMSPLINENOISEBUFFERSIZE 8192
class CphxSpline
{
public:
  float Value[ 4 ]; 
  SPLINEINTERPOLATION Interpolation;
  bool Loop;
  CphxSplineKey **Keys;
  int KeyCount;
  SPLINEWAVEFORM Waveform;
  D3DXFLOAT16 WaveformAmplitude;
  D3DXFLOAT16 WaveformFrequency;
  bool MultiplicativeWaveform;
  unsigned char RandSeed;
  bool NoiseCalculated;
  float *NoiseMap;
  void CalculateValue( float t );
#if defined SPLINE_WAVEFORM_SIN || defined SPLINE_WAVEFORM_SQUARE || defined SPLINE_WAVEFORM_TRIANGLE || defined SPLINE_WAVEFORM_SAWTOOTH || defined SPLINE_WAVEFORM_NOISE
  virtual void PostProcess( float t ) {};
#endif
#if defined SPLINE_INTERPOLATION_LINEAR && defined SPLINE_INTERPOLATION_SLERP
  virtual void Lerp( CphxSplineKey* a, CphxSplineKey* b, float t ) = 0;
#else
#if defined SPLINE_INTERPOLATION_LINEAR || defined SPLINE_INTERPOLATION_SLERP
  virtual void Lerp( CphxSplineKey* a, CphxSplineKey* b, float t ) {}
#endif
#endif
#if defined SPLINE_INTERPOLATION_CUBIC && defined SPLINE_INTERPOLATION_SQUAD
  virtual void QuadraticInterpolation( CphxSplineKey *a, CphxSplineKey *b, CphxSplineKey *c, CphxSplineKey *d, float t ) = 0;
#else
#if defined SPLINE_INTERPOLATION_CUBIC || defined SPLINE_INTERPOLATION_SQUAD
  virtual void QuadraticInterpolation( CphxSplineKey* a, CphxSplineKey* b, CphxSplineKey* c, CphxSplineKey* d, float t ) {};
#endif
#endif
  D3DXQUATERNION GetQuaternion() { return D3DXQUATERNION( Value ); }
  D3DXVECTOR3 GetVector() { return D3DXVECTOR3( Value ); }
  virtual const int GetKeyFloatCount() { return 1; }
};
class CphxSpline_float16 : public CphxSpline
{
public:
#if defined SPLINE_WAVEFORM_SIN || defined SPLINE_WAVEFORM_SQUARE || defined SPLINE_WAVEFORM_TRIANGLE || defined SPLINE_WAVEFORM_SAWTOOTH || defined SPLINE_WAVEFORM_NOISE
  virtual void PostProcess( float t );
#endif
#ifdef SPLINE_INTERPOLATION_LINEAR
  virtual void Lerp( CphxSplineKey *a, CphxSplineKey *b, float t );
#endif
#ifdef SPLINE_INTERPOLATION_CUBIC
  virtual void QuadraticInterpolation( CphxSplineKey *a, CphxSplineKey *b, CphxSplineKey *c, CphxSplineKey *d, float t );
#endif
#ifdef SPLINE_INTERPOLATION_BEZIER
  virtual void BezierInterpolation( CphxSplineKey *a, CphxSplineKey *b, CphxSplineKey *c, CphxSplineKey *d, float t );
#endif
};
class CphxSpline_Quaternion16 : public CphxSpline
{
public:
#ifdef SPLINE_INTERPOLATION_SLERP
  virtual void Lerp( CphxSplineKey *a, CphxSplineKey *b, float t );
#endif
#ifdef SPLINE_INTERPOLATION_SQUAD
  virtual void QuadraticInterpolation( CphxSplineKey *a, CphxSplineKey *b, CphxSplineKey *c, CphxSplineKey *d, float t );
#endif
  virtual const int GetKeyFloatCount() { return 4; }
};

// Phoenix/Mesh.h
enum PHXMESHPRIMITIVE 
{
#ifdef PHX_MESH_CUBE
  Mesh_Cube = 0,
#endif
#ifdef PHX_MESH_PLANE
  Mesh_Plane = 1,
#endif
#ifdef PHX_MESH_SPHERE
  Mesh_Sphere = 2,
#endif
#ifdef PHX_MESH_CYLINDER
  Mesh_Cylinder = 3,
#endif
#ifdef PHX_MESH_CONE
  Mesh_Cone = 4,
#endif
#ifdef PHX_MESH_ARC
  Mesh_Arc = 5,
#endif
#ifdef PHX_MESH_LINE
  Mesh_Line = 6,
#endif
#ifdef PHX_MESH_SPLINE
  Mesh_Spline = 7,
#endif
#ifdef PHX_MESH_LOFT
  Mesh_Loft = 8,
#endif
  Mesh_Clone = 9,
#ifdef PHX_MESH_COPY
  Mesh_Copy = 10,
#endif
#ifdef PHX_MESH_CREATEGEOSPHERE
  Mesh_GeoSphere = 11,
#endif
#ifdef PHX_MESH_SCATTER
  Mesh_Scatter = 12,
#endif
#ifdef PHX_MESH_LOADSTOREDMESH
  Mesh_Stored = 13,
#endif
#ifdef PHX_MESH_CREATETREE
  Mesh_Tree = 14,
#endif
#ifdef PHX_MESH_CREATETREELEAVES
  Mesh_TreeLeaves = 15,
#endif
#ifdef PHX_MESH_CREATETEXT
  Mesh_Text = 16,
#endif
#ifdef PHX_MESH_CREATEMARCHINGMESH
  Mesh_Marched = 17,
#endif
#ifdef PHX_MESH_LOADSTOREDMINIMESH
  Mesh_StoredMini = 18,
#endif
#ifdef PHX_MESH_MERGE
  Mesh_Merge = 19,
#endif
};
enum PHXMESHFILTER 
{
  ModelFilter_UVMap = 0,
#ifdef PHX_MESH_BEVEL
  ModelFilter_Bevel = 1,
#endif
#ifdef PHX_MESH_MAPXFORM
  ModelFilter_MapXForm = 2,
#endif
#ifdef PHX_MESH_SMOOTH
  ModelFilter_MeshSmooth = 3,
#endif
  ModelFilter_SmoothGroup = 4,
#ifdef PHX_MESH_CALCULATETINT
  ModelFilter_TintMesh = 5,
#endif
#ifdef PHX_MESH_CALCULATETINTSHAPE
  ModelFilter_TintMeshShape = 6,
#endif
#ifdef PHX_MESH_REPLICATE
  ModelFilter_Replicate = 7,
#endif
#ifdef PHX_MESH_NORMALDEFORM
  ModelFilter_NormalDeform = 8,
#endif
#ifdef PHX_MESH_CSG
  ModelFilter_CSG = 9,
#endif
#ifdef PHX_MESH_GREEBLE
  ModelFilter_Greeble = 10,
#endif
#ifdef PHX_MESH_INVERT
  ModelFilter_Invert = 11,
#endif
#ifdef PHX_MESH_SAVEPOS2
  ModelFilter_SavePos2 = 12,
#endif
  ModelFilter_NONE,
};
struct PHXMESHFILTERDATA
{
  PHXMESHFILTER Type;
  unsigned char *FilterParams;
  D3DXFLOAT16 *filtertransform;
};


#undef PHX_MESH_CSG
#undef PHX_MESH_CALCULATETINTSHAPE
#include "mathmesh.hpp"

// Phoenix/Mesh.h
struct PHXVERTEXDATA
{
  D3DXVECTOR3 Position;
  D3DXVECTOR3 Position2;
  D3DXVECTOR3 Normal;
  unsigned int Color;
  D3DXVECTOR4 Texcoord;
  D3DXVECTOR4 Texcoord2;
};
class CphxVertex
{
public:
  D3DXVECTOR3 Position, Position2, StoredPosition;
  D3DXVECTOR3 Normal;
  float Color[ 4 ];
  int ColorCount;
  CphxArray<int> EdgeIDs;
  CphxVertex();
  CphxVertex( const CphxVertex &v );
  CphxVertex operator +( const CphxVertex &e );
  CphxVertex operator /( const float &f );
  void operator =( const CphxVertex &v );
};
struct CphxEdgeSortStruct
{
  int Vx1, Vx2;
  int SourcePoly;
  int SourceVertex;
};
struct CphxEdge
{
  int VertexIDs[ 2 ];
  int PolyIDs[ 2 ];
  int NewVertexIDs[ 2 ][ 2 ];
  __forceinline int GetOtherPoly( int p );
};
class CphxPolygon
{
public:
  int VertexCount;
  int VertexIDs[ 4 ];
  int EdgeIDs[ 4 ];
  D3DXVECTOR3 PolyNormal;
  D3DXVECTOR3 Normals[ 4 ];
  D3DXVECTOR2 Texcoords[ 4 ][ 4 ];
  bool TouchedByNormalCalculator; 
  void AddToVertexNormal( int VertexID, D3DXVECTOR3 &N );
};
enum PHXTEXTUREMAPTYPE
{
  flareTextureMap_Planar = 0,
  flareTextureMap_Spherical,
  flareTextureMap_Cylindrical,
  flareTextureMap_Box,
  flareTextureMap_TransformOriginal,
};
enum PHXSCATTERORIENTATIONTYPE
{
  flareScatterOrientation_Original = 0,
  flareScatterOrientation_Normal,
  flareScatterOrientation_NormalRotate,
  flareScatterOrientation_FullRotate,
};
struct CphxMeshSplineKey
{
  D3DXFLOAT16 vx[ 3 ], Front[ 3 ], Back[ 3 ];
};
class CphxMesh
{
  D3DXVECTOR3 CalculatePolyNormal( int p );
  void CalculatePolyVertexNormal( int CurrentPoly, int VertexID, D3DXVECTOR3 &Vector );
public:
  void AddCapsBuildCylindricalTopologyAndCalculateUV( float Cap1Y, float Cap2Y, int XRes, int YRes, bool TopCap, bool BottomCap, PHXTEXTUREMAPTYPE MapType );
  float SmoothGroupSeparation;
  CphxArray<CphxVertex> Vertices;
  CphxArray<CphxPolygon> Polygons;
  CphxArray<CphxEdge> Edges;
  bool SkipNormalCalculation;
  ID3D11Buffer *dataBuffer;
  ID3D11ShaderResourceView *dataBufferView;
  void AddVertex( const float * );
  void AddVertex( const float x, const float y, const float z );
  void AddPolygon( int a, int b, int c );
  void AddPolygon( int a, int b, int c, int d );
  void AddPolygon( int a, int b, int c, int d, const float *i, const float *j, const float *k, const float *l );
  void RebuildEdgeList( bool BuildVertexEdgeList = false );
  void CalculateNormals();
  void BuildMesh( ID3D11Buffer *&VxBuffer, ID3D11Buffer *&TriIndexBuffer, ID3D11Buffer *&WireIndexBuffer, int &VxCount, int &TriCount, int &EdgeCount );
  void CalculateTextureCoordinates( PHXTEXTUREMAPTYPE Type, int Channel );
  void CalculateTextureCoordinates( PHXTEXTUREMAPTYPE Type, int Channel, bool clipUV, D3DXVECTOR3 Scale, D3DXQUATERNION Rotate, D3DXVECTOR3 Translate );
#ifdef PHX_MESH_CUBE
  void CreateCube();
#endif
#ifdef PHX_MESH_SPHERE
  void CreateSphere( int XRes, int YRes, float TopCut, float BottomCut, bool Caps );
#endif
#ifdef PHX_MESH_PLANE
  void CreatePlane( int XRes, int YRes );
#endif
#ifdef PHX_MESH_CONE
  void CreateCone( int XRes, int YRes, float TopCut, bool Caps );
#endif
#ifdef PHX_MESH_CYLINDER
  void CreateCylinder( int XRes, int YRes, bool Caps );
#endif
#if defined(PHX_MESH_ARC) || defined(PHX_MESH_LINE) || defined(PHX_MESH_SPLINE) || defined(PHX_MESH_LOFT)
  D3DXVECTOR3 ArcStartDir, ArcEndDir;
#endif
#ifdef PHX_MESH_ARC
  void CreateArc( int Res, float Degree, bool HaveLastSegment );
#endif
#ifdef PHX_MESH_LINE
  void CreateLine( int Res );
#endif
#ifdef PHX_MESH_SPLINE
  void Spline( CphxMeshSplineKey *Keys, int KeyCount, int Resolution, bool Loop );
#endif
#ifdef PHX_MESH_LOFT
  void Loft( CphxMesh *Path, D3DXMATRIX *PathPos, CphxMesh *Slice, D3DXMATRIX *SlicePos, bool PathClosed, bool SliceClosed, float Rotation, float StartScale, float EndScale );
#endif
#ifdef PHX_MESH_COPY
  void Copy( CphxMesh *a );
#endif
#ifdef PHX_MESH_MERGE
  void Merge( class CphxModelObject_Mesh** objects, int count );
#endif
#ifdef PHX_MESH_CALCULATETINT
  void CalculateTint( int TextureChannel, ID3D11Texture2D *Texture, int Saturation );
#endif
#ifdef PHX_MESH_CALCULATETINTSHAPE
  void CalculateTintShape( int shape, int op, int power, D3DXVECTOR3 Scale, D3DXQUATERNION Rotate, D3DXVECTOR3 Translate );
#endif
#ifdef PHX_MESH_MAPXFORM
  void MapXForm( D3DXVECTOR3 Scale, D3DXQUATERNION Rotate, D3DXVECTOR3 Translate );
#endif
#ifdef PHX_MESH_BEVEL
  void Bevel( float Percent );
#endif
#ifdef PHX_MESH_CREATEGEOSPHERE
  void CreateGeoSphere( int Iterations );
#endif
#ifdef PHX_MESH_CREATEMARCHINGMESH
  void CreateMarchingMesh( D3DXVECTOR3 dimensions, int objCount, char *objType, D3DXMATRIX *objPositions, float surface, char resolution );
#endif
#ifdef PHX_MESH_SCATTER
  void Scatter( CphxMesh *Object, D3DXMATRIX *ObjPos, CphxMesh *Shape, D3DXMATRIX *ShapePos, unsigned char RandSeed, float VertexProbability, float EdgeProbability, float PolyProbability, unsigned char MaxPerPoly, unsigned char ProbabilityTint, PHXSCATTERORIENTATIONTYPE Orientation, float ScaleThreshold, bool ForceYScale, float OffsetThreshold, unsigned char ScaleOffsetTint );
#endif
#if defined(PHX_MESH_COPY) || defined(PHX_MESH_SCATTER) || defined(PHX_MESH_MERGE)
  void CopyInstance( CphxMesh *a, D3DXMATRIX *Transformation );
#endif
#ifdef PHX_MESH_LOADSTOREDMESH
  void LoadStoredMesh( CphxVertex *vx, int vxc, CphxPolygon *pl, int plc );
#endif
#ifdef PHX_MESH_LOADSTOREDMINIMESH
  void LoadStoredMiniMesh( unsigned char* vertices, int vxc, unsigned char* tris, int tricount );
#endif
#ifdef PHX_MESH_CREATETREE
  void CreateTree( unsigned char Seed, unsigned char* levelDensities, TREESPECIESDESCRIPTOR &Species );
#endif
#ifdef PHX_MESH_CREATETREELEAVES
  void CreateTreeLeaves( unsigned char Seed, unsigned char* levelDensities, TREESPECIESDESCRIPTOR &Species );
#endif
#ifdef PHX_MESH_CREATETEXT
  void BInterp( D3DXVECTOR3 * pPoints, int * nPoints, D3DXVECTOR2 p1, D3DXVECTOR2 p2, D3DXVECTOR2 p3, float fDeviation );
  void CreateText( unsigned char Font, char *Text, unsigned char Deviation );
#endif
#ifdef PHX_MESH_REPLICATE
  void Replicate( unsigned char Count, D3DXFLOAT16 *Srt );
#endif
#ifdef PHX_MESH_SMOOTH
  void CatmullClark( bool Linear, int Iterations );
#endif
#ifdef PHX_MESH_NORMALDEFORM
  void NormalDeform( float factor );
#endif
#ifdef PHX_MESH_CSG
  void CSG( CphxMesh *object, D3DXMATRIX *objPos, int operation );
#endif
#ifdef PHX_MESH_GREEBLE
  void Greeble_SplitPoly( int ply );
  void Greeble( int seed, float extrude, float taper );
#endif
#ifdef PHX_MESH_INVERT
  void Invert();
#endif
#ifdef PHX_MESH_SAVEPOS2
  void SavePos2();
#endif
};

// Phoenix/RenderLayer.h

class CphxRenderDataInstance
{
public:
  int RenderPriority;
  bool Wireframe;
  bool Indexed;
  ID3D11Buffer *VertexBuffer;
  ID3D11Buffer *IndexBuffer;
  ID3D11Buffer *WireBuffer;
  int TriIndexCount;
  int WireIndexCount;
  ID3D11VertexShader *VS;  
  ID3D11PixelShader *PS;
  ID3D11GeometryShader *GS;
  ID3D11HullShader *HS;
  ID3D11DomainShader *DS;
  ID3D11BlendState *BlendState; 
  ID3D11RasterizerState *RasterizerState;
  ID3D11DepthStencilState *DepthStencilState;
  ID3D11ShaderResourceView *Textures[ 8 ];
  D3DXMATRIX Matrices[ 2 ];
  float MaterialData[ MATERIALDATASIZE / 4 ];
  void *ToolData;
  void Render();
};
class CphxRenderLayerDescriptor
{
public:
  bool OmitDepthBuffer;
  bool VoxelizerLayer;
  bool clearRenderTargets;
  int TargetCount;
  CphxRenderTarget **Targets;
#ifndef PHX_MINIMAL_BUILD
  bool IgnoreHelperObjects;
#endif
  void SetEnvironment( bool ClearColor, bool ClearZ, int cubeResolution );
  void GenMipmaps();
};
class CphxRenderLayer
{
public:
  CphxRenderLayerDescriptor *Descriptor;
  CphxArray<CphxRenderDataInstance*> RenderInstances;
};
void __fastcall GetRenderTargetResolution( unsigned char ResData, int &XRes, int &YRes, int DemoResX, int DemoResY );

// Phoenix/Material.h

enum MATERIALPARAMSCOPE
{
  PARAM_CONSTANT = 0,
  PARAM_VARIABLE = 1,
  PARAM_ANIMATED = 2,
};
enum COMPARISONFUNCTION
{
  COMPARE_LESSEQUAL = 0,
  COMPARE_NEVER = 1,
  COMPARE_LESS = 2,
  COMPARE_EQUAL = 3,
  COMPARE_GREATER = 4,
  COMPARE_NOTEQUAL = 5,
  COMPARE_GREATEREQUAL = 6,
  COMPARE_ALWAYS = 7,
};
enum MATERIALPARAMTYPE
{
  PARAM_FLOAT = 0,
  PARAM_COLOR,
  PARAM_ZMODE,
  PARAM_ZFUNCTION,
  PARAM_FILLMODE,
  PARAM_CULLMODE,
  PARAM_RENDERPRIORITY,
  PARAM_TEXTURE0,
  PARAM_TEXTURE1,
  PARAM_TEXTURE2,
  PARAM_TEXTURE3,
  PARAM_TEXTURE4,
  PARAM_TEXTURE5,
  PARAM_TEXTURE6,
  PARAM_TEXTURE7,
  PARAM_BLENDMODE0,
  PARAM_BLENDMODE1,
  PARAM_BLENDMODE2,
  PARAM_BLENDMODE3,
  PARAM_BLENDMODE4,
  PARAM_BLENDMODE5,
  PARAM_BLENDMODE6,
  PARAM_BLENDMODE7,
  PARAM_RENDERTARGET, 
  PARAM_PARTICLELIFEFLOAT,
  PARAM_DEPTHTEXTURE7,
  PARAM_3DTEXTURE6,
  PARAM_MESHDATA0,
  PARAM_MESHDATA1,
  PARAM_MESHDATA2,
  PARAM_MESHDATA3,
  PARAM_MESHDATA4,
  PARAM_MESHDATA5,
  PARAM_MESHDATA6,
  PARAM_MESHDATA7,
  PARAM_PARTICLELIFE,
  PARAM_LTC1,
  PARAM_LTC2,
  PARAM_COUNT, 
};
#define phxSrcBlend_ZERO			0x00
#define phxSrcBlend_ONE				0x01
#define phxSrcBlend_SRCCOLOR		0x02
#define phxSrcBlend_INVSRCCOLOR		0x03
#define phxSrcBlend_SRCALPHA		0x04
#define phxSrcBlend_INVSRCALPHA		0x05
#define phxSrcBlend_DESTALPHA		0x06
#define phxSrcBlend_INVDESTALPHA	0x07
#define phxSrcBlend_DESTCOLOR		0x08
#define phxSrcBlend_INVDESTCOLOR	0x09
#define phxSrcBlend_SRCALPHASAT		0x0a
#define phxSrcBlend_BOTHSRCALPHA	0x0b
#define phxSrcBlend_BOTHINVSRCALPHA	0x0c
#define phxSrcBlend_BLENDFACTOR		0x0d
#define phxSrcBlend_INVBLENDFACTOR	0x0e
#define phxDstBlend_ZERO			0x00
#define phxDstBlend_ONE				0x10
#define phxDstBlend_SRCCOLOR		0x20
#define phxDstBlend_INVSRCCOLOR		0x30
#define phxDstBlend_SRCALPHA		0x40
#define phxDstBlend_INVSRCALPHA		0x50
#define phxDstBlend_DESTALPHA		0x60
#define phxDstBlend_INVDESTALPHA	0x70
#define phxDstBlend_DESTCOLOR		0x80
#define phxDstBlend_INVDESTCOLOR	0x90
#define phxDstBlend_SRCALPHASAT		0xa0
#define phxDstBlend_BOTHSRCALPHA	0xb0
#define phxDstBlend_BOTHINVSRCALPHA	0xc0
#define phxDstBlend_BLENDFACTOR		0xd0
#define phxDstBlend_INVBLENDFACTOR	0xe0
union MATERIALVALUE
{
  float Float;
  float Color[ 4 ];
  unsigned char ZMode;
  unsigned char BlendMode;
  D3D11_COMPARISON_FUNC ZFunction;
  bool Wireframe;
  D3D11_CULL_MODE CullMode;
  int RenderPriority;
  ID3D11ShaderResourceView *TextureView;
  CphxRenderTarget *RenderTarget;
};
struct CphxMaterialParameter
{
  MATERIALPARAMTYPE Type;
  MATERIALPARAMSCOPE Scope;
  MATERIALVALUE Value;
};
struct CphxMaterialParameterBatch 
{
  int ParamCount;
  CphxMaterialParameter **Parameters;
  float CollectedData[ MATERIALDATASIZE / 4 ];
  int CollectAnimatedData();
};
struct CphxMaterialSpline
{
  CphxMaterialParameter *Target;
  void *GroupingData;
  class CphxSpline_float16 *Splines[ 4 ];
  MATERIALVALUE GetValue();
  void CalculateValue( float t );
};
struct CphxMaterialSplineBatch 
{
  int SplineCount;
  CphxMaterialSpline **Splines;
  void CalculateValues( float t );
  void ApplyToParameters( void *GroupingData );
};
enum SHADERTYPE
{
  SHADER_VERTEX = 0,
  SHADER_PIXEL = 1,
  SHADER_GEOMETRY = 2,
  SHADER_HULL = 3,
  SHADER_DOMAIN = 4,
  SHADER_TYPE_COUNT,
};
struct CphxMaterialRenderPass
{
  CphxMaterialParameterBatch Parameters;
  ID3D11VertexShader *VS; 
  ID3D11PixelShader *PS;
  ID3D11GeometryShader *GS;
  ID3D11HullShader *HS;
  ID3D11DomainShader *DS;
#ifdef _DEBUG
  char* shaderText;
#endif
};
struct CphxTechRenderStateBatch
{
  ID3D11Buffer *TechLevelParams;
  ID3D11Buffer **PassParams;
};
enum TECHNIQUETYPE
{
  TECH_MATERIAL = 0,
  TECH_POSTPROCESS = 1,
  TECH_SHADERTOY = 2,
  TECH_PARTICLE = 3,
};
class CphxModelObject_Mesh;
class CphxScene;
class CphxMaterialPassConstantState;
struct CphxMaterialTechnique
{
  CphxMaterialParameterBatch Parameters;
  TECHNIQUETYPE Type;
  CphxRenderLayerDescriptor *TargetLayer;
  int PassCount;
  CphxMaterialRenderPass **RenderPasses;
  void CreateRenderDataInstances( CphxMaterialPassConstantState **MaterialState, int &passid, CphxScene *RootScene, ID3D11Buffer *VertexBuffer, ID3D11Buffer *IndexBuffer, ID3D11Buffer *WireBuffer, int VertexCount, int IndexCount, void *ToolData, bool Indexed );
  void CollectAnimatedData( CphxMaterialPassConstantState *State, int Pass );
};
struct CphxMaterial
{
  int TechCount;
  CphxMaterialTechnique **Techniques;
  int PassCount; 
  void CreateRenderDataInstances( CphxModelObject_Mesh *Model, CphxScene *RootScene, void *ToolData );
  void CreateRenderDataInstances( CphxMaterialPassConstantState **State, CphxScene *RootScene, ID3D11Buffer *VertexBuffer, int VertexCount );
};

// Phoenix/Model.h

class CphxScene;
struct CphxObjectClip;
class CphxModelObject
{
public:
  unsigned char parentobjcount;
  unsigned char *parentobjects;
  void *ToolObject;
  virtual void CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *CloneData ) = 0;
  D3DXFLOAT16 TransformationF16[ 12 ];
  D3DXMATRIX GetMatrix();
  PHXMESHPRIMITIVE Primitive;
  bool minimalGenerated;
  CphxArray<CphxModelObject*> ClonedObjects;
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxModelObject() {};
#endif
};
class CphxMaterialPassConstantState
{
public:
  ID3D11BlendState *BlendState; 
  ID3D11RasterizerState *RasterizerState;
  ID3D11DepthStencilState *DepthStencilState;
  ID3D11ShaderResourceView *Textures[ 8 ];
  bool Wireframe;
  unsigned char RenderPriority, blendCode;
  CphxRenderTarget *RenderTarget;
  float ConstantData[ MATERIALDATASIZE / 4 ];
  float AnimatedData[ MATERIALDATASIZE / 4 ];
  int ConstantDataSize;
  int AnimatedDataSize;
  ID3D11ShaderResourceView *TextureBackup[ 8 ]; 
};
class CphxModelObject_Mesh : public CphxModelObject
{
public:
  unsigned char MeshParameters[ 14 ];
  char *Text; 
  CphxVertex *StoredVertices;
  int StoredVertexCount;
  CphxPolygon *StoredPolygons;
  int StoredPolyCount;
  ID3D11Buffer *VxBuffer;
  ID3D11Buffer *IndexBuffer;
  ID3D11Buffer *WireBuffer;
  int VxCount, TriCount, EdgeCount;
  CphxMesh Mesh;
  ID3D11Buffer *dataBuffer;
  ID3D11ShaderResourceView *dataBufferView;
  CphxMaterialPassConstantState **MaterialState; 
  CphxMaterial *Material;
  
  int FilterCount;
  PHXMESHFILTERDATA *FilterData;
  void CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *CloneData );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxModelObject_Mesh() {};
#endif
};
class CphxModelObject_Clone : public CphxModelObject
{
public:
  void CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *CloneData );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxModelObject_Clone() {};
#endif
};
class CphxModel
{
public:
  CphxArray<CphxModelObject*> Objects;
  void CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *ToolData );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxModel() {};
#endif
};

// Phoenix/Scene.h

class CphxScene;
class CphxModel;
#define PARTICLEENGINE_FRAMERATE 25.0f
enum PHXSPLINETYPE 
{
  Spline_MaterialParam = 0,
  Spline_Scale_x = 1,
  Spline_Scale_y = 2,
  Spline_Scale_z = 3,
  Spline_Rotation = 4,
  Spline_SubScene_Clip = 5,
  Spline_SubScene_Time = 6,
  Padding0 = 7,
  Spline_Position_x = 8,
  Spline_Position_y = 9,
  Spline_Position_z = 10,
  Spline_Position_w = 11,
  Spline_Light_AmbientR = 12,
  Spline_Light_AmbientG = 13,
  Spline_Light_AmbientB = 14,
  Padding1 = 15,
  Spline_Light_DiffuseR = 16,
  Spline_Light_DiffuseG = 17,
  Spline_Light_DiffuseB = 18,
  Padding2 = 19,
  Spline_Light_SpecularR = 20,
  Spline_Light_SpecularG = 21,
  Spline_Light_SpecularB = 22,
  Padding3 = 23,
  Spot_Direction_X = 24,
  Spot_Direction_Y = 25,
  Spot_Direction_Z = 26,
  Padding4 = 27,
  Spline_Light_Exponent = 28,
  Spline_Light_Cutoff = 29,
  Spline_Light_Attenuation_Linear = 30,
  Spline_Light_Attenuation_Quadratic = 31,
  Padding7 = 32,
  Spline_Camera_FOV = 33,
  Spline_Camera_Roll = 34,
  Padding8 = 35,
  Padding9 = 36,
  Spline_Particle_Offset_x = 37,
  Spline_Particle_Offset_y = 38,
  Spline_Particle_Offset_z = 39,
  Spline_Particle_EmissionPerSecond = 40,
  Spline_Particle_EmissionTrigger = 41,
  Spline_Particle_EmissionVelocity = 42,
  Spline_Particle_Life = 43,
  Spline_Particle_EmissionRotation = 44,
  Spline_Particle_EmissionVelocityChaos = 45,
  Spline_Particle_EmissionRotationChaos = 46,
  Spline_Particle_LifeChaos = 47,
  Spline_Light_OrthoX = 48,
  Spline_Light_OrthoY = 49,
  Spline_AffectorPower = 50,
  Spline_Particle_Scale = 51,
  Spline_Particle_ScaleChaos = 52,
  Spline_Particle_Stretch_X = 53,
  Spline_Particle_Stretch_Y = 54,
  Spline_SubScene_RepeatCount = 55,
  Spline_SubScene_RepeatTimeOffset = 56,
  Spline_Count, 
};
enum PHXOBJECT
{
  Object_Model = 0,
  Object_Light,
  Object_CamEye,
  Object_Dummy,
  Object_SubScene,
  Object_ParticleEmitter,
  Object_ParticleEmitterCPU,
  Object_ParticleDrag,
  Object_ParticleGravity,
  Object_ParticleTurbulence,
  Object_ParticleVortex,
  Object_LogicObject,
  Object_Count,
};
struct CphxClipSpline
{
  PHXSPLINETYPE Type;
  CphxSpline *Spline;
  CphxMaterialParameter *MaterialParam;
  void *GroupingData;
};
struct CphxObjectClip
{
  class CphxScene *SubSceneTarget;
  unsigned char RandSeed;
  unsigned char TurbulenceFrequency;
  int SplineCount;
  CphxClipSpline **Splines;
  CphxMaterialSplineBatch *MaterialSplines;
};
struct LIGHTDATA
{
  D3DXVECTOR4 Position;
  D3DXVECTOR4 Ambient, Diffuse, Specular;
  D3DXVECTOR4 SpotDirection;
  D3DXVECTOR4 SpotData; 
};
class CphxObject
{
public:
  class CphxScene *Scene;
  class CphxScene *SubSceneTarget;
  CphxObject *Parent;
  int ChildCount;
  CphxObject **Children;
  float SplineResults[ Spline_Count ];
  D3DXQUATERNION RotationResult;
  D3DXVECTOR3 TargetDirection; 
  PHXOBJECT ObjectType;
  CphxObjectClip **Clips;
  D3DXVECTOR3 WorldPosition;
  char camCenterX; 
  char camCenterY; 
  CphxRenderTarget* cameraCubeMapTarget;
  CphxObject *Target;
  int TargetID; 
  int minimportParentID;
  D3DXMATRIX currMatrix;
  D3DXMATRIX prevMatrix;
  D3DXMATRIX inverse; 
  virtual void CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData ) {};
  void TraverseSceneGraph( int Clip, float t, D3DXMATRIX CurrentMatrix, CphxScene *RootScene, void *SubSceneData );
  void CalculateAnimation( int Clip, float t );
  unsigned char RandSeed;
  unsigned char TurbulenceFrequency;
  void *ToolData;
  D3DXMATRIX GetWorldMatrix();
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject() {};
#endif
};
#ifdef PHX_OBJ_MODEL
class CphxObject_Model : public CphxObject
{
public:
  CphxModel *Model;
  virtual void CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_Model() {};
#endif
};
#endif
#ifdef PHX_OBJ_SUBSCENE
class CphxObject_SubScene : public CphxObject
{
public:
  virtual void CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_SubScene() {};
#endif
};
#endif
#define PARTICLESIZE (4*(4+4))
struct PHXPARTICLE
{
  D3DXVECTOR3 Position;
  D3DXVECTOR3 Velocity;
  float Rotation, RotationSpeed, Chaos, Scale, ScaleChaos, StretchX, StretchY;
  int MaxLife, LifeLeft; 
  float RandSeed;
  D3DXVECTOR3 RotationAxis;
};
struct PHXPARTICLEDISTANCE
{
  int Idx;
  float Dist;
};
#ifdef PHX_OBJ_EMITTERCPU
class CphxObject_ParticleEmitter_CPU : public CphxObject
{
public:
  int objIdxMod;
  int LiveCount;
  PHXPARTICLE *Particles; 
  PHXPARTICLEDISTANCE *DistanceBuffer;
  float EmissionFraction;
  float Ticks;
  bool Aging;
  bool RandRotate;
  bool TwoDirRotate;
#ifdef PHX_HAS_PARTICLE_SORTING
  bool Sort;
#endif
  bool RotateToDirection;
  unsigned char BufferSize; 
  unsigned char EmitterType; 
  unsigned char InnerRadius;
  unsigned char StartCount, RandSeed;
#ifdef PHX_HAS_STANDARD_PARTICLES
  ID3D11Texture2D *SplineTexture;
  ID3D11ShaderResourceView *SplineTextureView;
  ID3D11Buffer* VertexBuffer;
  CphxMaterialPassConstantState **MaterialState; 
  CphxMaterial *Material;
#endif
#ifdef PHX_HAS_MESH_PARTICLES
  CphxModel *ObjectToEmit;
#endif
#ifdef PHX_HAS_SUBSCENE_PARTICLES
  CphxScene *SceneToEmit;
#endif
  virtual void CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData );
  virtual void UpdateParticles( float elapsedtime, bool updatebuffer = true );
  void SpawnParticle( float t, D3DXMATRIX &mat, D3DXMATRIX &o, float mt );
#ifdef PHX_HAS_STANDARD_PARTICLES
  void UpdateSplineTexture();
#endif
  void ResetParticles();
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_ParticleEmitter_CPU() {};
#endif
};
#endif
#if defined PHX_OBJ_PARTICLEDRAG || defined PHX_OBJ_PARTICLEGRAVITY || defined PHX_OBJ_PARTICLETURBULENCE || defined PHX_OBJ_PARTICLEVORTEX  || defined PHX_OBJ_EMITTERCPU
class CphxObject_ParticleAffector : public CphxObject
{
public:
  unsigned char AreaType;
  bool ParticleInside( D3DXVECTOR3 v );
  virtual D3DXVECTOR3 GetForce( PHXPARTICLE *p ) = 0;
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_ParticleAffector() {};
#endif
};
#endif
#ifdef PHX_OBJ_PARTICLEDRAG
class CphxObject_ParticleDrag : public CphxObject_ParticleAffector
{
public:
  D3DXVECTOR3 GetForce( PHXPARTICLE *p );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_ParticleDrag() {};
#endif
};
#endif
#ifdef PHX_OBJ_PARTICLEGRAVITY
class CphxObject_ParticleGravity : public CphxObject_ParticleAffector
{
public:
  bool Directional;
  D3DXVECTOR3 GetForce( PHXPARTICLE *p );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_ParticleGravity() {};
#endif
};
#endif
#ifdef PHX_OBJ_PARTICLETURBULENCE
class CphxObject_ParticleTurbulence : public CphxObject_ParticleAffector
{
  D3DXVECTOR3 SampleKernel( const D3DXVECTOR4& Pos );
public:
  D3DXVECTOR3 Kernel[ 32 ][ 32 ][ 32 ];
  unsigned char calculatedKernelSeed;
  void InitKernel();
  D3DXVECTOR3 GetForce( PHXPARTICLE *p );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_ParticleTurbulence() {};
#endif
};
#endif
#ifdef PHX_OBJ_PARTICLEVORTEX
class CphxObject_ParticleVortex : public CphxObject_ParticleAffector
{
public:
  D3DXVECTOR3 GetForce( PHXPARTICLE* p );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxObject_ParticleVortex() {};
#endif
};
#endif
class CphxScene
{
public:
  int LightCount;
  LIGHTDATA Lights[ MAX_LIGHT_COUNT ];
  int ObjectCount;
  CphxObject **Objects;
  int LayerCount;
  CphxRenderLayer **RenderLayers;
  CphxObject Root;
#ifndef PHX_MINIMAL_BUILD
  int ClipCount;
#endif
  void CollectLights( CphxScene* sceneToCollectFrom );
  void UpdateSceneGraph( int Clip, float t );
  void UpdateSceneGraph( int Clip, float t, D3DXMATRIX Root, CphxScene *RootScene, void *SubSceneData );
  void Render( bool ClearColor, bool ClearZ, int cubeResolution );
  void AddRenderDataInstance( CphxRenderLayerDescriptor *Layer, CphxRenderDataInstance *RDI );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxScene() {};
#endif
};
extern D3DXMATRIX phxViewMatrix;
extern D3DXMATRIX phxIViewMatrix;
extern D3DXMATRIX phxProjectionMatrix;
extern D3DXMATRIX phxIProjectionMatrix;
extern D3DXMATRIX phxWorldMatrix;
extern D3DXMATRIX phxITWorldMatrix;
extern D3DXVECTOR4 phxCameraPos;
extern D3DXVECTOR4 phxCameraDir; 
extern D3DXMATRIX phxPrevFrameViewMatrix;
extern D3DXMATRIX phxPrevFrameProjectionMatrix;

// Phoenix/Timeline.h

#ifdef PHX_MINIMAL_BUILD
#else
#endif
enum PHXEVENTTYPE
{
  EVENT_ENDDEMO = 0,
  EVENT_RENDERDEMO = 1,
  EVENT_SHADERTOY = 2,
  EVENT_RENDERSCENE = 3,
  EVENT_PARTICLECALC = 4,
  EVENT_CAMERASHAKE = 5,
  EVENT_CAMERAOVERRIDE = 6,
  Event_Count
};
class CphxEvent
{
public:
  bool OnScreenLastFrame;
  CphxRenderTarget *Target;
  unsigned short StartFrame, EndFrame;
  CphxSpline_float16 *Time;
  virtual void Render( float t, float prevt, float aspect, bool subroutine ) = 0;
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent() {};
#endif
};
#ifdef PHX_EVENT_ENDDEMO
class CphxEvent_EndDemo : public CphxEvent
{
public:
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_EndDemo() {};
#endif
};
#endif
#ifdef PHX_EVENT_RENDERDEMO
class CphxEvent_RenderDemo : public CphxEvent
{
public:
  class CphxTimeline *Timeline;
  unsigned short _start, _end;
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_RenderDemo() {};
#endif
};
#endif
#ifdef PHX_EVENT_SHADERTOY
class CphxEvent_Shadertoy : public CphxEvent
{
public:
  CphxMaterialSplineBatch *MaterialSplines;
  CphxMaterialPassConstantState **MaterialState; 
  CphxMaterialTechnique *Tech;
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_Shadertoy() {};
#endif
};
#endif
#ifdef PHX_EVENT_RENDERSCENE
class CphxEvent_RenderScene : public CphxEvent
{
public:
  CphxScene *Scene;
  CphxObject *Camera;
  int Clip;
  bool ClearColor, ClearZ;
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_RenderScene() {};
#endif
};
#endif
#ifdef PHX_EVENT_PARTICLECALC
class CphxEvent_ParticleCalc : public CphxEvent
{
public:
  CphxScene *Scene;
  int Clip;
  int lasttime;
  float lastt;
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_ParticleCalc() {};
#endif
};
#endif
#ifdef PHX_EVENT_CAMSHAKE
class CphxEvent_CameraShake : public CphxEvent
{
public:
  unsigned char ShakesPerSec;
  CphxSpline_float16 *EyeIntensity;
  CphxSpline_float16 *TargetIntensity;
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_CameraShake() {};
#endif
};
#endif
#ifdef PHX_EVENT_CAMOVERRIDE
class CphxEvent_CameraOverride : public CphxEvent
{
public:
  CphxScene* Scene;
  CphxObject* Camera;
  int Clip;
  virtual void Render( float t, float prevt, float aspect, bool subroutine );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxEvent_CameraOverride() {};
#endif
};
#endif
class CphxTimeline
{
public:
  unsigned char AspectX;
  unsigned char AspectY;
  unsigned char FrameRate;
  unsigned char RenderTargetCount;
  CphxRenderTarget **RenderTargets;
  CphxRenderTarget *Target;
  int ScreenX, ScreenY;
  unsigned short EventCount;
  CphxEvent **Events;
  void Render( float Frame, bool tool, bool subroutine = false );
#ifndef PHX_MINIMAL_BUILD
  virtual ~CphxTimeline() {};
#endif
};

// Phoenix/Project.h
enum PHXDATASTREAMS
{
  Stream_Main = 0,
  Stream_ASCIIZ,						
  Stream_Shaders,						
  Stream_SplineDescriptors,			
  Stream_SplineKeyCounts,				
  Stream_SplineKeyTimes,				
  Stream_SplineKeyValues,				
  Stream_TextureOperatorReference,	
  Stream_MaterialParam,				
  Stream_ModelPrimitives,				
  Stream_ModelTransformation,			
  Stream_ModelParameters,				
  Stream_ModelReferences,				
  Stream_MaterialID,					
  Stream_ModelFilterCount,			
  Stream_ModelFilterType,				
  Stream_ModelFilterData,				
  Stream_EventType,					
  Stream_EventPosition,				
  StreamCount	
};

class CphxProject {
public:
 CphxTimeline Timeline;
 CphxModel *Models;
 CphxMaterialTechnique *Techniques;
 CphxMaterial *Materials;
 CphxScene *Scenes;
 int RenderLayerCount=8;
 CphxRenderLayerDescriptor RenderLayers[8];
 void LoadProject();
};
CphxProject demo;
static unsigned char *datastreams[StreamCount];
#include "project.inc"
static const int offsets[3][StreamCount]={
{3862,10288,19712,35332,39997,40780,43506,56920,59780,61885,62174,72558,73327,73465,73682,73971,74363,74955,75168},
{4403,10288,35216,35332,39997,40780,43506,56986,59801,61885,62174,72559,73327,73465,73682,73971,74363,74955,75168},
{4502,10379,35216,35332,39997,40780,43506,58520,61688,62174,72558,73327,73465,73682,73971,74363,74955,74955,75168}
};
static void section(int i){for(int j=0;j<StreamCount;j++)datastreams[j]=visual+offsets[i][j];}

// Phoenix/Project.cpp
void ImportSpline( CphxSpline *Spline );
void ImportClipSpline( CphxClipSpline *Spline );
void BuildPassState( CphxMaterialTechnique *tech, CphxMaterialRenderPass *Pass, CphxMaterialPassConstantState* State );
void ImportMaterialSplineBatch( CphxModel *m, CphxObjectClip *clip, int ClipID );
void ImportTechSplineBatch( CphxMaterialTechnique *m, void *group, CphxMaterialSplineBatch *clip, int ClipID );
void ImportMaterialParamSplineBatch( CphxMaterialParameterBatch *m, void *group, CphxMaterialSplineBatch *clip, int ClipID );
void ImportTechniqueData( CphxProject* proj, CphxMaterialTechnique* t, int& passid, CphxMaterialPassConstantState** state );
void ImportMaterialParams( CphxProject *proj, CphxMaterialParameterBatch &Params );
void ImportMaterialParamValue( CphxProject *proj, CphxMaterialParameter *Param );
void ImportVariableMaterialData( CphxProject *proj, CphxMaterial *&mat, CphxMaterialPassConstantState **&state );
static unsigned char MeshPrimitiveParameterCounts[] = 
{
  0,
  2,
  5,
  3,
  4,
  3,
  1,
  2,
  7,
  0,
  0,
  2,
  14,
  0,
  6,
  7,
  2,
  0,
  0,
  0,
};
static unsigned char MeshFilterParameterCounts[] = 
{
  2,
  1,
  0,
  2,
  1,
  2,
  3,
  1,
  2,
  2,
  3,
};
static unsigned char MeshFilterExtraDataSize[] =
{
  20,
  0,
  20,
  0,
  0,
  2,
  20,
  24,
  0,
  0,
  0,
};
static const unsigned char readbyte( const PHXDATASTREAMS Stream ) { return datastreams[ Stream ]++[ 0 ]; }
static const unsigned int readdword( const PHXDATASTREAMS Stream ) { unsigned int s = ( (unsigned int*)datastreams[ Stream ] )[ 0 ]; datastreams[ Stream ] += 4; return s; }
#ifdef PHX_MESH_LOADSTOREDMESH
static const float readfloat32( const PHXDATASTREAMS Stream ) { float s = ( (float*)datastreams[ Stream ] )[ 0 ]; datastreams[ Stream ] += 4; return s; }
#endif
static const unsigned short readshort( const PHXDATASTREAMS Stream ) { unsigned short s = ( (unsigned short*)datastreams[ Stream ] )[ 0 ]; datastreams[ Stream ] += 2; return s; }
static unsigned char *skiptext( const PHXDATASTREAMS Stream ) { unsigned char *c = datastreams[ Stream ]; while ( *( datastreams[ Stream ]++ ) ); return c; }
static D3DXFLOAT16 readfloat( PHXDATASTREAMS Stream )
{
  unsigned short s = readshort( Stream );
  return *( (D3DXFLOAT16*)&s );
}

// Phoenix/phxMath.cpp
static const float pi = 3.14159265f;
float lerp( float a, float b, float t )
{
  return ( b - a )*t + a;
}
#ifdef SPLINE_INTERPOLATION_CUBIC
float catmullrom( float a, float b, float c, float d, float t )
{
  float P = ( d - c ) - ( a - b );
  float Q = ( a - b ) - P;
  float R = c - a;
  return ( P*t*t*t ) + ( Q*t*t ) + ( R*t ) + b;
}
#endif
#ifdef SPLINE_INTERPOLATION_BEZIER
float getbeziert( float p0, float p1, float p2, float p3, float w )
{
  if ( p0 == p1 && w == 0 ) return 0; 
  if ( p2 == p3 && w == 1 ) return 1;
  float xv = w*( p3 - p0 ); 
  float c = 3 * ( p1 - p0 );
  float b = 3 * ( p2 - p1 ) - c;
  float a = p3 - p0 - c - b;
  float t = w;
  float bnd1 = 0;
  float bnd2 = 1;
  for ( int z = 0; z < 4; z++ )
  {
    t = ( bnd2 + bnd1 ) / 2;
    if ( a*t*t*t + b*t*t + c*t - xv < 0 ) bnd1 = t;
    else bnd2 = t;
  }
  for ( int i = 0; i < 10; i++ )
    t = t - ( ( a*t*t + b*t + c )*t - xv ) / ( ( 3 * a*t + 2 * b )*t + c );
  if ( t >= 0 && t <= 1 ) return t;
  return 0;
}
float bezier( float p0, float p1, float p2, float p3, float t )
{
  float ti = 1 - t;
  float a = ti*ti*ti;
  float b = 3 * ti*ti*t;
  float c = 3 * ti*t*t;
  float d = t*t*t;
  return a*p0 + b*p1 + c*p2 + d*p3;
}
D3DXVECTOR3 bezier( D3DXVECTOR3 p0, D3DXVECTOR3 p1, D3DXVECTOR3 p2, D3DXVECTOR3 p3, float t )
{
  return D3DXVECTOR3( bezier( p0.x, p1.x, p2.x, p3.x, t ),
                      bezier( p0.y, p1.y, p2.y, p3.y, t ),
                      bezier( p0.z, p1.z, p2.z, p3.z, t ) );
}
#endif
#ifdef PHX_SCATTER_HAS_ORIENTATION_FULLROTATE
D3DXVECTOR3 GetRandomVertexOnSphere()
{
  D3DXVECTOR3 v;
  do
  {
    v.x = ( ( rand() / (float)RAND_MAX ) - 0.5f )*2.0f;
    v.y = ( ( rand() / (float)RAND_MAX ) - 0.5f )*2.0f;
    v.z = ( ( rand() / (float)RAND_MAX ) - 0.5f )*2.0f;
  } while ( D3DXVec3Length( &v ) > 1 );
  D3DXVec3Normalize( &v, &v );
  return v;
}
#endif

// Phoenix/phxSpline.cpp

#ifdef PHX_MINIMAL_BUILD
#else
#endif
void CphxSplineKey::GetValue( float v[ 4 ] )
{
  for ( int x = 0; x < 4; x++ )
    v[ x ] = Value[ x ];
}
#define POSTPROCESS goto postproc
void CphxSpline::CalculateValue( float t )
{
  if ( !KeyCount )
    return;
  if ( KeyCount == 1 || ( !Loop && t <= Keys[ 0 ]->GetTime() ) )
  {
    Keys[ 0 ]->GetValue( Value );
    POSTPROCESS;
    return;
  }
  if ( !Loop && t >= Keys[ KeyCount - 1 ]->GetTime() )
  {
    Keys[ KeyCount - 1 ]->GetValue( Value );
    POSTPROCESS;
    return;
  }
  { int pos = -1;
  while ( pos < KeyCount - 1 && Keys[ ( pos + 1 ) % KeyCount ]->GetTime() <= t ) pos++;
  pos += KeyCount - 1;
  CphxSplineKey *NeededKeys[ 4 ];
  for ( int x = 0; x < 4; x++ )	NeededKeys[ x ] = Keys[ ( pos + x ) % KeyCount ];
  float distkeys;
  distkeys = NeededKeys[ 2 ]->GetTime() - NeededKeys[ 1 ]->GetTime();
  if ( Loop ) distkeys = 1 + distkeys - (int)( 1 + distkeys );
  float partialt = t - NeededKeys[ 1 ]->GetTime() + 1; 
  partialt = ( partialt - (int)( partialt ) ) / distkeys;
  switch ( Interpolation )
  {
#ifdef SPLINE_INTERPOLATION_CONSTANT
  case INTERPOLATION_CONSTANT:
    NeededKeys[ 1 ]->GetValue( Value );
    break;
#endif
#if defined SPLINE_INTERPOLATION_LINEAR || defined SPLINE_INTERPOLATION_SLERP
  case INTERPOLATION_LINEAR:
    Lerp( NeededKeys[ 1 ], NeededKeys[ 2 ], partialt );
    break;
#endif
#if defined SPLINE_INTERPOLATION_CUBIC || defined SPLINE_INTERPOLATION_SQUAD
  case INTERPOLATION_CUBIC:
    QuadraticInterpolation( NeededKeys[ 0 ], NeededKeys[ 1 ], NeededKeys[ 2 ], NeededKeys[ 3 ], partialt );
    break;
#endif
#ifdef SPLINE_INTERPOLATION_BEZIER
  case INTERPOLATION_BEZIER:
    ( ( CphxSpline_float16* )this )->BezierInterpolation( NeededKeys[ 0 ], NeededKeys[ 1 ], NeededKeys[ 2 ], NeededKeys[ 3 ], partialt );
    break;
#endif
  }
} postproc:; 
#if defined SPLINE_WAVEFORM_SIN || defined SPLINE_WAVEFORM_SQUARE || defined SPLINE_WAVEFORM_TRIANGLE || defined SPLINE_WAVEFORM_SAWTOOTH || defined SPLINE_WAVEFORM_NOISE
  PostProcess( t );
#endif
}
#ifdef SPLINE_INTERPOLATION_LINEAR
void CphxSpline_float16::Lerp( CphxSplineKey *a, CphxSplineKey *b, float t )
{
  Value[ 0 ] = lerp( a->Value[ 0 ], b->Value[ 0 ], t );
}
#endif
#ifdef SPLINE_INTERPOLATION_CUBIC
void CphxSpline_float16::QuadraticInterpolation( CphxSplineKey *a, CphxSplineKey *b, CphxSplineKey *c, CphxSplineKey *d, float t )
{
  Value[ 0 ] = catmullrom( a->Value[ 0 ], b->Value[ 0 ], c->Value[ 0 ], d->Value[ 0 ], t );
}
#endif
#ifdef SPLINE_INTERPOLATION_BEZIER
void CphxSpline_float16::BezierInterpolation( CphxSplineKey *k0, CphxSplineKey *k1, CphxSplineKey *k2, CphxSplineKey *k3, float t )
{
  float t1 = k1->GetTime();
  float t2 = k2->GetTime();
  if ( t1 > t2 ) t2 += 1;
  t = getbeziert( t1,
                  t1 + k1->controlpositions[ 1 ] / 255.0f,
                  t2 - k2->controlpositions[ 0 ] / 255.0f,
                  t2,
                  t );
  Value[ 0 ] = bezier( k1->Value[ 0 ],
                       k1->Value[ 0 ] + k1->controlvalues[ 1 ],
                       k2->Value[ 0 ] - k2->controlvalues[ 0 ],
                       k2->Value[ 0 ],
                       t );
}
#endif
#if defined SPLINE_WAVEFORM_SIN || defined SPLINE_WAVEFORM_SQUARE || defined SPLINE_WAVEFORM_TRIANGLE || defined SPLINE_WAVEFORM_SAWTOOTH || defined SPLINE_WAVEFORM_NOISE
static float map[ WAVEFORMSPLINENOISEBUFFERSIZE ];
void CphxSpline_float16::PostProcess( float t )
{
  if ( Waveform == WAVEFORM_NONE )
    return;
  float wf = 0;
  float ph = t*WaveformFrequency;
#if defined SPLINE_WAVEFORM_SIN || defined SPLINE_WAVEFORM_SQUARE
  float s = sin( ph*pi*2.0f );
#endif
  switch ( Waveform )
  {
#ifdef SPLINE_WAVEFORM_SIN
  case WAVEFORM_SIN:
    wf = s;
    break;
#endif
#ifdef SPLINE_WAVEFORM_SQUARE
  case WAVEFORM_SQUARE:
    if ( s == 0 )
      wf = 1.0;
    else
      wf = s / fabs( s );
    break;
#endif
#ifdef SPLINE_WAVEFORM_SAWTOOTH
  case WAVEFORM_SAWTOOTH:
  {
    float f = fmodf( ph, 2.0f );
    f = ( f > 1.0f ) ? 2 - f : f;
    wf = ( f - 0.5f ) * 2;
    break;
  }
#endif
#ifdef SPLINE_WAVEFORM_TRIANGLE
  case WAVEFORM_TRIANGLE:
    wf = ( fmodf( ph, 1 ) - 0.5f ) * 2;
    break;
#endif
#ifdef SPLINE_WAVEFORM_NOISE
  case WAVEFORM_NOISE:
  {
    if ( !NoiseCalculated )
    {
      NoiseMap=new float[ WAVEFORMSPLINENOISEBUFFERSIZE ]; srand( RandSeed );
      for ( int x = 0; x < WAVEFORMSPLINENOISEBUFFERSIZE; x++ )
        map[ x ] = rand() / (float)RAND_MAX;
      int sampleWidth = WAVEFORMSPLINENOISEBUFFERSIZE / max( 1, WaveformFrequency );
      for ( int z = 0; z < 3; z++ )
      {
        for ( int x = 0; x < WAVEFORMSPLINENOISEBUFFERSIZE; x++ )
        {
          float val = 0;
          for ( int y = 0; y < sampleWidth; y++ )
            val += map[ ( x + y ) % WAVEFORMSPLINENOISEBUFFERSIZE ];
          NoiseMap[ x ] = val / (float)sampleWidth;
        }
        for ( int x = 0; x < WAVEFORMSPLINENOISEBUFFERSIZE; x++ )
          map[ x ] = NoiseMap[ x ];
      }
      NoiseCalculated = true;
    }
    float tn = fmod( t * WAVEFORMSPLINENOISEBUFFERSIZE, 1 );
    int tp = (int)( t * WAVEFORMSPLINENOISEBUFFERSIZE );
    wf = ( NoiseMap[ tp ] + ( NoiseMap[ ( tp + 1 ) % WAVEFORMSPLINENOISEBUFFERSIZE ] - NoiseMap[ tp ] )*tn ) * 2 - 1;
  }
  break;
#endif
  }
  wf *= WaveformAmplitude;
  if ( MultiplicativeWaveform )
    Value[ 0 ] *= wf;
  else
    Value[ 0 ] += wf;
}
#endif
#ifdef SPLINE_INTERPOLATION_SLERP
void CphxSpline_Quaternion16::Lerp( CphxSplineKey *a, CphxSplineKey *b, float t )
{
  D3DXQUATERNION q1, q2, r;
  q1 = D3DXQUATERNION( a->Value );
  q2 = D3DXQUATERNION( b->Value );
  D3DXQuaternionSlerp( &r, &q1, &q2, t );
  Value[ 0 ] = r.x;
  Value[ 1 ] = r.y;
  Value[ 2 ] = r.z;
  Value[ 3 ] = r.w;
}
#endif
#ifdef SPLINE_INTERPOLATION_SQUAD
void CphxSpline_Quaternion16::QuadraticInterpolation( CphxSplineKey *a, CphxSplineKey *b, CphxSplineKey *c, CphxSplineKey *d, float t )
{
  D3DXQUATERNION q0, q1, q2, q3, qa, qb, qc, r;
  q0 = D3DXQUATERNION( a->Value );
  q1 = D3DXQUATERNION( b->Value );
  q2 = D3DXQUATERNION( c->Value );
  q3 = D3DXQUATERNION( d->Value );
  D3DXQuaternionSquadSetup( &qa, &qb, &qc, &q0, &q1, &q2, &q3 );
  D3DXQuaternionSquad( &r, &q1, &qa, &qb, &qc, t );
  Value[ 0 ] = r.x;
  Value[ 1 ] = r.y;
  Value[ 2 ] = r.z;
  Value[ 3 ] = r.w;
}
#endif

// Phoenix/Scene.cpp
D3DXMATRIX phxViewMatrix;
D3DXMATRIX phxProjectionMatrix;
D3DXMATRIX phxPrevFrameViewMatrix;
D3DXMATRIX phxPrevFrameProjectionMatrix;
D3DXVECTOR4 phxCameraPos;
D3DXMATRIX phxIViewMatrix;
D3DXMATRIX phxIProjectionMatrix;
D3DXMATRIX phxWorldMatrix;
D3DXMATRIX phxITWorldMatrix;
D3DXVECTOR4 phxCameraDir; 
int Pivot( CphxRenderDataInstance **Instances, int first, int last )
{
  int  p = first;
  int pivot = Instances[ first ]->RenderPriority; 
  CphxRenderDataInstance *temp;
  for ( int i = first + 1; i <= last; i++ )
  {
    if ( Instances[ i ]->RenderPriority > pivot )
    {
      p++;
      temp = Instances[ i ];
      Instances[ i ] = Instances[ p ];
      Instances[ p ] = temp;
    }
  }
  temp = Instances[ p ];
  Instances[ p ] = Instances[ first ];
  Instances[ first ] = temp;
  return p;
}
void SortRenderLayer( CphxRenderDataInstance **Instaces, int first, int last )
{
  if ( first < last )
  {
    int pivot = Pivot( Instaces, first, last );
    SortRenderLayer( Instaces, first, pivot - 1 );
    SortRenderLayer( Instaces, pivot + 1, last );
  }
}
void CphxScene::UpdateSceneGraph( int Clip, float t )
{
  D3DXMATRIX Root;
  D3DXMatrixIdentity( &Root );
  for ( int x = 0; x < LayerCount; x++ )
    RenderLayers[ x ]->RenderInstances.FreeArray();
  LightCount = 0;
  UpdateSceneGraph( Clip, t, Root, this, NULL );
  for ( int x = 0; x < ObjectCount; x++ )
  {
    CphxObject *o = Objects[ x ];
    if ( o->Target )
    {
      o->TargetDirection = o->Target->WorldPosition - o->WorldPosition;
      D3DXVec3Normalize( &o->TargetDirection, &o->TargetDirection );
      o->SplineResults[ Spot_Direction_X ] = o->TargetDirection.x;
      o->SplineResults[ Spot_Direction_Y ] = o->TargetDirection.y;
      o->SplineResults[ Spot_Direction_Z ] = o->TargetDirection.z;
    }
  }
  CollectLights( this );
  for ( int x = 0; x < LayerCount; x++ )
    SortRenderLayer( RenderLayers[ x ]->RenderInstances.Array, 0, RenderLayers[ x ]->RenderInstances.ItemCount - 1 );
  for ( int x = 0; x < ObjectCount; x++ )
    if ( Objects[ x ]->ObjectType == Object_ParticleGravity ||
         Objects[ x ]->ObjectType == Object_ParticleDrag ||
         Objects[ x ]->ObjectType == Object_ParticleTurbulence ||
         Objects[ x ]->ObjectType == Object_ParticleVortex )
    {
      D3DXMATRIX m = Objects[ x ]->GetWorldMatrix();
      D3DXMatrixInverse( &Objects[ x ]->inverse, NULL, &m );
    }
}
void CphxScene::UpdateSceneGraph( int Clip, float t, D3DXMATRIX Root, CphxScene *RootScene, void *SubSceneData )
{
  for ( int x = 0; x < ObjectCount; x++ )
    if ( Objects[ x ]->Parent == NULL )
      Objects[ x ]->TraverseSceneGraph( Clip, t, Root, RootScene, SubSceneData );
}
void SetSamplers();
void CphxScene::CollectLights( CphxScene* sceneToCollectFrom )
{
  for ( int x = 0; x < sceneToCollectFrom->ObjectCount; x++ )
  {
    if ( LightCount >= 8 )
      return;
    CphxObject* object = sceneToCollectFrom->Objects[ x ];
    if ( object->ObjectType == Object_Light )
    {
      memcpy( &Lights[ LightCount ], &object->SplineResults[ Spline_Position_x ], sizeof( LIGHTDATA ) );
      if ( object->SplineResults[ Spline_Position_w ] != 0 )
      {
        Lights[ LightCount ].Position.x = object->WorldPosition.x;
        Lights[ LightCount ].Position.y = object->WorldPosition.y;
        Lights[ LightCount ].Position.z = object->WorldPosition.z;
      }
      else
      {
        Lights[ LightCount ].SpotDirection.x = object->WorldPosition.x;
        Lights[ LightCount ].SpotDirection.y = object->WorldPosition.y;
        Lights[ LightCount ].SpotDirection.z = object->WorldPosition.z;
        Lights[ LightCount ].Ambient.w = object->SplineResults[ Spline_Light_OrthoX ];
        Lights[ LightCount ].Diffuse.w = object->SplineResults[ Spline_Light_OrthoY ];
      }
      LightCount++;
    }
  }
}
void CphxScene::AddRenderDataInstance( CphxRenderLayerDescriptor *Layer, CphxRenderDataInstance *RDI )
{
  for ( int x = 0; x < LayerCount; x++ )
    if ( RenderLayers[ x ]->Descriptor == Layer )
    {
      RenderLayers[ x ]->RenderInstances.Add( RDI );
      return;
    }
#ifndef PHX_MINIMAL_BUILD
  delete RDI;
#endif
}
void CphxObject::TraverseSceneGraph( int Clip, float t, D3DXMATRIX CurrentMatrix, CphxScene *RootScene, void *SubSceneData )
{
  D3DXMATRIX m = CurrentMatrix;
  CalculateAnimation( Clip, t );
  D3DXMATRIX prs;
  D3DXMatrixTransformation( &prs, NULL, NULL, (D3DXVECTOR3*)&SplineResults[ Spline_Scale_x ], NULL, &RotationResult, (D3DXVECTOR3*)&SplineResults[ Spline_Position_x ] );
  D3DXMatrixMultiply( &m, &prs, &CurrentMatrix );
  prevMatrix = currMatrix;
  currMatrix = m;
  D3DXVECTOR4 v;
  D3DXVec3Transform( &v, (D3DXVECTOR3*)&SplineResults[ Spline_Position_x ], &CurrentMatrix );
  WorldPosition = *(D3DXVECTOR3*)&v;
  CreateRenderDataInstances( Clip, m, RootScene, SubSceneData ? SubSceneData : ToolData );
  for ( int x = 0; x < ChildCount; x++ )
    Children[ x ]->TraverseSceneGraph( Clip, t, m, RootScene, SubSceneData );
}
void CphxObject::CalculateAnimation( int Clip, float t )
{
  SplineResults[ Spline_Scale_x ] = 1;
  SplineResults[ Spline_Scale_y ] = 1;
  SplineResults[ Spline_Scale_z ] = 1;
  SplineResults[ Spline_Light_DiffuseR ] = 1;
  SplineResults[ Spline_Light_DiffuseG ] = 1;
  SplineResults[ Spline_Light_DiffuseB ] = 1;
  SplineResults[ Spline_Light_SpecularR ] = 1;
  SplineResults[ Spline_Light_SpecularG ] = 1;
  SplineResults[ Spline_Light_SpecularB ] = 1;
  SplineResults[ Spline_Camera_FOV ] = 1;
  SplineResults[ Spline_Particle_EmissionVelocity ] = 1;
  SplineResults[ Spline_AffectorPower ] = 1;
  SplineResults[ Spline_Particle_Scale ] = 1;
  SplineResults[ Spline_Particle_Stretch_X ] = 1;
  SplineResults[ Spline_Particle_Stretch_Y ] = 1;
  SplineResults[ Spline_Particle_EmissionPerSecond ] = 25;
  SplineResults[ Spline_Particle_Life ] = 10;
  SplineResults[ Spline_Light_OrthoX ] = 1;
  SplineResults[ Spline_Light_OrthoY ] = 1;
  for ( int x = 0; x < Clips[ Clip ]->SplineCount; x++ )
  {
    CphxClipSpline *s = Clips[ Clip ]->Splines[ x ];
    s->Spline->CalculateValue( t );
    SplineResults[ s->Type ] = s->Spline->Value[ 0 ];
    if ( s->Type == Spline_Rotation ) RotationResult = s->Spline->GetQuaternion();
  }
  Clips[ Clip ]->MaterialSplines->CalculateValues( t );
  SubSceneTarget = Clips[ Clip ]->SubSceneTarget;
  if ( ObjectType == Object_ParticleTurbulence )
  {
    RandSeed = Clips[ Clip ]->RandSeed;
    TurbulenceFrequency = Clips[ Clip ]->TurbulenceFrequency;
  }
}
D3DXMATRIX CphxObject::GetWorldMatrix()
{
  D3DXMATRIX prs;
  D3DXMatrixTransformation( &prs, NULL, NULL, (D3DXVECTOR3*)&SplineResults[ Spline_Scale_x ], NULL, &RotationResult, (D3DXVECTOR3*)&SplineResults[ Spline_Position_x ] );
#ifdef PHX_HAS_SCENE_OBJECT_HIERARCHIES
  if ( Parent )
    D3DXMatrixMultiply( &prs, &prs, &Parent->GetWorldMatrix() );
#endif
  return prs;
}
#ifdef PHX_OBJ_MODEL
void CphxObject_Model::CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData )
{
  Model->CreateRenderDataInstances( Clips[ Clip ], m, RootScene, SubSceneData ? SubSceneData : ToolData );
}
#endif
#ifdef PHX_OBJ_SUBSCENE
void CphxObject_SubScene::CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData )
{
  D3DXMATRIX mtx = m;
  D3DXMATRIX prs;
  D3DXMatrixTransformation( &prs, NULL, NULL, (D3DXVECTOR3*)&SplineResults[ Spline_Scale_x ], NULL, &RotationResult, (D3DXVECTOR3*)&SplineResults[ Spline_Position_x ] );
#ifndef PHX_MINIMAL_BUILD
  int clipId = max( 0, min( SubSceneTarget->ClipCount - 1, (int)SplineResults[ Spline_SubScene_Clip ] ) );
#endif
  int repeatCount = max( 1, (int)SplineResults[ Spline_SubScene_RepeatCount ] );
  float timeOffset = SplineResults[ Spline_SubScene_RepeatTimeOffset ];
  for ( int x = 0; x < repeatCount; x++ )
  {
    SubSceneTarget->UpdateSceneGraph(
#ifndef PHX_MINIMAL_BUILD
      clipId,
#else
      (int)SplineResults[ Spline_SubScene_Clip ],
#endif    
      fabs( fmod( SplineResults[ Spline_SubScene_Time ] + timeOffset * x, 1.0f ) ), mtx, RootScene, SubSceneData ? SubSceneData : ToolData );
    D3DXMatrixMultiply( &mtx, &prs, &mtx );
  }
  RootScene->CollectLights( SubSceneTarget );
}
#endif
#ifdef PHX_OBJ_EMITTERCPU
void CphxObject_ParticleEmitter_CPU::SpawnParticle( float t, D3DXMATRIX &m, D3DXMATRIX &o, float mt )
{
  int idx = -1;
  int minlife = Particles[ 0 ].LifeLeft;
  int particlecount = 1 << BufferSize;
  for ( int x = 0; x < particlecount; x++ )
  {
    if ( Particles[ x ].LifeLeft <= 0 )
    {
      idx = x;
      break;
    }
    if ( Particles[ x ].LifeLeft < minlife )
    {
      idx = x;
      minlife = Particles[ x ].LifeLeft;
    }
  }
  if ( idx == -1 )
  {
    if ( Aging )
      idx = 0;
    else
      return;
  }
  Particles[ idx ].MaxLife = Particles[ idx ].LifeLeft = Aging ? (int)( ( SplineResults[ Spline_Particle_Life ] + ( rand() / (float)RAND_MAX )*SplineResults[ Spline_Particle_LifeChaos ] ) * PARTICLEENGINE_FRAMERATE ) : 1;
  do
  {
    Particles[ idx ].Position = rand3();
  } while ( !( EmitterType != 1  || D3DXVec3LengthSq( &Particles[ idx ].Position ) < 0.25 ) );
  Particles[ idx ].RotationAxis = rand3();
  D3DXVec3Normalize( &Particles[ idx ].RotationAxis, &Particles[ idx ].RotationAxis );
  D3DXVECTOR3 outerboundarypos;
  D3DXVECTOR3 originalpos = Particles[ idx ].Position;
  float originallength = D3DXVec3Length( &originalpos );
  float poslength = max( max( fabs( originalpos.x ), fabs( originalpos.y ) ), fabs( originalpos.z ) ); 
  if ( EmitterType == 1 ) poslength = originallength; 
  outerboundarypos = originalpos*0.5f / poslength;
  float outerlength = D3DXVec3Length( &outerboundarypos );
  float r = lerp( InnerRadius / 255.0f, 1, originallength / outerlength );
  Particles[ idx ].Position = outerboundarypos*r;
  D3DXVECTOR4 va, vb, vc;
  D3DXVec3Transform( &va, &Particles[ idx ].Position, &m );
  D3DXVec3Transform( &vb, &Particles[ idx ].Position, &o );
  D3DXVec4Lerp( &vc, &vb, &va, 1 - mt );
  Particles[ idx ].Position = D3DXVECTOR3( vc );
  if ( !Target )
  {
    outerboundarypos = rand3();
    D3DXVec3Normalize( &TargetDirection, &outerboundarypos );
  }
  Particles[ idx ].Velocity = TargetDirection*0.01f*( SplineResults[ Spline_Particle_EmissionVelocity ] + ( rand() / (float)RAND_MAX )*SplineResults[ Spline_Particle_EmissionVelocityChaos ] );
  Particles[ idx ].RotationSpeed = SplineResults[ Spline_Particle_EmissionRotation ] + ( rand() / (float)RAND_MAX )*SplineResults[ Spline_Particle_EmissionRotationChaos ];
  if ( rand() > RAND_MAX / 2 && TwoDirRotate ) Particles[ idx ].RotationSpeed *= -1;
  Particles[ idx ].ScaleChaos = fmaxf(0, 1 + ( (rand() / (float)RAND_MAX) * 2 - 1 )*SplineResults[ Spline_Particle_ScaleChaos ] );
  Particles[ idx ].Scale = SplineResults[ Spline_Particle_Scale ] * Particles[ idx ].ScaleChaos;
  Particles[ idx ].StretchX = SplineResults[ Spline_Particle_Stretch_X ] * Particles[ idx ].Scale;
  Particles[ idx ].StretchY = SplineResults[ Spline_Particle_Stretch_Y ] * Particles[ idx ].Scale;
  Particles[ idx ].Position += Particles[ idx ].Velocity*t; 
  Particles[ idx ].Rotation = Particles[ idx ].RotationSpeed*t;
  if ( RandRotate )
    Particles[ idx ].Rotation = ( rand() / (float)RAND_MAX )*360.0f;
  Particles[ idx ].Chaos = rand() / (float)RAND_MAX;
}
int _cdecl ParticleSorter( const void *a, const void *b )
{
  float d = ( (PHXPARTICLEDISTANCE*)a )->Dist - ( (PHXPARTICLEDISTANCE*)b )->Dist;
  return d < 0 ? -1 : 1;
}
static CphxObject_ParticleAffector *affectors[ 256 ];
void CphxObject_ParticleEmitter_CPU::UpdateParticles( float elapsedtime, bool updatebuffer )
{
  int particlecount = 1 << BufferSize;
  Ticks += elapsedtime * PARTICLEENGINE_FRAMERATE;
  int objectcount = 1;
  int affectorcount = 0;
#ifdef PHX_HAS_SCENE_OBJECT_HIERARCHIES
  for ( int x = 0; x < Scene->ObjectCount; x++ )
  {
    if ( Scene->Objects[ x ]->Parent == this )
      objectcount++;
    if ( Scene->Objects[ x ]->ObjectType == Object_ParticleGravity ||
         Scene->Objects[ x ]->ObjectType == Object_ParticleDrag ||
         Scene->Objects[ x ]->ObjectType == Object_ParticleTurbulence ||
         Scene->Objects[ x ]->ObjectType == Object_ParticleVortex )
      affectors[ affectorcount++ ] = (CphxObject_ParticleAffector*)Scene->Objects[ x ];
  }
#endif
  D3DXMATRIX *matrices = new D3DXMATRIX[ objectcount ];
  D3DXMATRIX *oldmatrices = new D3DXMATRIX[ objectcount ];
  matrices[ 0 ] = currMatrix;
  oldmatrices[ 0 ] = prevMatrix;
#ifdef PHX_HAS_SCENE_OBJECT_HIERARCHIES
  int cnt = 1;
  for ( int x = 0; x < Scene->ObjectCount; x++ )
    if ( Scene->Objects[ x ]->Parent == this )
    {
      matrices[ cnt ] = Scene->Objects[ x ]->currMatrix;
      oldmatrices[ cnt++ ] = Scene->Objects[ x ]->prevMatrix;
    }
#endif
  while ( Ticks >= 1 )
  {
    for ( int y = 0; y < particlecount; y++ )
    {
      if ( Aging ) Particles[ y ].LifeLeft -= 1;
      if ( Particles[ y ].LifeLeft > 0 )
      {
        for ( int x = 0; x < affectorcount; x++ )
          if ( affectors[ x ]->ParticleInside( Particles[ y ].Position ) )
            Particles[ y ].Velocity += affectors[ x ]->GetForce( &Particles[ y ] );
        Particles[ y ].Position += Particles[ y ].Velocity;
        Particles[ y ].Rotation += Particles[ y ].RotationSpeed;
      }
    }
    if ( SplineResults[ Spline_Particle_EmissionPerSecond ] > 0 )
    {
      int cnt = 1 + (int)( ( 1 - fmod( EmissionFraction, 1.0f ) ) / ( PARTICLEENGINE_FRAMERATE / ( SplineResults[ Spline_Particle_EmissionPerSecond ] * objectcount ) ) );
      int idx = 0;
      while ( EmissionFraction < 1 )
      {
        int id = ( objIdxMod++ ) % objectcount;
        SpawnParticle( EmissionFraction - (int)EmissionFraction, matrices[ id ], oldmatrices[ id ], idx / (float)cnt );
        EmissionFraction += PARTICLEENGINE_FRAMERATE / ( SplineResults[ Spline_Particle_EmissionPerSecond ] * objectcount );
        idx++;
      }
    }
    EmissionFraction--;
    Ticks--;
  }
  delete[] oldmatrices;
  delete[] matrices;
  if ( !updatebuffer ) return;
  LiveCount = 0;
  D3DXVECTOR4 cd1, cd2;
  D3DXMATRIX mx;
  D3DXMatrixTranspose( &mx, &phxViewMatrix );
  D3DXVec3Transform( &cd1, &D3DXVECTOR3( 0, 0, 1 ), &mx );
  D3DXVec3Transform( &cd2, &D3DXVECTOR3( 0, 0, 0 ), &mx );
  D3DXVECTOR3 camdir = *( D3DXVECTOR3* )&( cd1 - cd2 );
  for ( int y = 0; y < particlecount; y++ )
  {
    if ( Particles[ y ].LifeLeft > 0 )
    {
      DistanceBuffer[ LiveCount ].Idx = y;
#ifdef PHX_HAS_PARTICLE_SORTING
      if ( Sort )
        DistanceBuffer[ LiveCount ].Dist = Particles[ y ].Position.x*camdir.x + Particles[ y ].Position.y*camdir.y + Particles[ y ].Position.z*camdir.z;
#endif
      LiveCount++;
    }
  }
#ifdef PHX_HAS_PARTICLE_SORTING
  if ( Sort )
    qsort( DistanceBuffer, LiveCount, sizeof( PHXPARTICLEDISTANCE ), ParticleSorter );
#endif
}
void CphxObject_ParticleEmitter_CPU::CreateRenderDataInstances( int Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *SubSceneData )
{
  if(simOnly)return; Clips[ Clip ]->MaterialSplines->ApplyToParameters( this );
  int passid = 0;
#if defined PHX_HAS_MESH_PARTICLES || defined PHX_HAS_SUBSCENE_PARTICLES
  {
    int particlecount = 1 << BufferSize;
    for ( int y = 0; y < particlecount; y++ )
    {
      if ( Particles[ y ].LifeLeft > 0 )
      {
        D3DXMATRIX m;
        D3DXQUATERNION q;
        if ( !RotateToDirection )
        {
          D3DXQuaternionRotationAxis( &q, &Particles[ y ].RotationAxis, ( Particles[ y ].Rotation + Particles[ y ].RotationSpeed * Ticks ) * 3.1415f / 180.0f );
        }
        else
        {
          D3DXVECTOR3 xd = Particles[ y ].Velocity;
          D3DXVECTOR3 yd, zd;
          D3DXVec3Normalize( &xd, &xd );
          D3DXVECTOR3 up( 0, 1, 0 );
          D3DXVec3Normalize( &zd, D3DXVec3Cross( &zd, &xd, &up ) );
          D3DXVec3Normalize( &yd, D3DXVec3Cross( &yd, &zd, &xd ) );
          D3DXMATRIX mx;
          D3DXMatrixIdentity( &mx );
          *( (D3DXVECTOR3*)mx.m[ 0 ] ) = xd;
          *( (D3DXVECTOR3*)mx.m[ 1 ] ) = yd;
          *( (D3DXVECTOR3*)mx.m[ 2 ] ) = zd;
          D3DXQuaternionRotationMatrix( &q, &mx );
          D3DXQUATERNION q2;
          D3DXQuaternionRotationAxis( &q2, &D3DXVECTOR3( 1, 0, 0 ), ( Particles[ y ].Rotation + Particles[ y ].RotationSpeed * Ticks ) * 3.1415f / 180.0f );
          D3DXQuaternionMultiply( &q, &q2, &q );
        }
        float life = Aging ? ( 1 - ( ( Particles[ y ].LifeLeft - Ticks ) / (float)Particles[ y ].MaxLife ) ) : 0.0f;
        float scale = 1;
        float scalex = 1;
        float scaley = 1;
        for ( int x = 0; x < Clips[ Clip ]->SplineCount; x++ )
        {
          if ( Clips[ Clip ]->Splines[ x ]->Type == Spline_Particle_Scale )
          {
            Clips[ Clip ]->Splines[ x ]->Spline->CalculateValue( life );
            scale = max(0, Particles[ y ].ScaleChaos) * Clips[ Clip ]->Splines[ x ]->Spline->Value[0];
          }
          if ( Clips[ Clip ]->Splines[ x ]->Type == Spline_Particle_Stretch_X )
          {
            Clips[ Clip ]->Splines[ x ]->Spline->CalculateValue( life );
            scalex = Clips[ Clip ]->Splines[ x ]->Spline->Value[ 0 ];
          }
          if ( Clips[ Clip ]->Splines[ x ]->Type == Spline_Particle_Stretch_Y )
          {
            Clips[ Clip ]->Splines[ x ]->Spline->CalculateValue( life );
            scaley = Clips[ Clip ]->Splines[ x ]->Spline->Value[ 0 ];
          }
        }
        D3DXVECTOR3 interpolatedPosition = Particles[ y ].Position + Particles[ y ].Velocity * Ticks;
        D3DXMatrixTransformation( &m, nullptr, nullptr, &D3DXVECTOR3( scale * scalex, scale * scaley, scale ), nullptr, &q, &interpolatedPosition );
#ifdef PHX_HAS_SUBSCENE_PARTICLES
        if ( SceneToEmit )
        {
          SceneToEmit->UpdateSceneGraph(0, life, m, RootScene, SubSceneData ? SubSceneData : ToolData );
        }
        else
#endif
#ifdef PHX_HAS_MESH_PARTICLES
        {
          Clips[ Clip ]->MaterialSplines->CalculateValues( life );
          ObjectToEmit->CreateRenderDataInstances( Clips[ Clip ], m, RootScene, SubSceneData ? SubSceneData : ToolData );
        }
#endif
      }
    }
  }
#endif
}
void CphxObject_ParticleEmitter_CPU::ResetParticles()
{
  objIdxMod = 0;
  D3DXMATRIX wm = GetWorldMatrix();
  currMatrix = prevMatrix = wm;
  memset( Particles, 0, sizeof( PHXPARTICLE )*( 1 << BufferSize ) );
  int pcount = ( ( 1 << BufferSize )*StartCount ) / 255;
  srand( RandSeed );
  DEBUGLOG( "Spawning %d particles", pcount );
  int objectcount = 1;
#ifdef PHX_HAS_SCENE_OBJECT_HIERARCHIES
  for ( int x = 0; x < Scene->ObjectCount; x++ )
    if ( Scene->Objects[ x ]->Parent == this )
      objectcount++;
#endif
  D3DXMATRIX *matrices = new D3DXMATRIX[ objectcount ];
  D3DXMATRIX *oldmatrices = new D3DXMATRIX[ objectcount ];
  matrices[ 0 ] = currMatrix;
  oldmatrices[ 0 ] = prevMatrix;
#ifdef PHX_HAS_SCENE_OBJECT_HIERARCHIES
  int cnt = 1;
  for ( int x = 0; x < Scene->ObjectCount; x++ )
    if ( Scene->Objects[ x ]->Parent == this )
    {
      matrices[ cnt ] = Scene->Objects[ x ]->currMatrix;
      oldmatrices[ cnt++ ] = Scene->Objects[ x ]->prevMatrix;
    }
#endif
  for ( int x = 0; x < pcount; x++ )
  {
    int id = ( objIdxMod++ ) % objectcount;
    SpawnParticle( 0, matrices[ id ], oldmatrices[ id ], 0 );
  }
  delete[] oldmatrices;
  delete[] matrices;
  Ticks = 0;
  UpdateParticles( 0 );
}
#endif
#if defined PHX_OBJ_PARTICLEDRAG || defined PHX_OBJ_PARTICLEGRAVITY || defined PHX_OBJ_PARTICLETURBULENCE || defined PHX_OBJ_PARTICLEVORTEX || defined PHX_OBJ_EMITTERCPU
bool CphxObject_ParticleAffector::ParticleInside( D3DXVECTOR3 v )
{
  D3DXVECTOR4 pos;
  D3DXVec3Transform( &pos, &v, &inverse );
  if ( AreaType )
    return pos.x<0.5f && pos.x>-0.5f && pos.y<0.5f && pos.y>-0.5f && pos.z<0.5f && pos.z>-0.5f;
  return true;
}
#endif
#ifdef PHX_OBJ_PARTICLETURBULENCE
void CphxObject_ParticleTurbulence::InitKernel()
{
  if ( RandSeed == calculatedKernelSeed )
    return;
  srand( RandSeed );
  calculatedKernelSeed = RandSeed;
  for ( int x = 0; x < 32; x++ )
    for ( int y = 0; y < 32; y++ )
      for ( int z = 0; z < 32; z++ )
      {
        for ( int i = 0; i < 3; i++ )
          Kernel[ x ][ y ][ z ][ i ] = (float)( rand() / (float)RAND_MAX ) - 0.5f;
        D3DXVec3Normalize( &Kernel[ x ][ y ][ z ], &Kernel[ x ][ y ][ z ] );
      }
}
D3DXVECTOR3 Lerp( const D3DXVECTOR3& a, const D3DXVECTOR3& b, float t )
{
  return a + ( b - a )*t;
}
D3DXVECTOR3 CphxObject_ParticleTurbulence::SampleKernel( const D3DXVECTOR4& Pos )
{
  int v[ 3 ];
  D3DXVECTOR3 f;
  D3DXVECTOR3 area[ 2 ][ 2 ][ 2 ];
  for ( int x = 0; x < 3; x++ )
  {
    v[ x ] = (int)Pos[ x ];
    if ( Pos[ x ] < 0 )
      v[ x ] -= 1;
    f[ x ] = ( Pos[ x ] - v[ x ] );
  }
  for ( int x = 0; x < 2; x++ )
    for ( int y = 0; y < 2; y++ )
      for ( int z = 0; z < 2; z++ )
        area[ x ][ y ][ z ] = Kernel[ ( v[ 0 ] + x ) & 31 ][ ( v[ 1 ] + y ) & 31 ][ ( v[ 2 ] + z ) & 31 ];
  D3DXVECTOR3 v1 = Lerp( area[ 0 ][ 0 ][ 0 ], area[ 1 ][ 0 ][ 0 ], f.x );
  D3DXVECTOR3 v2 = Lerp( area[ 0 ][ 1 ][ 0 ], area[ 1 ][ 1 ][ 0 ], f.x );
  D3DXVECTOR3 v3 = Lerp( area[ 0 ][ 0 ][ 1 ], area[ 1 ][ 0 ][ 1 ], f.x );
  D3DXVECTOR3 v4 = Lerp( area[ 0 ][ 1 ][ 1 ], area[ 1 ][ 1 ][ 1 ], f.x );
  D3DXVECTOR3 v5 = Lerp( v1, v2, f.y );
  D3DXVECTOR3 v6 = Lerp( v3, v4, f.y );
  D3DXVECTOR3 res = Lerp( v5, v6, f.z );
  D3DXVec3Normalize( &res, &res );
  return res;
}
D3DXVECTOR3 CphxObject_ParticleTurbulence::GetForce( PHXPARTICLE *p )
{
  InitKernel();
  D3DXVECTOR4 Pos;
  D3DXVec3Transform( &Pos, &p->Position, &inverse );
  D3DXVECTOR3 v3 = SampleKernel( Pos*TurbulenceFrequency ) + SampleKernel( Pos*( TurbulenceFrequency *2.0f ) )*( 1 / 2.0f ) + SampleKernel( Pos*( TurbulenceFrequency *4.0f ) )*( 1 / 4.0f );
  D3DXVec3Normalize( &v3, &v3 );
  return v3*( SplineResults[ Spline_AffectorPower ] / 100.0f );
}
#endif
#ifdef PHX_OBJ_PARTICLEDRAG
D3DXVECTOR3 CphxObject_ParticleDrag::GetForce( PHXPARTICLE *p )
{
  return p->Velocity*( -SplineResults[ Spline_AffectorPower ] );
}
#endif
#ifdef PHX_OBJ_PARTICLEGRAVITY
D3DXVECTOR3 CphxObject_ParticleGravity::GetForce( PHXPARTICLE *p )
{
  D3DXVECTOR3 pos = WorldPosition;
  if ( Directional )
  {
    D3DXVec3Normalize( &pos, &pos );
    return pos*( SplineResults[ Spline_AffectorPower ] / 100.0f );
  }
  D3DXVECTOR3 v = pos - p->Position;
  float l = D3DXVec3Length( &v );
  return v*( SplineResults[ Spline_AffectorPower ] / ( l * l * l ) / 100.0f ); 
}
#endif
#ifdef PHX_OBJ_PARTICLEVORTEX
D3DXVECTOR3 CphxObject_ParticleVortex::GetForce( PHXPARTICLE* p )
{
  float pwr = SplineResults[ Spline_AffectorPower ];
  D3DXVECTOR3 pos = WorldPosition;
  D3DXVECTOR3 v = pos - p->Position;
  D3DXVECTOR4 axis;
  D3DXVECTOR3 force;
  D3DXVec3Transform( &axis, &D3DXVECTOR3( 0, 1, 0 ), &GetWorldMatrix() );
  D3DXVec3Normalize( (D3DXVECTOR3*)&axis, (D3DXVECTOR3*)&axis );
  D3DXVec3Normalize( &v, &v );
  D3DXVec3Cross( &force, (D3DXVECTOR3*)&axis, &v );
  return force * pwr;
}
#endif

// Phoenix/Model.cpp

void CphxModel::CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *ToolData )
{
  for ( int x = 0; x < Objects.NumItems(); x++ )
    Objects[ x ]->CreateRenderDataInstances( Clip, m, RootScene, ToolData );
}
D3DXMATRIX CphxModelObject::GetMatrix()
{
  D3DXMATRIX m;
  D3DXMatrixIdentity( &m );
  for ( int x = 0; x < 4; x++ )
    for ( int y = 0; y < 3; y++ )
      m.m[ x ][ y ] = TransformationF16[ y + x * 3 ];
  return m;
}
void CphxModelObject_Mesh::CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *CloneData )
{
  if (simOnly || !Material) return;
  D3DXMatrixMultiply( &phxWorldMatrix, &GetMatrix(), &m );
  D3DXMatrixInverse( &phxITWorldMatrix, NULL, &phxWorldMatrix );
  D3DXMatrixTranspose( &phxITWorldMatrix, &phxITWorldMatrix );
  Clip->MaterialSplines->ApplyToParameters( this );
  int passid = 0;
  for ( int x = 0; x < Material->TechCount; x++ )
    for ( int y = 0; y < Material->Techniques[ x ]->PassCount; y++ )
      Material->Techniques[ x ]->CollectAnimatedData( MaterialState[ passid++ ], y );
  Material->CreateRenderDataInstances( this, RootScene, CloneData ? CloneData : ToolObject );
}
void CphxModelObject_Clone::CreateRenderDataInstances( CphxObjectClip *Clip, const D3DXMATRIX &m, CphxScene *RootScene, void *ToolData )
{
  D3DXMATRIX newm;
  D3DXMatrixMultiply( &newm, &GetMatrix(), &m );
  for ( int x = 0; x < ClonedObjects.NumItems(); x++ )
    ClonedObjects[ x ]->CreateRenderDataInstances( Clip, newm, RootScene, ToolData ? ToolData : ToolObject );
}

// Phoenix/Material.cpp
int CphxMaterialParameterBatch::CollectAnimatedData()
{
  int DataPos = 0;
  for ( int x = 0; x < ParamCount; x++ )
  {
    CphxMaterialParameter *p = Parameters[ x ];
    if ( p->Scope != PARAM_ANIMATED ) continue;
    switch ( p->Type )
    {
    case PARAM_FLOAT:
      CollectedData[ DataPos ] = p->Value.Float;
      break;
    case PARAM_COLOR:
      for ( int y = 0; y < 4; y++ )
        CollectedData[ DataPos + y ] = p->Value.Color[ y ];
      break;
    }
    switch ( Parameters[ x ]->Type )
    {
    case PARAM_FLOAT: DataPos += 1; break;
    case PARAM_COLOR: DataPos += 4; break;
    }
  }
  return DataPos;
}
void CphxMaterialSplineBatch::ApplyToParameters( void *GroupingData )
{
  for ( int x = 0; x < SplineCount; x++ )
    if ( Splines[ x ]->GroupingData == GroupingData || GroupingData == NULL )
      Splines[ x ]->Target->Value = Splines[ x ]->GetValue();
}
void CphxMaterialSplineBatch::CalculateValues( float t )
{
  for ( int x = 0; x < SplineCount; x++ )
    Splines[ x ]->CalculateValue( t );
}
void CphxMaterialTechnique::CreateRenderDataInstances( CphxMaterialPassConstantState **MaterialState, int &passid, CphxScene *RootScene, ID3D11Buffer *VertexBuffer, ID3D11Buffer *IndexBuffer, ID3D11Buffer *WireBuffer, int VertexCount, int IndexCount, void *ToolData, bool Indexed )
{
  for ( int x = 0; x < PassCount; x++ )
  {
    CphxRenderDataInstance *ri = new CphxRenderDataInstance();
    ri->VertexBuffer = VertexBuffer;
    ri->IndexBuffer = IndexBuffer;
    ri->WireBuffer = WireBuffer;
    ri->TriIndexCount = VertexCount;
    ri->WireIndexCount = IndexCount;
    ri->ToolData = ToolData;
    ri->Indexed = Indexed;
    ri->Wireframe = MaterialState[ passid ]->Wireframe;
    ri->RenderPriority = MaterialState[ passid ]->RenderPriority;
    memcpy( &ri->VS, &RenderPasses[ x ]->VS, sizeof( void* ) * 5 );
    memcpy( &ri->BlendState, &MaterialState[ passid ]->BlendState, sizeof( void* ) * 11 );
    int constdatasize = MaterialState[ passid ]->ConstantDataSize;
    int dyndatasize = MaterialState[ passid ]->AnimatedDataSize;
    memcpy( ri->MaterialData, MaterialState[ passid ]->ConstantData, constdatasize );
    memcpy( ri->MaterialData + constdatasize / sizeof( float ), MaterialState[ passid ]->AnimatedData, dyndatasize );
    ri->Matrices[ 0 ] = phxWorldMatrix;
    ri->Matrices[ 1 ] = phxITWorldMatrix;
    RootScene->AddRenderDataInstance( TargetLayer, ri );
    passid++;
  }
}
void CphxMaterialTechnique::CollectAnimatedData( CphxMaterialPassConstantState *State, int Pass )
{
  CphxMaterialParameterBatch &techbatch = Parameters;
  int datasize = techbatch.CollectAnimatedData();
  CphxMaterialParameterBatch &passbatch = RenderPasses[ Pass ]->Parameters;
  int passdatasize = passbatch.CollectAnimatedData();
  memcpy( State->AnimatedData, techbatch.CollectedData, datasize * sizeof( float ) );
  memcpy( State->AnimatedData + datasize, passbatch.CollectedData, passdatasize * sizeof( float ) );
  State->AnimatedDataSize = ( datasize + passdatasize ) * sizeof( float );
}
void CphxMaterial::CreateRenderDataInstances( CphxModelObject_Mesh *Model, CphxScene *RootScene, void *ToolData )
{
  int passid = 0;
  for ( int x = 0; x < TechCount; x++ )
    Techniques[ x ]->CreateRenderDataInstances( Model->MaterialState, passid, RootScene, Model->VxBuffer, Model->IndexBuffer, Model->WireBuffer, Model->TriCount * 3, Model->EdgeCount * 2, ToolData, true );
}
void CphxMaterial::CreateRenderDataInstances( CphxMaterialPassConstantState **State, CphxScene *RootScene, ID3D11Buffer *VxBuffer, int VertexCount )
{
  int passid = 0;
  for ( int x = 0; x < TechCount; x++ )
    Techniques[ x ]->CreateRenderDataInstances( State, passid, RootScene, VxBuffer, NULL, NULL, VertexCount, 0, NULL, false );
}
MATERIALVALUE CphxMaterialSpline::GetValue()
{
  MATERIALVALUE v;
  for ( int x = 0; x < 4; x++ )
    v.Color[ x ] = Splines[ x ]->Value[ 0 ];
  return v;
}
void CphxMaterialSpline::CalculateValue( float t )
{
  for ( int x = 0; x < 4; x++ )
    Splines[ x ]->CalculateValue( t );
}

#include "bridge.hpp"

// Phoenix/Timeline.cpp
extern bool phxDone;
D3DXVECTOR3 EyeOffset;
D3DXVECTOR3 TargetOffset;
CphxObject* cameraOverride;
#ifdef PHX_EVENT_ENDDEMO
void CphxEvent_EndDemo::Render( float t, float prevt, float aspect, bool subroutine )
{
  phxDone = true;
}
#endif
#ifdef PHX_EVENT_RENDERDEMO
void CphxEvent_RenderDemo::Render( float t, float prevt, float aspect, bool subroutine )
{
  if ( subroutine ) return; 
}
#endif
static ID3D11ShaderResourceView *rv[ 8 ] = { 0, 0, 0, 0, 0, 0, 0, 0 };
void Prepare2dRender();
#ifdef PHX_EVENT_SHADERTOY
void CphxEvent_Shadertoy::Render( float t, float prevt, float aspect, bool subroutine )
{
  if ( !Tech ) return;
  MaterialSplines->CalculateValues( t );
  MaterialSplines->ApplyToParameters( NULL );
  for ( int y = 0; y < Tech->PassCount; y++ )
    Tech->CollectAnimatedData( MaterialState[ y ], y );
emitPost(Tech,MaterialState[0]);emitEffects(Tech,MaterialState,t);
}

// Phoenix/Timeline.cpp
#endif
static float up[] = { 0, 1, 0 };
#ifdef PHX_EVENT_CAMOVERRIDE
void CphxEvent_CameraOverride::Render( float t, float prevt, float aspect, bool subroutine )
{
  if ( !Scene || ( !Camera ) ) return;
  Scene->UpdateSceneGraph( Clip, t );
  cameraOverride = Camera;
}
#endif
#ifdef PHX_EVENT_RENDERSCENE
void CphxEvent_RenderScene::Render( float t, float prevt, float aspect, bool subroutine )
{
  if (simOnly || !Scene || ( !Camera && !cameraOverride )) return;
  CphxObject* actualCamera = cameraOverride ? cameraOverride : Camera;
  for ( int x = 0; x < 2; x++ )
  {
    phxPrevFrameViewMatrix = phxViewMatrix;
    phxPrevFrameProjectionMatrix = phxProjectionMatrix;
    Scene->UpdateSceneGraph( Clip, x ? t : prevt );
    actualCamera->WorldPosition += EyeOffset;
    D3DXVECTOR3 eye = actualCamera->WorldPosition;
    D3DXVECTOR3 dir = *( (D3DXVECTOR3*)&actualCamera->SplineResults[ Spot_Direction_X ] );
    phxCameraPos = D3DXVECTOR4( eye.x, eye.y, eye.z, 1 );
    D3DXMATRIX RollMat;
    D3DXVECTOR4 rolledup;
    D3DXVec3Transform( &rolledup, (D3DXVECTOR3*)up, D3DXMatrixRotationAxis( &RollMat, &dir, actualCamera->SplineResults[ Spline_Camera_Roll ] * 3.14159265359f*2.0f ) );
    D3DXMatrixLookAtRH( &phxViewMatrix, &( eye ), &( eye + dir + TargetOffset ), (D3DXVECTOR3*)&rolledup );
    float fovYper2 = ( actualCamera->SplineResults[ Spline_Camera_FOV ] * 3.14159265359f / 4.0f ) / 2.0f;
    float zn = 0.01f;
    float cotFov = cos( fovYper2 ) / sin( fovYper2 );
    float t = zn / cotFov;
    float r = zn * aspect / cotFov;
    float xOffset = actualCamera->camCenterX / 127.0f * r;
    float yOffset = actualCamera->camCenterY / 127.0f * t;
    D3DXMatrixPerspectiveOffCenterRH( &phxProjectionMatrix, -r + xOffset, r + xOffset, -t + yOffset, t + yOffset, zn, 2000.0f );
#ifdef PHX_OBJ_EMITTERCPU
    {
      for ( int x = 0; x < Scene->ObjectCount; x++ )
        if ( Scene->Objects[ x ]->ObjectType == Object_ParticleEmitterCPU )
        {
          CphxObject_ParticleEmitter_CPU *p = (CphxObject_ParticleEmitter_CPU*)Scene->Objects[ x ];
            p->UpdateParticles( 0, true ); 
        }
    }
#endif
  }
    Scene->Render( ClearColor, ClearZ, 0 );
}
#endif
unsigned int TimelineFramerate;
int CurrentFrame;
#ifdef PHX_EVENT_PARTICLECALC
void CphxEvent_ParticleCalc::Render( float t, float prevt, float aspect, bool subroutine )
{
  if ( !Scene  ) return;
  int tme = ( ( EndFrame - StartFrame ) * t + StartFrame ) * 1000.0f / TimelineFramerate;
  if ( !OnScreenLastFrame )
  {
    lastt = t;
    lasttime = tme;
    OnScreenLastFrame = true;
  }
  Scene->UpdateSceneGraph( Clip, lastt );
  Scene->UpdateSceneGraph( Clip, t );
  for ( int x = 0; x < Scene->ObjectCount; x++ )
    if ( Scene->Objects[ x ]->ObjectType == Object_ParticleEmitterCPU )
    {
      CphxObject_ParticleEmitter_CPU *p = (CphxObject_ParticleEmitter_CPU*)Scene->Objects[ x ];
        p->UpdateParticles( ( tme - lasttime ) / 1000.0f, false );
    }
  lasttime = tme;
  lastt = t;
}
#endif
#ifdef PHX_EVENT_CAMSHAKE
static long aholdrand = 1L;
int __cdecl arand()
{
  return( ( ( aholdrand = aholdrand * 214013L + 2531011L ) >> 16 ) & 0x7fff );
}
void CphxEvent_CameraShake::Render( float t, float prevt, float aspect, bool subroutine )
{
  float dist = 1 / (float)ShakesPerSec;
  float currTime = CurrentFrame / (float)TimelineFramerate;
  float d1 = fmod( currTime, dist );
  float d = d1 / dist;
  int t1 = (int)( ( currTime - d1 )*TimelineFramerate );
  int t2 = (int)( ( currTime - d1 + dist )*TimelineFramerate );
  aholdrand = t1;
  D3DXVECTOR3 eo1, eo2, to1, to2;
  for ( int x = 0; x < 3; x++ )
  {
    eo1[ x ] = arand() / (float)RAND_MAX - 0.5f;
    to1[ x ] = arand() / (float)RAND_MAX - 0.5f;
  }
  aholdrand = t2;
  for ( int x = 0; x < 3; x++ )
  {
    eo2[ x ] = arand() / (float)RAND_MAX - 0.5f;
    to2[ x ] = arand() / (float)RAND_MAX - 0.5f;
  }
  EyeIntensity->CalculateValue( t );
  TargetIntensity->CalculateValue( t );
  EyeOffset = ( ( eo2 - eo1 )*d + eo1 )*EyeIntensity->Value[ 0 ];
  TargetOffset = ( ( to2 - to1 )*d + to1 )*TargetIntensity->Value[ 0 ];
}
#endif
void CphxTimeline::Render( float Frame, bool tool, bool subroutine )
{
  cameraOverride = nullptr;
  TimelineFramerate = FrameRate;
  CurrentFrame = (int)Frame;
  EyeOffset = TargetOffset = D3DXVECTOR3( 0, 0, 0 );
  for ( int x = 0; x < EventCount; x++ )
  {
    if ( Events[ x ]->StartFrame <= (int)Frame && (int)Frame < Events[ x ]->EndFrame )
    {
      float t = ( Frame - Events[ x ]->StartFrame ) / ( Events[ x ]->EndFrame - Events[ x ]->StartFrame ); 
      float prevt = ( Frame - 1 - Events[ x ]->StartFrame ) / ( Events[ x ]->EndFrame - Events[ x ]->StartFrame ); 
      if ( Events[ x ]->Time ) 
      {
        Events[ x ]->Time->CalculateValue( prevt );
        prevt = Events[ x ]->Time->Value[ 0 ];
        Events[ x ]->Time->CalculateValue( t ); 
        t = Events[ x ]->Time->Value[ 0 ];
      }
      Events[ x ]->Render( t, prevt, AspectX / (float)AspectY, subroutine );
      Target = Events[ x ]->Target;
      Events[ x ]->OnScreenLastFrame = true;
    }
    else Events[ x ]->OnScreenLastFrame = false;
  }
}
void CphxObject_ParticleEmitter_CPU::UpdateSplineTexture(){}
void CphxProject::LoadProject(){
 Timeline.FrameRate=120; Timeline.AspectX=16;Timeline.AspectY=9;
 int Count=0,numT;
 section(0);

// Phoenix/Project.cpp
  Count = readbyte( Stream_Main ); 
  { numT=Count;}
  Techniques = new CphxMaterialTechnique[ Count ];
  for ( int x = 0; x < Count; x++ )
  {
    DEBUGLOG( "Loading Material Technique %d", x );
    Techniques[ x ].TargetLayer = &RenderLayers[ readbyte( Stream_Main ) ];
    ImportMaterialParams( this, Techniques[ x ].Parameters );
    Techniques[ x ].PassCount = readbyte( Stream_Main );
    Techniques[ x ].RenderPasses = new CphxMaterialRenderPass*[ Techniques[ x ].PassCount ];
    for ( int y = 0; y < Techniques[ x ].PassCount; y++ )
    {
      CphxMaterialRenderPass *p = new CphxMaterialRenderPass;
      Techniques[ x ].RenderPasses[ y ] = p;
      ImportMaterialParams( this, p->Parameters );

 p->PS=(ID3D11PixelShader*)(x+1);
 }}

// Phoenix/Project.cpp
  Count = readbyte( Stream_Main ); 
  Materials = new CphxMaterial[ Count ];
  for ( int x = 0; x < Count; x++ )
  {
    Materials[ x ].TechCount = readbyte( Stream_Main );
    Materials[ x ].Techniques = new CphxMaterialTechnique*[ Materials[ x ].TechCount ];
    for ( int y = 0; y < Materials[ x ].TechCount; y++ )
    {
      Materials[ x ].Techniques[ y ] = &Techniques[ readbyte( Stream_Main ) ];
      Materials[ x ].PassCount += Materials[ x ].Techniques[ y ]->PassCount;
    }
  }
section(1);

// Phoenix/Project.cpp
  Count = readbyte( Stream_Main ); 
  Models = new CphxModel[ Count ];
  for ( int x = 0; x < Count; x++ )
  {
    unsigned char objectcount = readbyte( Stream_Main );
    Models[ x ].Objects.Array = new CphxModelObject*[ objectcount ];
    Models[ x ].Objects.ItemCount = objectcount;
    for ( int y = 0; y < objectcount; y++ )
    {
      PHXMESHPRIMITIVE primitive = (PHXMESHPRIMITIVE)( readbyte( Stream_ModelPrimitives ) );
      CphxModelObject *o;
      CphxModelObject_Mesh *m;
      CphxModelObject_Clone *c;
      if ( primitive == Mesh_Clone )
        o = c = new CphxModelObject_Clone;
      else
        o = m = new CphxModelObject_Mesh;
      o->Primitive = primitive;
      Models[ x ].Objects[ y ] = o;
      memcpy( o->TransformationF16, datastreams[ Stream_ModelTransformation ], 24 ); 
      datastreams[ Stream_ModelTransformation ] += 24;
      if ( primitive != Mesh_Clone ) 
      {
        memcpy( m->MeshParameters, datastreams[ Stream_ModelParameters ], MeshPrimitiveParameterCounts[ primitive ] );
        datastreams[ Stream_ModelParameters ] += MeshPrimitiveParameterCounts[ primitive ];
      }
      switch ( primitive )
      {
#ifdef PHX_MESH_CREATETEXT
      case Mesh_Text:
        m->Text = (char*)skiptext( Stream_ASCIIZ );
        break;
#endif
#ifdef PHX_MESH_COPY
      case Mesh_Copy:
        o->parentobjcount = 1;
        break;
#endif
#ifdef PHX_MESH_SCATTER
      case Mesh_Scatter:
#endif
#ifdef PHX_MESH_LOFT
      case Mesh_Loft:
#endif
#if defined(PHX_MESH_SCATTER) || defined(PHX_MESH_LOFT)
        o->parentobjcount = 2;
        break;
#endif
      case Mesh_Clone:
#ifdef PHX_MESH_MERGE
      case Mesh_Merge:
#endif
        o->parentobjcount = readbyte( Stream_ModelReferences );
        break;
      }
      o->parentobjects = datastreams[ Stream_ModelReferences ];
      datastreams[ Stream_ModelReferences ] += o->parentobjcount;
      if ( !(
#ifdef PHX_MESH_LINE
        primitive == Mesh_Line ||
#endif
#ifdef PHX_MESH_ARC
        primitive == Mesh_Arc ||
#endif
#ifdef PHX_MESH_SPLINE
        primitive == Mesh_Spline ||
#endif				  
        primitive == Mesh_Clone ) ) 
      {
        ImportVariableMaterialData( this, m->Material, m->MaterialState );
      }
      int fcount = readbyte( Stream_ModelFilterCount );
      if ( fcount )
      {
        m->FilterCount = fcount;
        m->FilterData = new PHXMESHFILTERDATA[ m->FilterCount ];
        for ( int z = 0; z < m->FilterCount; z++ )
        {
          m->FilterData[ z ].Type = (PHXMESHFILTER)( readbyte( Stream_ModelFilterType ) );
          m->FilterData[ z ].FilterParams = datastreams[ Stream_ModelFilterData ];
          datastreams[ Stream_ModelFilterData ] += MeshFilterParameterCounts[ m->FilterData[ z ].Type ];
          PHXDATASTREAMS SrcStream = Stream_ModelTransformation;
#ifdef PHX_MESH_CALCULATETINT
          if ( m->FilterData[ z ].Type == ModelFilter_TintMesh )
            SrcStream = Stream_TextureOperatorReference;
#endif
          m->FilterData[ z ].filtertransform = (D3DXFLOAT16*)datastreams[ SrcStream ];
          datastreams[ SrcStream ] += MeshFilterExtraDataSize[ m->FilterData[ z ].Type ];
        }
      }
    }

 for(int j=0;j<objectcount;j++){
  auto o=Models[x].Objects[j];
  if(o->Primitive==Mesh_Clone)for(int i=0;i<o->parentobjcount;i++)
    o->ClonedObjects.Add(Models[x].Objects[o->parentobjects[i]]);
 }
}
 {auto m=(CphxModelObject_Mesh*)Models[30].Objects[0]; m->VxBuffer=(ID3D11Buffer*)1;m->TriCount=180/3;}
 {auto m=(CphxModelObject_Mesh*)Models[30].Objects[1]; m->VxBuffer=(ID3D11Buffer*)2;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[30].Objects[2]; m->VxBuffer=(ID3D11Buffer*)3;m->TriCount=1560/3;}
 {auto m=(CphxModelObject_Mesh*)Models[30].Objects[10]; m->VxBuffer=(ID3D11Buffer*)4;m->TriCount=3144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[30].Objects[11]; m->VxBuffer=(ID3D11Buffer*)5;m->TriCount=3144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[30].Objects[13]; m->VxBuffer=(ID3D11Buffer*)6;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[31].Objects[0]; m->VxBuffer=(ID3D11Buffer*)7;m->TriCount=1656/3;}
 {auto m=(CphxModelObject_Mesh*)Models[31].Objects[1]; m->VxBuffer=(ID3D11Buffer*)8;m->TriCount=4032/3;}
 {auto m=(CphxModelObject_Mesh*)Models[20].Objects[2]; m->VxBuffer=(ID3D11Buffer*)9;m->TriCount=35190/3;}
 {auto m=(CphxModelObject_Mesh*)Models[2].Objects[0]; m->VxBuffer=(ID3D11Buffer*)10;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[21].Objects[0]; m->VxBuffer=(ID3D11Buffer*)11;m->TriCount=7920/3;}
 {auto m=(CphxModelObject_Mesh*)Models[78].Objects[0]; m->VxBuffer=(ID3D11Buffer*)12;m->TriCount=126720/3;}
 {auto m=(CphxModelObject_Mesh*)Models[22].Objects[0]; m->VxBuffer=(ID3D11Buffer*)13;m->TriCount=126720/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[0]; m->VxBuffer=(ID3D11Buffer*)14;m->TriCount=5976/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[3]; m->VxBuffer=(ID3D11Buffer*)15;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[4]; m->VxBuffer=(ID3D11Buffer*)16;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[5]; m->VxBuffer=(ID3D11Buffer*)17;m->TriCount=108/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[6]; m->VxBuffer=(ID3D11Buffer*)18;m->TriCount=60/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[7]; m->VxBuffer=(ID3D11Buffer*)19;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[8]; m->VxBuffer=(ID3D11Buffer*)20;m->TriCount=84/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[9]; m->VxBuffer=(ID3D11Buffer*)21;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[0]; m->VxBuffer=(ID3D11Buffer*)22;m->TriCount=5976/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[1]; m->VxBuffer=(ID3D11Buffer*)23;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[2]; m->VxBuffer=(ID3D11Buffer*)24;m->TriCount=6936/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[3]; m->VxBuffer=(ID3D11Buffer*)25;m->TriCount=108/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[4]; m->VxBuffer=(ID3D11Buffer*)26;m->TriCount=7512/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[5]; m->VxBuffer=(ID3D11Buffer*)27;m->TriCount=3588/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[6]; m->VxBuffer=(ID3D11Buffer*)28;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[7]; m->VxBuffer=(ID3D11Buffer*)29;m->TriCount=5976/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[8]; m->VxBuffer=(ID3D11Buffer*)30;m->TriCount=96/3;}
 {auto m=(CphxModelObject_Mesh*)Models[23].Objects[9]; m->VxBuffer=(ID3D11Buffer*)31;m->TriCount=2784/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[0]; m->VxBuffer=(ID3D11Buffer*)32;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[1]; m->VxBuffer=(ID3D11Buffer*)33;m->TriCount=84/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[2]; m->VxBuffer=(ID3D11Buffer*)34;m->TriCount=3588/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[3]; m->VxBuffer=(ID3D11Buffer*)35;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[4]; m->VxBuffer=(ID3D11Buffer*)36;m->TriCount=72/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[5]; m->VxBuffer=(ID3D11Buffer*)37;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[6]; m->VxBuffer=(ID3D11Buffer*)38;m->TriCount=7512/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[7]; m->VxBuffer=(ID3D11Buffer*)39;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[8]; m->VxBuffer=(ID3D11Buffer*)40;m->TriCount=6936/3;}
 {auto m=(CphxModelObject_Mesh*)Models[24].Objects[9]; m->VxBuffer=(ID3D11Buffer*)41;m->TriCount=108/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[2]; m->VxBuffer=(ID3D11Buffer*)42;m->TriCount=60/3;}
 {auto m=(CphxModelObject_Mesh*)Models[26].Objects[0]; m->VxBuffer=(ID3D11Buffer*)43;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[26].Objects[1]; m->VxBuffer=(ID3D11Buffer*)44;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[26].Objects[2]; m->VxBuffer=(ID3D11Buffer*)45;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[26].Objects[3]; m->VxBuffer=(ID3D11Buffer*)46;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[17].Objects[1]; m->VxBuffer=(ID3D11Buffer*)47;m->TriCount=7512/3;}
 {auto m=(CphxModelObject_Mesh*)Models[25].Objects[0]; m->VxBuffer=(ID3D11Buffer*)48;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[25].Objects[2]; m->VxBuffer=(ID3D11Buffer*)49;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[25].Objects[3]; m->VxBuffer=(ID3D11Buffer*)50;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[25].Objects[4]; m->VxBuffer=(ID3D11Buffer*)51;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[25].Objects[5]; m->VxBuffer=(ID3D11Buffer*)52;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[25].Objects[1]; m->VxBuffer=(ID3D11Buffer*)53;m->TriCount=288/3;}
 {auto m=(CphxModelObject_Mesh*)Models[82].Objects[1]; m->VxBuffer=(ID3D11Buffer*)54;m->TriCount=1689600/3;}
 {auto m=(CphxModelObject_Mesh*)Models[81].Objects[0]; m->VxBuffer=(ID3D11Buffer*)55;m->TriCount=1140/3;}
 {auto m=(CphxModelObject_Mesh*)Models[72].Objects[1]; m->VxBuffer=(ID3D11Buffer*)56;m->TriCount=4800/3;}
 {auto m=(CphxModelObject_Mesh*)Models[61].Objects[2]; m->VxBuffer=(ID3D11Buffer*)57;m->TriCount=30600/3;}
 {auto m=(CphxModelObject_Mesh*)Models[63].Objects[0]; m->VxBuffer=(ID3D11Buffer*)58;m->TriCount=408960/3;}
 {auto m=(CphxModelObject_Mesh*)Models[63].Objects[1]; m->VxBuffer=(ID3D11Buffer*)59;m->TriCount=299520/3;}
 {auto m=(CphxModelObject_Mesh*)Models[4].Objects[0]; m->VxBuffer=(ID3D11Buffer*)60;m->TriCount=3840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[89].Objects[2]; m->VxBuffer=(ID3D11Buffer*)61;m->TriCount=184320/3;}
 {auto m=(CphxModelObject_Mesh*)Models[70].Objects[0]; m->VxBuffer=(ID3D11Buffer*)62;m->TriCount=3840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[64].Objects[0]; m->VxBuffer=(ID3D11Buffer*)63;m->TriCount=55296/3;}
 {auto m=(CphxModelObject_Mesh*)Models[62].Objects[2]; m->VxBuffer=(ID3D11Buffer*)64;m->TriCount=30600/3;}
 {auto m=(CphxModelObject_Mesh*)Models[16].Objects[0]; m->VxBuffer=(ID3D11Buffer*)65;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[5].Objects[0]; m->VxBuffer=(ID3D11Buffer*)66;m->TriCount=4470/3;}
 {auto m=(CphxModelObject_Mesh*)Models[6].Objects[0]; m->VxBuffer=(ID3D11Buffer*)67;m->TriCount=4470/3;}
 {auto m=(CphxModelObject_Mesh*)Models[12].Objects[2]; m->VxBuffer=(ID3D11Buffer*)68;m->TriCount=92160/3;}
 {auto m=(CphxModelObject_Mesh*)Models[13].Objects[2]; m->VxBuffer=(ID3D11Buffer*)69;m->TriCount=90/3;}
 {auto m=(CphxModelObject_Mesh*)Models[74].Objects[0]; m->VxBuffer=(ID3D11Buffer*)70;m->TriCount=13824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[77].Objects[0]; m->VxBuffer=(ID3D11Buffer*)71;m->TriCount=13824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[97].Objects[0]; m->VxBuffer=(ID3D11Buffer*)72;m->TriCount=3888/3;}
 {auto m=(CphxModelObject_Mesh*)Models[97].Objects[1]; m->VxBuffer=(ID3D11Buffer*)73;m->TriCount=960/3;}
 {auto m=(CphxModelObject_Mesh*)Models[35].Objects[0]; m->VxBuffer=(ID3D11Buffer*)74;m->TriCount=13824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[35].Objects[1]; m->VxBuffer=(ID3D11Buffer*)75;m->TriCount=13824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[35].Objects[2]; m->VxBuffer=(ID3D11Buffer*)76;m->TriCount=13824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[1].Objects[0]; m->VxBuffer=(ID3D11Buffer*)77;m->TriCount=15360/3;}
 {auto m=(CphxModelObject_Mesh*)Models[14].Objects[0]; m->VxBuffer=(ID3D11Buffer*)78;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[0].Objects[0]; m->VxBuffer=(ID3D11Buffer*)79;m->TriCount=390150/3;}
 {auto m=(CphxModelObject_Mesh*)Models[9].Objects[0]; m->VxBuffer=(ID3D11Buffer*)80;m->TriCount=3840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[9].Objects[1]; m->VxBuffer=(ID3D11Buffer*)81;m->TriCount=61440/3;}
 {auto m=(CphxModelObject_Mesh*)Models[15].Objects[0]; m->VxBuffer=(ID3D11Buffer*)82;m->TriCount=96/3;}
 {auto m=(CphxModelObject_Mesh*)Models[73].Objects[1]; m->VxBuffer=(ID3D11Buffer*)83;m->TriCount=4920/3;}
 {auto m=(CphxModelObject_Mesh*)Models[94].Objects[0]; m->VxBuffer=(ID3D11Buffer*)84;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[94].Objects[1]; m->VxBuffer=(ID3D11Buffer*)85;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[95].Objects[0]; m->VxBuffer=(ID3D11Buffer*)86;m->TriCount=18360/3;}
 {auto m=(CphxModelObject_Mesh*)Models[28].Objects[0]; m->VxBuffer=(ID3D11Buffer*)87;m->TriCount=1200/3;}
 {auto m=(CphxModelObject_Mesh*)Models[28].Objects[1]; m->VxBuffer=(ID3D11Buffer*)88;m->TriCount=912/3;}
 {auto m=(CphxModelObject_Mesh*)Models[28].Objects[2]; m->VxBuffer=(ID3D11Buffer*)89;m->TriCount=696/3;}
 {auto m=(CphxModelObject_Mesh*)Models[28].Objects[3]; m->VxBuffer=(ID3D11Buffer*)90;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[0]; m->VxBuffer=(ID3D11Buffer*)91;m->TriCount=180/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[1]; m->VxBuffer=(ID3D11Buffer*)92;m->TriCount=2304/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[2]; m->VxBuffer=(ID3D11Buffer*)93;m->TriCount=2304/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[3]; m->VxBuffer=(ID3D11Buffer*)94;m->TriCount=9216/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[4]; m->VxBuffer=(ID3D11Buffer*)95;m->TriCount=36864/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[5]; m->VxBuffer=(ID3D11Buffer*)96;m->TriCount=180/3;}
 {auto m=(CphxModelObject_Mesh*)Models[29].Objects[6]; m->VxBuffer=(ID3D11Buffer*)97;m->TriCount=6912/3;}
 {auto m=(CphxModelObject_Mesh*)Models[37].Objects[0]; m->VxBuffer=(ID3D11Buffer*)98;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[10].Objects[0]; m->VxBuffer=(ID3D11Buffer*)99;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[38].Objects[0]; m->VxBuffer=(ID3D11Buffer*)100;m->TriCount=792/3;}
 {auto m=(CphxModelObject_Mesh*)Models[38].Objects[1]; m->VxBuffer=(ID3D11Buffer*)101;m->TriCount=792/3;}
 {auto m=(CphxModelObject_Mesh*)Models[40].Objects[0]; m->VxBuffer=(ID3D11Buffer*)102;m->TriCount=61440/3;}
 {auto m=(CphxModelObject_Mesh*)Models[58].Objects[0]; m->VxBuffer=(ID3D11Buffer*)103;m->TriCount=93696/3;}
 {auto m=(CphxModelObject_Mesh*)Models[58].Objects[3]; m->VxBuffer=(ID3D11Buffer*)104;m->TriCount=1056/3;}
 {auto m=(CphxModelObject_Mesh*)Models[39].Objects[0]; m->VxBuffer=(ID3D11Buffer*)105;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[91].Objects[0]; m->VxBuffer=(ID3D11Buffer*)106;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[32].Objects[0]; m->VxBuffer=(ID3D11Buffer*)107;m->TriCount=46080/3;}
 {auto m=(CphxModelObject_Mesh*)Models[55].Objects[0]; m->VxBuffer=(ID3D11Buffer*)108;m->TriCount=864/3;}
 {auto m=(CphxModelObject_Mesh*)Models[34].Objects[0]; m->VxBuffer=(ID3D11Buffer*)109;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[41].Objects[0]; m->VxBuffer=(ID3D11Buffer*)110;m->TriCount=672/3;}
 {auto m=(CphxModelObject_Mesh*)Models[93].Objects[0]; m->VxBuffer=(ID3D11Buffer*)111;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[92].Objects[2]; m->VxBuffer=(ID3D11Buffer*)112;m->TriCount=184320/3;}
 {auto m=(CphxModelObject_Mesh*)Models[92].Objects[4]; m->VxBuffer=(ID3D11Buffer*)113;m->TriCount=73728/3;}
 {auto m=(CphxModelObject_Mesh*)Models[92].Objects[0]; m->VxBuffer=(ID3D11Buffer*)114;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[7].Objects[2]; m->VxBuffer=(ID3D11Buffer*)115;m->TriCount=2592/3;}
 {auto m=(CphxModelObject_Mesh*)Models[8].Objects[2]; m->VxBuffer=(ID3D11Buffer*)116;m->TriCount=2592/3;}
 {auto m=(CphxModelObject_Mesh*)Models[56].Objects[10]; m->VxBuffer=(ID3D11Buffer*)117;m->TriCount=12108/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[17]; m->VxBuffer=(ID3D11Buffer*)118;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[5]; m->VxBuffer=(ID3D11Buffer*)119;m->TriCount=9240/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[6]; m->VxBuffer=(ID3D11Buffer*)120;m->TriCount=4632/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[7]; m->VxBuffer=(ID3D11Buffer*)121;m->TriCount=4632/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[8]; m->VxBuffer=(ID3D11Buffer*)122;m->TriCount=7332/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[9]; m->VxBuffer=(ID3D11Buffer*)123;m->TriCount=132/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[12]; m->VxBuffer=(ID3D11Buffer*)124;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[15]; m->VxBuffer=(ID3D11Buffer*)125;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[16]; m->VxBuffer=(ID3D11Buffer*)126;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[60].Objects[0]; m->VxBuffer=(ID3D11Buffer*)127;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[3]; m->VxBuffer=(ID3D11Buffer*)128;m->TriCount=4824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[1]; m->VxBuffer=(ID3D11Buffer*)129;m->TriCount=660/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[2]; m->VxBuffer=(ID3D11Buffer*)130;m->TriCount=13536/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[0]; m->VxBuffer=(ID3D11Buffer*)131;m->TriCount=32100/3;}
 {auto m=(CphxModelObject_Mesh*)Models[59].Objects[4]; m->VxBuffer=(ID3D11Buffer*)132;m->TriCount=32100/3;}
 {auto m=(CphxModelObject_Mesh*)Models[33].Objects[0]; m->VxBuffer=(ID3D11Buffer*)133;m->TriCount=576/3;}
 {auto m=(CphxModelObject_Mesh*)Models[66].Objects[0]; m->VxBuffer=(ID3D11Buffer*)134;m->TriCount=3840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[69].Objects[0]; m->VxBuffer=(ID3D11Buffer*)135;m->TriCount=960/3;}
 {auto m=(CphxModelObject_Mesh*)Models[80].Objects[1]; m->VxBuffer=(ID3D11Buffer*)136;m->TriCount=115200/3;}
 {auto m=(CphxModelObject_Mesh*)Models[79].Objects[0]; m->VxBuffer=(ID3D11Buffer*)137;m->TriCount=138240/3;}
 {auto m=(CphxModelObject_Mesh*)Models[48].Objects[0]; m->VxBuffer=(ID3D11Buffer*)138;m->TriCount=9216/3;}
 {auto m=(CphxModelObject_Mesh*)Models[47].Objects[0]; m->VxBuffer=(ID3D11Buffer*)139;m->TriCount=5760/3;}
 {auto m=(CphxModelObject_Mesh*)Models[90].Objects[2]; m->VxBuffer=(ID3D11Buffer*)140;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[44].Objects[2]; m->VxBuffer=(ID3D11Buffer*)141;m->TriCount=13824/3;}
 {auto m=(CphxModelObject_Mesh*)Models[45].Objects[0]; m->VxBuffer=(ID3D11Buffer*)142;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[87].Objects[0]; m->VxBuffer=(ID3D11Buffer*)143;m->TriCount=2400/3;}
 {auto m=(CphxModelObject_Mesh*)Models[76].Objects[0]; m->VxBuffer=(ID3D11Buffer*)144;m->TriCount=840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[76].Objects[1]; m->VxBuffer=(ID3D11Buffer*)145;m->TriCount=840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[46].Objects[0]; m->VxBuffer=(ID3D11Buffer*)146;m->TriCount=8256/3;}
 {auto m=(CphxModelObject_Mesh*)Models[75].Objects[2]; m->VxBuffer=(ID3D11Buffer*)147;m->TriCount=6144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[75].Objects[3]; m->VxBuffer=(ID3D11Buffer*)148;m->TriCount=6144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[65].Objects[2]; m->VxBuffer=(ID3D11Buffer*)149;m->TriCount=18432/3;}
 {auto m=(CphxModelObject_Mesh*)Models[65].Objects[3]; m->VxBuffer=(ID3D11Buffer*)150;m->TriCount=30600/3;}
 {auto m=(CphxModelObject_Mesh*)Models[54].Objects[0]; m->VxBuffer=(ID3D11Buffer*)151;m->TriCount=46080/3;}
 {auto m=(CphxModelObject_Mesh*)Models[54].Objects[1]; m->VxBuffer=(ID3D11Buffer*)152;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[54].Objects[2]; m->VxBuffer=(ID3D11Buffer*)153;m->TriCount=7344/3;}
 {auto m=(CphxModelObject_Mesh*)Models[54].Objects[3]; m->VxBuffer=(ID3D11Buffer*)154;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[52].Objects[0]; m->VxBuffer=(ID3D11Buffer*)155;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[67].Objects[2]; m->VxBuffer=(ID3D11Buffer*)156;m->TriCount=30600/3;}
 {auto m=(CphxModelObject_Mesh*)Models[68].Objects[0]; m->VxBuffer=(ID3D11Buffer*)157;m->TriCount=15360/3;}
 {auto m=(CphxModelObject_Mesh*)Models[71].Objects[0]; m->VxBuffer=(ID3D11Buffer*)158;m->TriCount=60/3;}
 {auto m=(CphxModelObject_Mesh*)Models[18].Objects[0]; m->VxBuffer=(ID3D11Buffer*)159;m->TriCount=1463352/3;}
 {auto m=(CphxModelObject_Mesh*)Models[18].Objects[1]; m->VxBuffer=(ID3D11Buffer*)160;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[19].Objects[2]; m->VxBuffer=(ID3D11Buffer*)161;m->TriCount=18/3;}
 {auto m=(CphxModelObject_Mesh*)Models[88].Objects[0]; m->VxBuffer=(ID3D11Buffer*)162;m->TriCount=556800/3;}
 {auto m=(CphxModelObject_Mesh*)Models[49].Objects[2]; m->VxBuffer=(ID3D11Buffer*)163;m->TriCount=25344/3;}
 {auto m=(CphxModelObject_Mesh*)Models[42].Objects[2]; m->VxBuffer=(ID3D11Buffer*)164;m->TriCount=8280/3;}
 {auto m=(CphxModelObject_Mesh*)Models[43].Objects[2]; m->VxBuffer=(ID3D11Buffer*)165;m->TriCount=8280/3;}
 {auto m=(CphxModelObject_Mesh*)Models[36].Objects[0]; m->VxBuffer=(ID3D11Buffer*)166;m->TriCount=15360/3;}
 {auto m=(CphxModelObject_Mesh*)Models[36].Objects[1]; m->VxBuffer=(ID3D11Buffer*)167;m->TriCount=1728/3;}
 {auto m=(CphxModelObject_Mesh*)Models[36].Objects[2]; m->VxBuffer=(ID3D11Buffer*)168;m->TriCount=7680/3;}
 {auto m=(CphxModelObject_Mesh*)Models[50].Objects[0]; m->VxBuffer=(ID3D11Buffer*)169;m->TriCount=1020/3;}
 {auto m=(CphxModelObject_Mesh*)Models[50].Objects[1]; m->VxBuffer=(ID3D11Buffer*)170;m->TriCount=11520/3;}
 {auto m=(CphxModelObject_Mesh*)Models[50].Objects[2]; m->VxBuffer=(ID3D11Buffer*)171;m->TriCount=1020/3;}
 {auto m=(CphxModelObject_Mesh*)Models[51].Objects[0]; m->VxBuffer=(ID3D11Buffer*)172;m->TriCount=2304/3;}
 {auto m=(CphxModelObject_Mesh*)Models[3].Objects[0]; m->VxBuffer=(ID3D11Buffer*)173;m->TriCount=3840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[53].Objects[0]; m->VxBuffer=(ID3D11Buffer*)174;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[84].Objects[0]; m->VxBuffer=(ID3D11Buffer*)175;m->TriCount=240/3;}
 {auto m=(CphxModelObject_Mesh*)Models[83].Objects[0]; m->VxBuffer=(ID3D11Buffer*)176;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[84].Objects[1]; m->VxBuffer=(ID3D11Buffer*)177;m->TriCount=864/3;}
 {auto m=(CphxModelObject_Mesh*)Models[86].Objects[0]; m->VxBuffer=(ID3D11Buffer*)178;m->TriCount=126720/3;}
 {auto m=(CphxModelObject_Mesh*)Models[85].Objects[0]; m->VxBuffer=(ID3D11Buffer*)179;m->TriCount=92160/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[0]; m->VxBuffer=(ID3D11Buffer*)180;m->TriCount=180/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[3]; m->VxBuffer=(ID3D11Buffer*)181;m->TriCount=9216/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[4]; m->VxBuffer=(ID3D11Buffer*)182;m->TriCount=384/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[5]; m->VxBuffer=(ID3D11Buffer*)183;m->TriCount=384/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[6]; m->VxBuffer=(ID3D11Buffer*)184;m->TriCount=3840/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[7]; m->VxBuffer=(ID3D11Buffer*)185;m->TriCount=1560/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[8]; m->VxBuffer=(ID3D11Buffer*)186;m->TriCount=144/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[9]; m->VxBuffer=(ID3D11Buffer*)187;m->TriCount=240/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[10]; m->VxBuffer=(ID3D11Buffer*)188;m->TriCount=84/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[11]; m->VxBuffer=(ID3D11Buffer*)189;m->TriCount=36/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[1]; m->VxBuffer=(ID3D11Buffer*)190;m->TriCount=384/3;}
 {auto m=(CphxModelObject_Mesh*)Models[27].Objects[2]; m->VxBuffer=(ID3D11Buffer*)191;m->TriCount=2304/3;}
 {auto m=(CphxModelObject_Mesh*)Models[11].Objects[2]; m->VxBuffer=(ID3D11Buffer*)192;m->TriCount=1530/3;}
 {auto m=(CphxModelObject_Mesh*)Models[11].Objects[3]; m->VxBuffer=(ID3D11Buffer*)193;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[57].Objects[0]; m->VxBuffer=(ID3D11Buffer*)194;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[57].Objects[1]; m->VxBuffer=(ID3D11Buffer*)195;m->TriCount=6/3;}
 {auto m=(CphxModelObject_Mesh*)Models[96].Objects[0]; m->VxBuffer=(ID3D11Buffer*)196;m->TriCount=1728/3;}
 {auto m=(CphxModelObject_Mesh*)Models[96].Objects[1]; m->VxBuffer=(ID3D11Buffer*)197;m->TriCount=1728/3;}
section(2);

// Phoenix/Project.cpp
  Count = readbyte( Stream_Main ); 
  Scenes = new CphxScene[ Count ];
  for ( int x = 0; x < Count; x++ )
  {
    DEBUGLOG( "----Loading Scene %d/%d", x, Count );
    Scenes[ x ].LayerCount = RenderLayerCount;
    Scenes[ x ].RenderLayers = new CphxRenderLayer*[ RenderLayerCount ];
    for ( int y = 0; y < RenderLayerCount; y++ )
    {
      CphxRenderLayer *r = new CphxRenderLayer;
      Scenes[ x ].RenderLayers[ y ] = r;
      r->Descriptor = &RenderLayers[ y ];
    }
    unsigned char objectcount = readbyte( Stream_Main );
    unsigned char clipcount = readbyte( Stream_Main );
    Scenes[ x ].Objects = new CphxObject*[ objectcount ];
    Scenes[ x ].ObjectCount = objectcount;
    for ( int y = 0; y < objectcount; y++ )
    {
      DEBUGLOG( "Loading Object %d/%d", y, objectcount );
      CphxObject *o;
#ifdef PHX_OBJ_MODEL
      CphxObject_Model *m;
#endif
#ifdef PHX_OBJ_SUBSCENE
      CphxObject_SubScene *s;
#endif
#ifdef PHX_OBJ_EMITTERCPU
      CphxObject_ParticleEmitter_CPU *p;
#endif
#ifdef PHX_OBJ_PARTICLEGRAVITY
      CphxObject_ParticleGravity *g;
#endif
#ifdef PHX_OBJ_PARTICLEVORTEX
      CphxObject_ParticleVortex* v;
#endif
#ifdef PHX_OBJ_PARTICLEDRAG
      CphxObject_ParticleDrag *d;
#endif
#ifdef PHX_OBJ_PARTICLETURBULENCE
      CphxObject_ParticleTurbulence *t;
#endif
      o = new CphxObject;
      o->TargetID = -1;
      PHXOBJECT primitive = (PHXOBJECT)readbyte( Stream_Main );
      int parentid = readbyte( Stream_Main );
      switch ( primitive )
      {
      case Object_Model:
        DEBUGLOG( "Object is a model." );
#ifdef PHX_OBJ_MODEL
        o = m = new CphxObject_Model;
        o->TargetID = -1;
        m->Model = &Models[ readbyte( Stream_Main ) ];
#endif
        break;
      case Object_Light:
      {
        DEBUGLOG( "Object is a light." );
        bool pointlight = ( readbyte( Stream_Main ) ) != 0;
        if ( pointlight )
        {
          o->SplineResults[ Spline_Position_w ] = 1;
          o->TargetID = (char)( readbyte( Stream_Main ) ); 
        }
      }
      break;
      case Object_CamEye:
        DEBUGLOG( "Object is a camera." );
        o->TargetID = (unsigned char)readbyte( Stream_Main ); 
        break;
#ifdef PHX_OBJ_SUBSCENE
      case Object_SubScene:
        DEBUGLOG( "Object is a subscene." );
        o = s = new CphxObject_SubScene;
        break;
#endif
#ifdef PHX_OBJ_EMITTERCPU
      case Object_ParticleEmitterCPU:
      {
        DEBUGLOG( "Object is a particle emitter (cpu)." );
        o = p = new CphxObject_ParticleEmitter_CPU;
        unsigned char flags = readbyte( Stream_Main );
        p->Aging = flags & 1;
        p->RandRotate = ( flags >> 1 ) & 1;
        p->TwoDirRotate = ( flags >> 2 ) & 1;
        p->RotateToDirection = ( flags >> 3 ) & 1;
#ifdef PHX_HAS_PARTICLE_SORTING
        p->Sort = ( flags >> 4 ) & 1;
#endif
        p->BufferSize = readbyte( Stream_Main );
        p->EmitterType = readbyte( Stream_Main );
        p->InnerRadius = readbyte( Stream_Main );
        p->StartCount = readbyte( Stream_Main );
        p->RandSeed = readbyte( Stream_Main );
        o->TargetID = (char)readbyte( Stream_Main ); 
        char emittedobj = readbyte( Stream_Main );
        if ( emittedobj != -1 )
        {
#ifdef PHX_HAS_SUBSCENE_PARTICLES
          if ( ( flags >> 5 ) & 1 )
            p->SceneToEmit = &Scenes[ emittedobj ];
          else
#endif
#ifdef PHX_HAS_MESH_PARTICLES
            p->ObjectToEmit = &Models[ emittedobj ];
#endif
        }
#ifdef PHX_HAS_STANDARD_PARTICLES
        if ( emittedobj == -1 )
        {
          DEBUGLOG( "Importing material parameters." );
          ImportVariableMaterialData( this, p->Material, p->MaterialState );
        }
#endif
        DEBUGLOG( "Initializing particle buffers for %d particles.", 1 << p->BufferSize );
        p->Particles = new PHXPARTICLE[ 1 << p->BufferSize ];
        p->DistanceBuffer = new PHXPARTICLEDISTANCE[ 1 << p->BufferSize ];
      }
      break;
#endif 
#ifdef PHX_OBJ_PARTICLEGRAVITY
      case Object_ParticleGravity:
        o = g = new CphxObject_ParticleGravity;
        g->AreaType = readbyte( Stream_Main );
        g->Directional = readbyte( Stream_Main ) != 0;
        break;
#endif
#ifdef PHX_OBJ_PARTICLEDRAG
      case Object_ParticleDrag:
        o = d = new CphxObject_ParticleDrag;
        d->AreaType = readbyte( Stream_Main );
        break;
#endif
#ifdef PHX_OBJ_PARTICLETURBULENCE
      case Object_ParticleTurbulence:
        o = t = new CphxObject_ParticleTurbulence;
        t->AreaType = readbyte( Stream_Main );
        t->RandSeed = 0;
        t->calculatedKernelSeed = 1; 
        t->InitKernel();
        break;
#endif
#ifdef PHX_OBJ_LOGICOBJECT
      case Object_LogicObject:
        o->camCenterX = readbyte( Stream_Main );
        o->camCenterY = readbyte( Stream_Main );
        break;
#endif
#ifdef PHX_OBJ_PARTICLEVORTEX
      case Object_ParticleVortex:
        o = v = new CphxObject_ParticleVortex;
        v->AreaType = readbyte( Stream_Main );
        break;
#endif
      default:
        DEBUGLOG( "Object is a dummy." );
        break;
      }
      o->Scene = &Scenes[ x ];
      o->ObjectType = primitive;
      o->minimportParentID = parentid;
      Scenes[ x ].Objects[ y ] = o;
      o->Clips = new CphxObjectClip*[ clipcount ];
      for ( int z = 0; z < clipcount; z++ )
      {
        o->Clips[ z ] = new CphxObjectClip;
#ifdef PHX_OBJ_SUBSCENE
        if ( primitive == Object_SubScene )
          s->Clips[ z ]->SubSceneTarget = &Scenes[ (unsigned char)readbyte( Stream_Main ) ];
#endif
#ifdef PHX_OBJ_PARTICLETURBULENCE
        if ( primitive == Object_ParticleTurbulence )
        {
          t->Clips[ z ]->RandSeed = (unsigned char)readbyte( Stream_Main );
          t->Clips[ z ]->TurbulenceFrequency = (unsigned char)readbyte( Stream_Main );
        }
#endif
      }
      DEBUGLOG( "Loading Clip Data" );
      for ( int z = 0; z < clipcount; z++ )
      {
        o->Clips[ z ]->SplineCount = readbyte( Stream_Main );
        o->Clips[ z ]->Splines = new CphxClipSpline*[ o->Clips[ z ]->SplineCount ];
        o->Clips[ z ]->MaterialSplines = new CphxMaterialSplineBatch;
        for ( int i = 0; i < o->Clips[ z ]->SplineCount; i++ )
        {
          o->Clips[ z ]->Splines[ i ] = new CphxClipSpline;
          ImportClipSpline( o->Clips[ z ]->Splines[ i ] );
        }
#ifdef PHX_OBJ_MODEL
        if ( primitive == Object_Model )
        {	
          ImportMaterialSplineBatch( m->Model, o->Clips[ z ], z );
        }
#endif
        if ( primitive == Object_ParticleEmitterCPU )
        {
#ifdef PHX_HAS_STANDARD_PARTICLES
#if defined PHX_HAS_MESH_PARTICLES || defined PHX_HAS_SUBSCENE_PARTICLES
          if (
#ifdef PHX_HAS_MESH_PARTICLES
            !p->ObjectToEmit
#endif
#ifdef PHX_HAS_SUBSCENE_PARTICLES
#ifdef PHX_HAS_MESH_PARTICLES
            &&
#endif
            !p->SceneToEmit
#endif
            )
#endif
            for ( int i = 0; i < p->Material->TechCount; i++ )
              ImportTechSplineBatch( p->Material->Techniques[ i ], NULL, o->Clips[ z ]->MaterialSplines, z );
#endif
#ifdef PHX_HAS_MESH_PARTICLES
          if ( p->ObjectToEmit )
            ImportMaterialSplineBatch( p->ObjectToEmit, o->Clips[ z ], z );
#endif
        }
      }
#ifdef PHX_HAS_STANDARD_PARTICLES
      if ( primitive == Object_ParticleEmitterCPU )
      {
        DEBUGLOG( "Updating Spline Texture Data" );
        p->UpdateSplineTexture();
        DEBUGLOG( "Spline Texture Data Updated." );
      }
#endif
    }
    DEBUGLOG( "Apply Object Hierarchy" );
    for ( int y = 0; y < objectcount; y++ )
    {
      if ( Scenes[ x ].Objects[ y ]->minimportParentID != 0xff )
      {
        CphxObject *prnt = Scenes[ x ].Objects[ Scenes[ x ].Objects[ y ]->minimportParentID ];
        Scenes[ x ].Objects[ y ]->Parent = prnt;
        Scenes[ x ].Objects[ y ]->Scene = &Scenes[ x ];
        CphxObject **c = new CphxObject*[ prnt->ChildCount + 1 ];
        memcpy( c, prnt->Children, prnt->ChildCount * sizeof( CphxObject* ) );
        c[ prnt->ChildCount ] = Scenes[ x ].Objects[ y ];
        prnt->ChildCount++;
        prnt->Children = c;
      }
      if ( Scenes[ x ].Objects[ y ]->TargetID >= 0 )
        Scenes[ x ].Objects[ y ]->Target = Scenes[ x ].Objects[ Scenes[ x ].Objects[ y ]->TargetID ];
    }
    Scenes[ x ].UpdateSceneGraph( 0, 0 );
#ifdef PHX_OBJ_EMITTERCPU
    for ( int y = 0; y < objectcount; y++ )
    {
      if ( Scenes[ x ].Objects[ y ]->ObjectType == Object_ParticleEmitterCPU )
      {
        DEBUGLOG( "Reseting Particles for Scene %d Object %d", x, y );
        ( (CphxObject_ParticleEmitter_CPU*)Scenes[ x ].Objects[ y ] )->ResetParticles();
        DEBUGLOG( "Reset done" );
      }
    }
#endif
  }
  DEBUGLOG( "Loading Timeline" );
  Timeline.EventCount = readshort( Stream_Main ); 
  Timeline.Events = new CphxEvent*[ Timeline.EventCount ];
  for ( int x = 0; x < Timeline.EventCount; x++ )
  {
    PHXEVENTTYPE type = (PHXEVENTTYPE)( readbyte( Stream_EventType ) );
    int StartFrame = readshort( Stream_EventPosition );
    int EndFrame = readshort( Stream_EventPosition );
    CphxSpline_float16 *time = 0;
    if ( ( type >> 7 ) != 0 )
      ImportSpline( time = new CphxSpline_float16() );
    CphxEvent *e;
    switch ( type & 0x7f )
    {
#ifdef PHX_EVENT_ENDDEMO
    case EVENT_ENDDEMO:
      e = new CphxEvent_EndDemo;
      break;
#endif
#ifdef PHX_EVENT_RENDERSCENE
    case EVENT_RENDERSCENE:
    {
      CphxEvent_RenderScene *rs = new CphxEvent_RenderScene;
      e = rs;
      rs->Scene = &Scenes[ readbyte( Stream_Main ) ];
      char camID = readbyte( Stream_Main );
      rs->Camera = camID == -1 ? NULL : rs->Scene->Objects[ camID ];
      rs->Clip = readbyte( Stream_Main );
      rs->ClearColor = ( ( datastreams[ Stream_Main ][ 0 ] ) >> 1 ) != 0;
      rs->ClearZ = ( readbyte( Stream_Main ) ) & 0x1;
    }
    break;
#endif
#ifdef PHX_EVENT_PARTICLECALC
    case EVENT_PARTICLECALC:
    {
      CphxEvent_ParticleCalc *pc = new CphxEvent_ParticleCalc;
      e = pc;
      pc->Scene = &Scenes[ readbyte( Stream_Main ) ];
      pc->Clip = readbyte( Stream_Main );
    }
    break;
#endif
#ifdef PHX_EVENT_SHADERTOY
    case EVENT_SHADERTOY:
    {
      CphxEvent_Shadertoy *st = new CphxEvent_Shadertoy;
      e = st;
      st->Tech = &Techniques[ readbyte( Stream_Main ) ];
      st->MaterialSplines = new CphxMaterialSplineBatch;
      st->MaterialState = new CphxMaterialPassConstantState*[ st->Tech->PassCount ];
      for ( int z = 0; z < st->Tech->PassCount; z++ )
        st->MaterialState[ z ] = new CphxMaterialPassConstantState;
      int passid = 0;
      ImportTechniqueData( this, st->Tech, passid, st->MaterialState );
      ImportTechSplineBatch( st->Tech, NULL, st->MaterialSplines, 0 );
    }
    break;
#endif
#ifdef PHX_EVENT_CAMSHAKE
    case EVENT_CAMERASHAKE:
    {
      CphxEvent_CameraShake *st = new CphxEvent_CameraShake;
      e = st;
      st->ShakesPerSec = readbyte( Stream_Main );
      ImportSpline( st->EyeIntensity = new CphxSpline_float16() );
      ImportSpline( st->TargetIntensity = new CphxSpline_float16() );
    }
    break;
#endif
#ifdef PHX_EVENT_CAMOVERRIDE
    case EVENT_CAMERAOVERRIDE:
    {
      CphxEvent_CameraOverride* pc = new CphxEvent_CameraOverride;
      e = pc;
      pc->Scene = &Scenes[ readbyte( Stream_Main ) ];
      pc->Camera = pc->Scene->Objects[ readbyte( Stream_Main ) ];
      pc->Clip = readbyte( Stream_Main );
    }
    break;
#endif
    }
    Timeline.Events[ x ] = e;
    e->StartFrame = StartFrame;
    e->EndFrame = EndFrame;
    e->Time = time;
  }
  DEBUGLOG( "Project Load Finished" );
}
void ImportMaterialParams( CphxProject *proj, CphxMaterialParameterBatch &Params )
{
  Params.ParamCount = readbyte( Stream_Main );
  Params.Parameters = new CphxMaterialParameter*[ Params.ParamCount ];
  for ( int x = 0; x < Params.ParamCount; x++ )
  {
    CphxMaterialParameter *p = new CphxMaterialParameter;
    Params.Parameters[ x ] = p;
    p->Scope = (MATERIALPARAMSCOPE)( readbyte( Stream_Main ) );
    p->Type = (MATERIALPARAMTYPE)( readbyte( Stream_Main ) );
    if ( p->Scope == PARAM_CONSTANT ) 
      ImportMaterialParamValue( proj, p );
  }
}
void ImportMaterialParamValue( CphxProject *proj, CphxMaterialParameter *Param )
{
  switch ( Param->Type )
  {
  case PARAM_FLOAT:
    Param->Value.Float = ( readbyte( Stream_MaterialParam ) ) / 255.0f;
    break;
  case PARAM_COLOR:
    for ( int x = 0; x < 4; x++ )
      Param->Value.Color[ x ] = ( readbyte( Stream_MaterialParam ) ) / 255.0f;
    break;
  case PARAM_TEXTURE0:
  case PARAM_TEXTURE1:
  case PARAM_TEXTURE2:
  case PARAM_TEXTURE3:
  case PARAM_TEXTURE4:
  case PARAM_TEXTURE5:
  case PARAM_TEXTURE6:
  case PARAM_TEXTURE7:
  {
    int textureop = readshort( Stream_TextureOperatorReference );
    Param->Value.TextureView = NULL; 
    if ( textureop == 0xffff ) break;
    if ( textureop & 0x8000 )

 Param->Value.TextureView=(ID3D11ShaderResourceView*)-1;
 else Param->Value.TextureView=(ID3D11ShaderResourceView*)(textureop+1);

// Phoenix/Project.cpp
    break;
  }
  case PARAM_RENDERTARGET:
  {
    int textureop = readshort( Stream_TextureOperatorReference );
    Param->Value.RenderTarget = NULL; 
    if ( textureop == 0xffff ) break;
    break;
  }
  default:
    Param->Value.ZMode = readbyte( Stream_MaterialParam );
  case PARAM_DEPTHTEXTURE7:
  case PARAM_LTC1:
  case PARAM_LTC2:
#ifdef PHX_VOLUMETRIC_RENDERTARGETS
  case PARAM_3DTEXTURE6:
#endif
    break;
  }
}
void ImportTechniqueData( CphxProject* proj, CphxMaterialTechnique* t, int& passid, CphxMaterialPassConstantState** state )
{
  for ( int y = 0; y < t->Parameters.ParamCount; y++ )
    if ( t->Parameters.Parameters[ y ]->Scope == PARAM_VARIABLE )
      ImportMaterialParamValue( proj, t->Parameters.Parameters[ y ] );
  for ( int y = 0; y < t->PassCount; y++ )
  {
    CphxMaterialRenderPass* p = t->RenderPasses[ y ];
    for ( int z = 0; z < p->Parameters.ParamCount; z++ )
      if ( p->Parameters.Parameters[ z ]->Scope == PARAM_VARIABLE )
        ImportMaterialParamValue( proj, p->Parameters.Parameters[ z ] );
    BuildPassState( t, p, state[ passid++ ] );
  }
}
void ImportVariableMaterialData( CphxProject *proj, CphxMaterial *&mat, CphxMaterialPassConstantState **&state )
{
  mat = &( proj->Materials[ readbyte( Stream_MaterialID ) ] );
  state = new CphxMaterialPassConstantState*[ mat->PassCount ];
  for ( int z = 0; z < mat->PassCount; z++ )
    state[ z ] = new CphxMaterialPassConstantState;
  int passid = 0;
  for ( int x = 0; x < mat->TechCount; x++ )
    ImportTechniqueData( proj, mat->Techniques[ x ], passid, state );
}
void ImportClipSpline( CphxClipSpline *Spline )
{
  Spline->Type = (PHXSPLINETYPE)( readbyte( Stream_Main ) );
  CphxSpline *s;
  if ( Spline->Type == Spline_Rotation )
    s = new CphxSpline_Quaternion16;
  else
    s = new CphxSpline_float16;
  Spline->Spline = s;
  ImportSpline( s );
}
void ImportSpline( CphxSpline *Spline ) 
{
  unsigned char c = readbyte( Stream_SplineDescriptors );
  DEFAULTSPLINETYPE d = (DEFAULTSPLINETYPE)( c & 0x03 );
  if ( d != DEFAULTSPLINE_NOT_DEFAULT )
  {
    if ( d == DEFAULTSPLINE_ZERO )
      Spline->Value[ 3 ] = 1; 
    if ( d == DEFAULTSPLINE_ONE )
      Spline->Value[ 0 ] = 1; 
    if ( d == DEFAULTSPLINE_CONSTANTVALUE )
      for ( int x = 0; x < Spline->GetKeyFloatCount(); x++ )
        Spline->Value[ x ] = readfloat( Stream_SplineKeyValues );
    return;
  }
  Spline->Loop = ( c & ( 1 << 4 ) ) != 0;
  Spline->Interpolation = (SPLINEINTERPOLATION)( ( c >> 2 ) & 0x03 );
#if defined SPLINE_WAVEFORM_SIN || defined SPLINE_WAVEFORM_SQUARE || defined SPLINE_WAVEFORM_TRIANGLE || defined SPLINE_WAVEFORM_SAWTOOTH || defined SPLINE_WAVEFORM_NOISE
  Spline->Waveform = (SPLINEWAVEFORM)( ( c >> 5 ) & 0x07 );
  if ( Spline->Waveform != WAVEFORM_NONE )
  {
    Spline->MultiplicativeWaveform = ( readbyte( Stream_SplineDescriptors ) ) != 0;
    *(unsigned int*)&Spline->WaveformAmplitude = readdword( Stream_SplineDescriptors ); 
    if ( Spline->Waveform == WAVEFORM_NOISE )
      Spline->RandSeed = readbyte( Stream_SplineDescriptors );
  }
#endif
  Spline->KeyCount = readbyte( Stream_SplineKeyCounts );
#ifdef SPLINE_HASZEROKEYEXPORT
  if ( !Spline->KeyCount )
  {
    for ( int x = 0; x < Spline->GetKeyFloatCount(); x++ )
      Spline->Value[ x ] = readfloat( Stream_SplineKeyValues );
    return;
  }
#endif
  Spline->Keys = new CphxSplineKey*[ Spline->KeyCount ];
  for ( int x = 0; x < Spline->KeyCount; x++ )
  {
    Spline->Keys[ x ] = new CphxSplineKey;
    Spline->Keys[ x ]->t = readbyte( Stream_SplineKeyTimes );
    for ( int y = 0; y < Spline->GetKeyFloatCount(); y++ )
      Spline->Keys[ x ]->Value[ y ] = readfloat( Stream_SplineKeyValues );
    if ( Spline->Interpolation == INTERPOLATION_BEZIER )
    {
      *(unsigned short*)Spline->Keys[ x ]->controlpositions = readshort( Stream_SplineKeyTimes );
      *(unsigned int*)Spline->Keys[ x ]->controlvalues = readdword( Stream_SplineKeyValues );
    }
  }
  Spline->CalculateValue( 0 ); 
}
void applyState(CphxMaterialParameterBatch&Params,CphxMaterialPassConstantState*pass)

// Phoenix/Project.cpp
{
  for ( int x = 0; x < Params.ParamCount; x++ )
  {
    MATERIALVALUE &v = Params.Parameters[ x ]->Value;
    switch ( Params.Parameters[ x ]->Type )
    {
    case PARAM_FLOAT:
      if ( Params.Parameters[ x ]->Scope != PARAM_ANIMATED )
        pass->ConstantData[ pass->ConstantDataSize++ ] = v.Float;
      break;
    case PARAM_COLOR:
      if ( Params.Parameters[ x ]->Scope != PARAM_ANIMATED )
        for ( int y = 0; y < 4; y++ )
          pass->ConstantData[ pass->ConstantDataSize++ ] = v.Color[ y ];
      break;
    case PARAM_TEXTURE0:
    case PARAM_TEXTURE1:
    case PARAM_TEXTURE2:
    case PARAM_TEXTURE3:
    case PARAM_TEXTURE4:
    case PARAM_TEXTURE5:
    case PARAM_TEXTURE6:
    case PARAM_TEXTURE7:
      pass->Textures[ Params.Parameters[ x ]->Type - PARAM_TEXTURE0 ] = v.TextureView;
      break;
    case PARAM_BLENDMODE0: pass->blendCode=v.BlendMode;break;
    case PARAM_RENDERPRIORITY:
      pass->RenderPriority = v.RenderPriority;
      break;
    default:
      break;
    }
  }
}

void BuildPassState(CphxMaterialTechnique*Tech,CphxMaterialRenderPass*Pass,CphxMaterialPassConstantState*p){
 applyState(Tech->Parameters,p);applyState(Pass->Parameters,p);p->ConstantDataSize*=4;
}

// Phoenix/Project.cpp
void ImportMaterialSplineBatch( CphxModel *m, CphxObjectClip *clip, int ClipID )
{
  for ( int x = 0; x < m->Objects.NumItems(); x++ )
  {
    CphxModelObject *o = m->Objects[ x ];
    if ( o->Primitive == Mesh_Clone ) continue;
    CphxMaterial *mat = ( (CphxModelObject_Mesh*)o )->Material;
    if ( mat )
      for ( int y = 0; y < mat->TechCount; y++ )
        ImportTechSplineBatch( mat->Techniques[ y ], o, clip->MaterialSplines, ClipID );
  }
}
void ImportTechSplineBatch( CphxMaterialTechnique *t, void *group, CphxMaterialSplineBatch *batch, int ClipID )
{
  ImportMaterialParamSplineBatch( &t->Parameters, group, batch, ClipID );
  for ( int x = 0; x < t->PassCount; x++ )
    ImportMaterialParamSplineBatch( &t->RenderPasses[ x ]->Parameters, group, batch, ClipID );
}
void ImportMaterialParamSplineBatch( CphxMaterialParameterBatch *b, void *group, CphxMaterialSplineBatch *batch, int ClipID )
{
  for ( int x = 0; x < b->ParamCount; x++ )
  {
    CphxMaterialParameter *p = b->Parameters[ x ];
    if ( p->Scope == PARAM_ANIMATED )
    {
      if ( p->Type == PARAM_FLOAT || p->Type == PARAM_COLOR || ( p->Type == PARAM_PARTICLELIFEFLOAT && !ClipID ) )
      {
        CphxMaterialSpline *s = new CphxMaterialSpline();
        s->GroupingData = group;
        s->Target = p;
        for ( int y = 0; y < 4; y++ )
          s->Splines[ y ] = new CphxSpline_float16;
        ImportSpline( s->Splines[ 0 ] );
        if ( p->Type == PARAM_COLOR )
          for ( int y = 1; y < 4; y++ )
            ImportSpline( s->Splines[ y ] );
        CphxMaterialSpline **sp = new CphxMaterialSpline *[ batch->SplineCount + 1 ];
        for ( int y = 0; y < batch->SplineCount; y++ )
          sp[ y ] = batch->Splines[ y ];
        sp[ batch->SplineCount ] = s;
        batch->Splines = sp;
        batch->SplineCount++;
      }
    }
  }
}

#include "meshhost.hpp"

// Phoenix/Mesh.cpp
static const float vecdata[] = { 0, 0, 0, 1, 0, 0, 0 };
#define nullvector3 (*(D3DXVECTOR3*)vecdata)
#define nullvector2 (*(D3DXVECTOR2*)vecdata)
#define unitquaternion (*(D3DXQUATERNION*)vecdata)
#define zvector (*(D3DXVECTOR3*)(vecdata+1))
#define yvector (*(D3DXVECTOR3*)(vecdata+2))
#define xvector4 (*(D3DXVECTOR4*)(vecdata+3))
void D3DXVec3Transform3( D3DXVECTOR3 *out, D3DXVECTOR3 *in, D3DXMATRIX *m )
{
  D3DXVECTOR4 v;
  D3DXVec3Transform( &v, in, m );
  *out = *(D3DXVECTOR3*)&v;
}
CphxVertex::CphxVertex()
{
  for ( int x = 0; x < 4; x++ ) Color[ x ] = 0;
  ColorCount = 0;
  StoredPosition = Normal = Position = Position2 = nullvector3;
}
CphxVertex::CphxVertex( const CphxVertex &v )
{
  *this = v;
}
CphxVertex CphxVertex::operator+( const CphxVertex &e )
{
  CphxVertex r;
  r.Position = Position + e.Position;
  r.Position2 = Position2 + e.Position2;
  for ( int x = 0; x < 4; x++ )
    r.Color[ x ] = Color[ x ] + e.Color[ x ];
  return r;
}
CphxVertex CphxVertex::operator/( const float &v )
{
  CphxVertex r;
  r.Position = Position / v;
  r.Position2 = Position2 / v;
  for ( int x = 0; x < 4; x++ )
    r.Color[ x ] = Color[ x ] / v;
  return r;
}
void CphxVertex::operator=( const CphxVertex &v )
{
  Position = v.Position;
  Position2 = v.Position2;
  for ( int x = 0; x < 4; x++ )
    Color[ x ] = v.Color[ x ];
  EdgeIDs = v.EdgeIDs;
  ColorCount = v.ColorCount;
  StoredPosition = v.StoredPosition;
  Normal = v.Normal;
}
__inline int CphxEdge::GetOtherPoly( int p )
{
  return PolyIDs[ 0 ] == p ? PolyIDs[ 1 ] : PolyIDs[ 0 ];
}
void CphxPolygon::AddToVertexNormal( int VertexID, D3DXVECTOR3 &N )
{
  for ( int x = 0; x < VertexCount; x++ )
    if ( VertexIDs[ x ] == VertexID )
      Normals[ x ] += N;
}
void CphxMesh::AddVertex( const float *v )
{
  CphxVertex vx;
  vx.Position = *(D3DXVECTOR3*)v;
  vx.Position2 = *(D3DXVECTOR3*)v;
  Vertices.Add( vx );
}
void CphxMesh::AddVertex( const float x, const float y, const float z )
{
  float f[ 3 ] = { x, y, z };
  AddVertex( f );
}
void CphxMesh::AddPolygon( int a, int b, int c )
{
  AddPolygon( a, b, c, c, nullvector2, nullvector2, nullvector2, nullvector2 );
}
void CphxMesh::AddPolygon( int a, int b, int c, int d )
{
  AddPolygon( a, b, c, d, nullvector2, nullvector2, nullvector2, nullvector2 );
}
void CphxMesh::AddPolygon( int a, int b, int c, int d, const float *i, const float *j, const float *k, const float *l )
{
  CphxPolygon p;
  p.TouchedByNormalCalculator = false;
  p.VertexCount = c == d ? 3 : 4; 
  p.VertexIDs[ 0 ] = a;
  p.VertexIDs[ 1 ] = b;
  p.VertexIDs[ 2 ] = c;
  p.VertexIDs[ 3 ] = d;
  for ( int x = 0; x < 4; x++ )
  {
    p.Texcoords[ 0 ][ x ] = i;
    p.Texcoords[ 1 ][ x ] = j;
    p.Texcoords[ 2 ][ x ] = k;
    p.Texcoords[ 3 ][ x ] = l;
  }
  Polygons.Add( p );
}
int _cdecl EdgeSorter( const void *e1, const void *e2 )
{
  CphxEdgeSortStruct *a = (CphxEdgeSortStruct*)e1;
  CphxEdgeSortStruct *b = (CphxEdgeSortStruct*)e2;
  if ( a->Vx1 != b->Vx1 ) return a->Vx1 - b->Vx1;
  return a->Vx2 - b->Vx2;
}
void CphxMesh::RebuildEdgeList( bool BuildVertexEdgeList )
{
  Edges.FlushFast();
  for ( int x = 0; x < Vertices.NumItems(); x++ )
    Vertices[ x ].EdgeIDs.FlushFast();
  int EdgeCount = 0;
  for ( int x = 0; x < Polygons.NumItems(); x++ )
    EdgeCount += Polygons[ x ].VertexCount;
  CphxEdgeSortStruct *SortArray = new CphxEdgeSortStruct[ EdgeCount ];
  int Position = 0;
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      int v1 = p->VertexIDs[ y ];
      int v2 = p->VertexIDs[ ( y + 1 ) % p->VertexCount ];
      SortArray[ Position ].Vx1 = min( v1, v2 );
      SortArray[ Position ].Vx2 = max( v1, v2 );
      SortArray[ Position ].SourcePoly = x;
      SortArray[ Position ].SourceVertex = y;
      Position++;
    }
  }
  qsort( SortArray, EdgeCount, sizeof( CphxEdgeSortStruct ), EdgeSorter );
  int LastVx1 = -1;
  int LastVx2 = -1;
  for ( int x = 0; x < EdgeCount; x++ )
  {
    CphxEdgeSortStruct *s = SortArray + x;
    if ( s->Vx1 == LastVx1 && s->Vx2 == LastVx2 )
    {
      Edges[ Edges.NumItems() - 1 ].PolyIDs[ 1 ] = s->SourcePoly;
      Polygons[ s->SourcePoly ].EdgeIDs[ s->SourceVertex ] = Edges.NumItems() - 1;
      continue;
    }
    CphxEdge e;
    LastVx1 = e.VertexIDs[ 0 ] = s->Vx1;
    LastVx2 = e.VertexIDs[ 1 ] = s->Vx2;
    e.PolyIDs[ 0 ] = s->SourcePoly;
    e.PolyIDs[ 1 ] = -1;
    e.NewVertexIDs[ 0 ][ 0 ] = e.NewVertexIDs[ 0 ][ 1 ] = e.NewVertexIDs[ 1 ][ 0 ] = e.NewVertexIDs[ 1 ][ 1 ] = -1;
    Polygons[ s->SourcePoly ].EdgeIDs[ s->SourceVertex ] = Edges.NumItems();
    Edges.Add( e );
  }
  delete[] SortArray;
  if ( BuildVertexEdgeList )
    for ( int x = 0; x < Edges.NumItems(); x++ )
    {
      Vertices[ Edges[ x ].VertexIDs[ 0 ] ].EdgeIDs.Add( x );
      Vertices[ Edges[ x ].VertexIDs[ 1 ] ].EdgeIDs.Add( x );
    }
}
D3DXVECTOR3 CphxMesh::CalculatePolyNormal( int pl )
{
  D3DXVECTOR3 Normal = nullvector3;
  CphxPolygon *p = &Polygons[ pl ];
  if ( p->VertexCount < 3 ) return Normal;
  for ( int x = 0; x < p->VertexCount; x++ )
  {
    D3DXVECTOR3 &_a = Vertices[ p->VertexIDs[ ( x + 1 ) % p->VertexCount ] ].Position;
    D3DXVECTOR3 &_b = Vertices[ p->VertexIDs[ x ] ].Position;
    D3DXVECTOR3 &_c = Vertices[ p->VertexIDs[ ( x + 2 ) % p->VertexCount ] ].Position;
    D3DXVECTOR3 a;
    D3DXVECTOR3 b;
    D3DXVec3Normalize( &a, &( _a - _b ) );
    D3DXVec3Normalize( &b, &( _a - _c ) );
    D3DXVec3Cross( &a, &b, &a );
    Normal += a;
  }
  return Normal;
}
void CphxMesh::CalculatePolyVertexNormal( int poly, int VertexID, D3DXVECTOR3 &Vector )
{
  CphxPolygon *p = &Polygons[ poly ];
  Vector += p->PolyNormal;
  p->TouchedByNormalCalculator = true;
  for ( int x = 0; x < p->VertexCount; x++ )
  {
    CphxEdge &edge = Edges[ p->EdgeIDs[ x ] ];
    if ( edge.VertexIDs[ 0 ] == VertexID || edge.VertexIDs[ 1 ] == VertexID )
    {
      int otherpoly = edge.GetOtherPoly( poly );
      if ( otherpoly >= 0 && !Polygons[ otherpoly ].TouchedByNormalCalculator )
      {
        D3DXVECTOR3 v1, v2;
        if ( 1 - D3DXVec3Dot( D3DXVec3Normalize( &v1, &p->PolyNormal ), D3DXVec3Normalize( &v2, &Polygons[ otherpoly ].PolyNormal ) ) <= SmoothGroupSeparation )
        {
          CalculatePolyVertexNormal( otherpoly, VertexID, Vector );
        }
      }
    }
  }
}
void CphxMesh::CalculateNormals()
{
  RebuildEdgeList();
  if ( SkipNormalCalculation ) return;
  for ( int x = 0; x < Vertices.NumItems(); x++ )
    Vertices[ x ].Normal = nullvector3;
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    Polygons[ x ].PolyNormal = CalculatePolyNormal( x );
    for ( int y = 0; y < Polygons[ x ].VertexCount; y++ )
      Vertices[ Polygons[ x ].VertexIDs[ y ] ].Normal += Polygons[ x ].PolyNormal;
  }
  for ( int x = 0; x < Vertices.NumItems(); x++ )
    D3DXVec3Normalize( &Vertices[ x ].Normal, &Vertices[ x ].Normal );
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      if ( SmoothGroupSeparation == 0 )
      {
        p->Normals[ y ] = Polygons[ x ].PolyNormal; 
      }
      else
        if ( SmoothGroupSeparation < 2 )
        {
          for ( int z = 0; z < Polygons.NumItems(); z++ )
            Polygons[ z ].TouchedByNormalCalculator = false;
          p->Normals[ y ] = nullvector3;
          CalculatePolyVertexNormal( x, p->VertexIDs[ y ], p->Normals[ y ] );
          D3DXVec3Normalize( &p->Normals[ y ], &p->Normals[ y ] );
        }
        else
          p->Normals[ y ] = Vertices[ p->VertexIDs[ y ] ].Normal; 
    }
  }
}
void CphxMesh::BuildMesh( ID3D11Buffer *&VxBuffer, ID3D11Buffer *&TriIndexBuffer, ID3D11Buffer *&WireIndexBuffer, int &VxCount, int &TriCount, int &EdgeCount )
{
  CalculateNormals();
  if ( !Polygons.NumItems() ) return;
  VxCount = TriCount = 0;
  EdgeCount = 0;
  int VxPos = 0;
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    VxCount += p->VertexCount;
    TriCount += p->VertexCount - 2;
  }
  PHXVERTEXDATA *LockedVertices = new PHXVERTEXDATA[ VxCount ];
  int *LockedIndices = new int[ TriCount * 3 ];
  int *LockedWireIndices = new int[ VxCount * 2 ];
  PHXVERTEXDATA *lv = LockedVertices;
  int *li = LockedIndices;
  int *lwi = LockedWireIndices;
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      unsigned char Color[ 4 ];
      for ( int z = 0; z < 4; z++ )
        Color[ z ] = (unsigned char)max( 0, min( 255, Vertices[ p->VertexIDs[ y ] ].Color[ z ] * 255 ) );
      LockedVertices->Position = Vertices[ p->VertexIDs[ y ] ].Position;
      LockedVertices->Position2 = Vertices[ p->VertexIDs[ y ] ].Position2;
      LockedVertices->Normal = p->Normals[ y ];
      LockedVertices->Color = ( (unsigned int*)Color )[ 0 ];
      memcpy( LockedVertices->Texcoord, p->Texcoords[ y ], sizeof( D3DXVECTOR2 ) * 4 );
      LockedVertices++;
    }
  }
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    {
      LockedIndices[ 0 ] = VxPos;
      LockedIndices[ 1 ] = VxPos + 2;
      LockedIndices[ 2 ] = VxPos + 1;
      LockedIndices += 3;
      if ( p->VertexCount == 4 )
      {
        LockedIndices[ 0 ] = VxPos;
        LockedIndices[ 1 ] = VxPos + 3;
        LockedIndices[ 2 ] = VxPos + 2;
        LockedIndices += 3;
      }
      for ( int y = 0; y < p->VertexCount; y++ )
        if ( Edges[ p->EdgeIDs[ y ] ].PolyIDs[ 0 ] == x )
        {
          LockedWireIndices[ 0 ] = VxPos + y;
          LockedWireIndices[ 1 ] = VxPos + ( y + 1 ) % p->VertexCount;
          LockedWireIndices += 2;
          EdgeCount++;
        }
      VxPos += p->VertexCount;
    }
  }

 if(activeID>=0) generated[activeID]={lv,li,lwi,VxCount,TriCount*3,EdgeCount*2};
 else{delete[]lv;delete[]li;delete[]lwi;}
}

// Phoenix/Mesh.cpp
#ifdef PHX_MESH_SMOOTH
void CphxMesh::CatmullClark( bool Linear, int Iterations )
{
  for ( int i = 0; i < Iterations; i++ )
  {
    RebuildEdgeList( true );
    int OriginalVertexCount = Vertices.NumItems();
    int OriginalPolyCount = Polygons.NumItems();
    for ( int x = 0; x < OriginalPolyCount; x++ )
    {
      CphxPolygon *p = &Polygons[ x ];
      CphxVertex v = Vertices[ p->VertexIDs[ 0 ] ];
      for ( int y = 1; y < p->VertexCount; y++ )
        v = v + Vertices[ p->VertexIDs[ y ] ];
      v = v / (float)p->VertexCount;
      Vertices.Add( v );
    }
    for ( int x = 0; x < Edges.NumItems(); x++ )
    {
      CphxEdge *e = &Edges[ x ];
      if ( !Linear && e->PolyIDs[ 0 ] != -1 && e->PolyIDs[ 1 ] != -1 )
        Vertices.Add( ( Vertices[ e->VertexIDs[ 0 ] ] +
                        Vertices[ e->VertexIDs[ 1 ] ] +
                        Vertices[ e->PolyIDs[ 0 ] + OriginalVertexCount ] +
                        Vertices[ e->PolyIDs[ 1 ] + OriginalVertexCount ] ) / 4.0f );
      else
        Vertices.Add( ( Vertices[ e->VertexIDs[ 0 ] ] +
                        Vertices[ e->VertexIDs[ 1 ] ] ) / 2.0f );
    }
    for ( int x = 0; x < Vertices.NumItems(); x++ )
    {
      CphxVertex *v = &Vertices[ x ]; 
      v->StoredPosition = v->Position;
    }
    if ( !Linear )
      for ( int x = 0; x < OriginalVertexCount; x++ )
      {
        CphxVertex *v = &Vertices[ x ];
        int EdgeCount = v->EdgeIDs.NumItems();
        D3DXVECTOR3 R2F = nullvector3;
        int edgeCnt = 0;
        bool skip = false;
        for ( int y = 0; y < EdgeCount; y++ )
        {
          CphxEdge *e = &Edges[ v->EdgeIDs[ y ] ];
          if ( e->PolyIDs[ 0 ] == -1 || e->PolyIDs[ 1 ] == -1 )
          {
            skip = true;
            continue;
          }
          edgeCnt++;
          R2F += 0.5*( Vertices[ e->PolyIDs[ 0 ] + OriginalVertexCount ].StoredPosition +
                       Vertices[ e->PolyIDs[ 1 ] + OriginalVertexCount ].StoredPosition ) + 
                       ( Vertices[ e->VertexIDs[ 0 ] ].StoredPosition +
                         Vertices[ e->VertexIDs[ 1 ] ].StoredPosition ); 
        }
        if ( skip )
          continue;
        R2F /= (float)edgeCnt;
        v->Position2 = v->Position = ( R2F + ( edgeCnt - 3.0f )*v->StoredPosition ) / (float)edgeCnt;
      }
    for ( int x = 0; x < OriginalPolyCount; x++ )
    {
      int PolyVertexCount = Polygons[ x ].VertexCount;
      for ( int y = 0; y < PolyVertexCount; y++ )
      {
        CphxPolygon *pl = &Polygons[ x ];
        CphxPolygon p;
        int m = ( y + PolyVertexCount - 1 ) % PolyVertexCount;
        p.VertexIDs[ 0 ] = OriginalVertexCount + x; 
        p.VertexIDs[ 1 ] = OriginalVertexCount + OriginalPolyCount + pl->EdgeIDs[ m ]; 
        p.VertexIDs[ 3 ] = OriginalVertexCount + OriginalPolyCount + pl->EdgeIDs[ y ]; 
        p.VertexIDs[ 2 ] = pl->VertexIDs[ y ];
        for ( int j = 0; j < 4; j++ )
        {
          p.Texcoords[ 0 ][ j ] = nullvector2;
          for ( int z = 0; z < pl->VertexCount; z++ )
            p.Texcoords[ 0 ][ j ] += pl->Texcoords[ z ][ j ];
          p.Texcoords[ 0 ][ j ] /= (float)pl->VertexCount;
          p.Texcoords[ 1 ][ j ] = ( pl->Texcoords[ m ][ j ] + pl->Texcoords[ y ][ j ] ) / 2.0f;
          p.Texcoords[ 2 ][ j ] = pl->Texcoords[ y ][ j ];
          p.Texcoords[ 3 ][ j ] = ( pl->Texcoords[ y ][ j ] + pl->Texcoords[ ( y + 1 ) % PolyVertexCount ][ j ] ) / 2.0f;
        }
        p.VertexCount = 4;
        if ( y < PolyVertexCount - 1 )
          Polygons.Add( p ); 
        else
          Polygons[ x ] = p; 
      }
    }
  }
}
#endif
#ifdef PHX_MESH_NORMALDEFORM
void CphxMesh::NormalDeform( float factor )
{
  CalculateNormals();
  for ( int x = 0; x < Vertices.NumItems(); x++ )
  {
    float col = Vertices[ x ].Color[ 0 ];
    Vertices[ x ].Position += Vertices[ x ].Normal * factor * col;
  }
}
#endif
#ifdef PHX_MESH_CUBE
static float CubeVertexData[] =
{
  -0.5f, -0.5f, -0.5f,
  0.5f, -0.5f, -0.5f,
  0.5f, 0.5f, -0.5f,
  -0.5f, 0.5f, -0.5f,
  0.5f, -0.5f, 0.5f,
  0.5f, 0.5f, 0.5f,
  -0.5f, 0.5f, 0.5f,
  -0.5f, -0.5f, 0.5f
};
static char CubePolyData[] =
{
  0, 1, 2, 3,
  1, 4, 5, 2,
  5, 6, 3, 2,
  5, 4, 7, 6,
  0, 7, 4, 1,
  0, 3, 6, 7
};
void CphxMesh::CreateCube()
{
  for ( int x = 0; x < 8; x++ )
    AddVertex( CubeVertexData + x * 3 );
  char *data = (char*)CubePolyData;
  for ( int y = 0; y < 6; y++ )
  {
    AddPolygon( data[ 3 ], data[ 2 ], data[ 1 ], data[ 0 ] );
    data += 4;
  }
  for ( int x = 0; x < 4; x++ )
    CalculateTextureCoordinates( flareTextureMap_Box, x );
}
#endif
void CphxMesh::AddCapsBuildCylindricalTopologyAndCalculateUV( float Cap1Y, float Cap2Y, int XRes, int YRes, bool BottomCap, bool TopCap, PHXTEXTUREMAPTYPE MapType )
{
  int vxc = Vertices.NumItems();
  AddVertex( 0, Cap1Y, 0 ); 
  AddVertex( 0, Cap2Y, 0 );
  for ( int x = 0; x < XRes; x++ )
  {
    if ( TopCap )
      AddPolygon( vxc + 1, vxc - ( x + 1 ) % XRes - 1, vxc - x - 1 );
    if ( BottomCap )
      AddPolygon( vxc, ( x + 1 ) % XRes, x );
  }
  for ( int y = 0; y < YRes - 1; y++ )
    for ( int x = 0; x < XRes; x++ )
      AddPolygon( x + y*XRes,
      ( x + 1 ) % XRes + y*XRes,
                  ( x + 1 ) % XRes + ( ( y + 1 ) % YRes )*XRes,
                  x + ( ( y + 1 ) % YRes )*XRes );
  for ( int x = 0; x < 4; x++ )
    CalculateTextureCoordinates( MapType, x );
}
#ifdef PHX_MESH_SPHERE
void CphxMesh::CreateSphere( int XRes, int YRes, float TopCut, float BottomCut, bool Caps )
{
  int v1 = BottomCut > 0 ? 0 : 1;
  int v2 = TopCut < 1 ? 0 : 1;
  if ( YRes - v1 - v2 == 0 ) YRes++;
  for ( int y = v1; y < YRes - v2; y++ )
  {
    float theta = ( lerp( BottomCut, TopCut, ( y ) / (float)( YRes - 1 ) ) - 0.5f )*pi;
    for ( int x = 0; x < XRes; x++ )
    {
      float phi = x / (float)XRes * 2 * pi;
      AddVertex( cos( theta )*sin( phi )*0.5f, sin( theta )*0.5f, cos( theta )*cos( phi )*0.5f );
    }
  }
  AddCapsBuildCylindricalTopologyAndCalculateUV( sin( ( BottomCut - 0.5f )*pi )*0.5f, sin( ( TopCut - 0.5f )*pi )*0.5f, XRes, YRes - v1 - v2, Caps || v1 == 1, Caps || v2 == 1, flareTextureMap_Spherical );
}
#endif
#ifdef PHX_MESH_PLANE
void CphxMesh::CreatePlane( int XRes, int YRes )
{
  for ( int y = 0; y <= YRes; y++ )
    for ( int x = 0; x <= XRes; x++ )
      AddVertex( x / (float)XRes - 0.5f, 0, y / (float)YRes - 0.5f );
  for ( int y = 0; y < YRes; y++ )
    for ( int x = 0; x < XRes; x++ )
      AddPolygon( x + ( y + 1 )*( XRes + 1 ),
                  x + 1 + ( y + 1 )*( XRes + 1 ),
                  x + 1 + y   *( XRes + 1 ),
                  x + y   *( XRes + 1 ) );
  for ( int x = 0; x < 4; x++ )
    CalculateTextureCoordinates( flareTextureMap_Planar, x );
}
#endif
#ifdef PHX_MESH_CONE
void CphxMesh::CreateCone( int XRes, int YRes, float TopCut, bool Caps )
{
  int v2 = TopCut < 1 ? 1 : 0;
  if ( YRes + v2 == 0 ) YRes++;
  for ( int y = 0; y < YRes + v2; y++ )
    for ( int x = 0; x < XRes; x++ )
    {
      float h = y / (float)(YRes)*TopCut;
      float r = 1 - h;
      float t = x / (float)XRes * 2 * pi;
      AddVertex( sin( t )*0.5f*r, h - 0.5f, cos( t )*0.5f*r );
    }
  AddCapsBuildCylindricalTopologyAndCalculateUV( -0.5f, TopCut - 0.5f, XRes, YRes + v2, Caps, Caps || v2 == 0, flareTextureMap_Cylindrical );
}
#endif
#ifdef PHX_MESH_CYLINDER
void CphxMesh::CreateCylinder( int XRes, int YRes, bool Caps )
{
  for ( int y = 0; y <= YRes; y++ )
    for ( int x = 0; x < XRes; x++ )
    {
      float t = x / (float)XRes * 2 * pi;
      AddVertex( sin( t )*0.5f, y / (float)YRes - 0.5f, cos( t )*0.5f );
    }
  AddCapsBuildCylindricalTopologyAndCalculateUV( -0.5f, 0.5f, XRes, YRes + 1, Caps, Caps, flareTextureMap_Cylindrical );
}
#endif
#ifdef PHX_MESH_LINE
void CphxMesh::CreateLine( int Res )
{
  ArcStartDir = ArcEndDir = zvector;
  for ( int x = 0; x < Res; x++ )
  {
    AddVertex( 0, 0, -0.5f + x / (float)( Res - 1 ) );
  }
  for ( int x = 0; x < Res - 1; x++ )
  {
    AddPolygon( x, x + 1, x, x + 1 );
    CphxPolygon &p = Polygons[ x ];
    for ( int y = 0; y < 4; y++ )
    {
      p.Texcoords[ 0 ][ y ].x = x / (float)Res;
      p.Texcoords[ 1 ][ y ].x = ( x + 1 ) / (float)Res;
    }
  }
}
#endif
#ifdef PHX_MESH_ARC
void CphxMesh::CreateArc( int Res, float Degree, bool HaveLastSegment )
{
  int r = Res;
  if ( HaveLastSegment ) r++;
  ArcStartDir = zvector;
  float phase = ( r - 1 )*Degree * 2 * pi / Res;
  ArcEndDir = D3DXVECTOR3( -sin( phase ), 0, cos( phase ) );
  for ( int x = 0; x < r; x++ )
  {
    float phs = x*Degree * 2 * pi / Res;
    AddVertex( 0.5f*cos( phs ), 0, 0.5f*sin( phs ) );
  }
  for ( int x = 0; x < r - 1; x++ )
  {
    AddPolygon( x, x + 1, x, x + 1 );
    CphxPolygon &p = Polygons[ x ];
    for ( int y = 0; y < 4; y++ )
    {
      p.Texcoords[ 0 ][ y ].x = x / (float)r;
      p.Texcoords[ 1 ][ y ].x = ( x + 1 ) / (float)r;
    }
  }
}
#endif
#ifdef PHX_MESH_SPLINE
void CphxMesh::Spline( CphxMeshSplineKey *Keys, int KeyCount, int Resolution, bool Loop )
{
  int KeyCnt = KeyCount - 1;
  if ( Loop ) KeyCnt++;
  D3DXVec3Normalize( &ArcStartDir, &D3DXVECTOR3( Keys[ 0 ].Front ) );
  D3DXVec3Normalize( &ArcEndDir, &D3DXVECTOR3( Keys[ KeyCnt%KeyCount ].Back ) );
  for ( int x = 0; x < KeyCnt; x++ )
  {
    D3DXVECTOR3 k[ 4 ];
    k[ 0 ] = Keys[ x ].vx;
    k[ 1 ] = k[ 0 ] + D3DXVECTOR3( Keys[ x ].Front );
    k[ 3 ] = D3DXVECTOR3( Keys[ ( x + 1 ) % KeyCount ].vx );
    k[ 2 ] = k[ 3 ] + D3DXVECTOR3( Keys[ ( x + 1 ) % KeyCount ].Back );
    int cnt = Resolution;
    if ( !Loop && x == KeyCnt - 1 ) cnt++;
    for ( int y = 0; y < cnt; y++ )
    {
      AddVertex( bezier( k[ 0 ], k[ 1 ], k[ 2 ], k[ 3 ], y / (float)Resolution ) );
    }
  }
  for ( int x = 0; x < KeyCnt*Resolution; x++ )
    AddPolygon( x, ( x + 1 ) % ( KeyCnt*Resolution + ( Loop ? 0 : 1 ) ), x );
}
#endif
#ifdef PHX_MESH_LOFT
void CphxMesh::Loft( CphxMesh *Path, D3DXMATRIX *PathPos, CphxMesh *Slice, D3DXMATRIX *SlicePos, bool PathClosed, bool SliceClosed, float Rotation, float StartScale, float EndScale )
{
  int PathVxCount = Path->Vertices.NumItems();
  int SliceVxCount = Slice->Vertices.NumItems();
  D3DXVECTOR3 nx, dir, up;
  D3DXVECTOR4 v, va, vb, vc;
  up = yvector;
  D3DXMATRIX InvTransp;
  D3DXMatrixInverse( &InvTransp, NULL, PathPos );
  D3DXMatrixTranspose( &InvTransp, &InvTransp );
  for ( int z = 0; z < 101; z++ )
  {
    for ( int x = 0; x < PathVxCount; x++ )
    {
      D3DXVec3Transform( &va, &Path->Vertices[ ( x + PathVxCount - 1 ) % PathVxCount ].Position, PathPos );
      D3DXVec3Transform( &vb, &Path->Vertices[ x ].Position, PathPos );
      D3DXVec3Transform( &vc, &Path->Vertices[ ( x + 1 ) % PathVxCount ].Position, PathPos );
      D3DXVec3Normalize( &dir, ( D3DXVECTOR3* )&( vc - va ) );
      if ( z && ( !PathClosed && ( x == 0 || x == PathVxCount - 1 ) ) )
      {
        dir = Path->ArcEndDir;
        if ( x == 0 ) dir = Path->ArcStartDir;
        D3DXVec3Transform3( &dir, &dir, &InvTransp );
      }
      D3DXVec3Normalize( &dir, &dir );
      D3DXVec3Cross( &nx, &up, &dir );
      D3DXVec3Normalize( &nx, &nx );
      D3DXVec3Cross( &up, &nx, &dir );
      up = up*-1;
      if ( z==100 )
      {
        D3DXMATRIX RotationMatrix;
        D3DXMatrixMultiply( &RotationMatrix, D3DXMatrixRotationAxis( &RotationMatrix, &up, x / (float)PathVxCount * 2 * pi*Rotation ), SlicePos );
        for ( int y = 0; y < SliceVxCount; y++ )
        {
          D3DXVec3Transform( &v, &Slice->Vertices[ y ].Position, &RotationMatrix );
          AddVertex( ( ( nx*v.x ) + ( up*v.z ) )*lerp( StartScale, EndScale, x / (float)( PathVxCount - 1 ) ) + *(D3DXVECTOR3*)&vb );
        }
      }
    }
  }
  for ( int x = 0; x < SliceVxCount - 1 + ( SliceClosed ? 1 : 0 ); x++ )
    for ( int y = 0; y < PathVxCount - 1 + ( PathClosed ? 1 : 0 ); y++ )
    {
      float u1 = x / (float)SliceVxCount;
      float v1 = y / (float)PathVxCount;
      float u2 = ( x + 1 ) / (float)SliceVxCount;
      float v2 = ( y + 1 ) / (float)PathVxCount;
      float a[ 2 ] = { u1, v2 };
      float b[ 2 ] = { u2, v2 };
      float c[ 2 ] = { u2, v1 };
      float d[ 2 ] = { u1, v1 };
      AddPolygon( y*SliceVxCount + x,
                  y*SliceVxCount + ( ( x + 1 ) % SliceVxCount ),
                  ( ( y + 1 ) % PathVxCount )*SliceVxCount + ( ( x + 1 ) % SliceVxCount ),
                  ( ( y + 1 ) % PathVxCount )*SliceVxCount + x,
                  d, c, b, a );
    }
}
#endif
#ifdef PHX_MESH_COPY
void CphxMesh::Copy( CphxMesh *a )
{
  D3DXMATRIX m;
  CopyInstance( a, D3DXMatrixIdentity( &m ) );
}
#endif
#ifdef PHX_MESH_MERGE
void CphxMesh::Merge( CphxModelObject_Mesh** objects, int count )
{
  for ( int x = 0; x < count; x++ )
    CopyInstance( &objects[ x ]->Mesh, &objects[ x ]->GetMatrix() );
}
#endif
void CphxMesh::CalculateTextureCoordinates( PHXTEXTUREMAPTYPE Type, int Channel )
{
  static float one[ 3 ] = { 1, 1, 1 };
  CalculateTextureCoordinates( Type, Channel, false, *(D3DXVECTOR3*)one, unitquaternion, nullvector3 );
}
void CphxMesh::CalculateTextureCoordinates( PHXTEXTUREMAPTYPE Type, int Channel, bool clipUV, D3DXVECTOR3 Scale, D3DXQUATERNION Rotate, D3DXVECTOR3 Translate )
{
  CalculateNormals();
  D3DXMATRIX Transform;
  D3DXMatrixInverse( &Transform, NULL, D3DXMatrixTransformation( &Transform, NULL, NULL, &Scale, NULL, &Rotate, &Translate ) );
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    bool XOver0, XBelow0, ZBelow0, TangentNotCalculated;
    int BuggyTangent = 0;
    XOver0 = XBelow0 = ZBelow0 = TangentNotCalculated = false;
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      D3DXVECTOR4 vx;
      D3DXVECTOR3 vn;
      D3DXVec3Transform( &vx, &Vertices[ p->VertexIDs[ y ] ].Position, &Transform );
      D3DXVec3Normalize( &vn, (D3DXVECTOR3*)&vx );
      D3DXVECTOR4 pn = D3DXVECTOR4( p->PolyNormal.x, p->PolyNormal.y, p->PolyNormal.z, 0 );
      D3DXVec4Transform( &pn, &pn, &Transform );
      float _ax = fabs( pn.x );
      float _ay = fabs( pn.y );
      float _az = fabs( pn.z );
      float xd = pn.x / _ax;
      float yd = pn.y / _ay;
      float zd = pn.z / _az;
      float tanval = -atan2( vn.x, vn.z ) / pi / 2.0f + 0.5f;
      if ( Type == flareTextureMap_Spherical )
        if ( vn.x == 0 && vn.z == 0 )
        {
          tanval = 0;
          TangentNotCalculated = true;
          BuggyTangent = y;
        }
      switch ( Type )
      {
      case flareTextureMap_Planar:
        p->Texcoords[ y ][ Channel ] = D3DXVECTOR2( vx.x + 0.5f, vx.z + 0.5f );
        break;
      case flareTextureMap_Spherical:
        p->Texcoords[ y ][ Channel ] = D3DXVECTOR2( -tanval, acos( vn.y ) / pi );
        if ( vn.x >= 0 ) XOver0 = true; else XBelow0 = true;
        if ( vn.z < 0 ) ZBelow0 = true;
        break;
      case flareTextureMap_Cylindrical:
        p->Texcoords[ y ][ Channel ] = D3DXVECTOR2( -tanval, -vx.y + 0.5f );
        if ( !( _ay > _ax && _ay > _az ) )
        {
          if ( vn.x > 0 ) XOver0 = true; else XBelow0 = true;
          if ( vn.z < 0 ) ZBelow0 = true;
          break;
        }
      case flareTextureMap_Box:
        p->Texcoords[ y ][ Channel ] = D3DXVECTOR2( vx.x*zd, -vx.y );
        if ( _ax > _ay && _ax > _az )
          p->Texcoords[ y ][ Channel ] = D3DXVECTOR2( -vx.z*xd, -vx.y );
        else
          if ( _ay > _ax && _ay > _az )
            p->Texcoords[ y ][ Channel ] = D3DXVECTOR2( vx.x*yd, vx.z );
        p->Texcoords[ y ][ Channel ] += D3DXVECTOR2( 0.5f, 0.5f );
        break;
      case flareTextureMap_TransformOriginal:
      {
        p->Texcoords[ y ][ Channel ].x = p->Texcoords[ y ][ Channel ].x*Scale.x + Translate.x;
        p->Texcoords[ y ][ Channel ].y = p->Texcoords[ y ][ Channel ].y*Scale.z + Translate.z;
      }
      break;
      }
    }
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      D3DXVECTOR4 vx;
      D3DXVec3Transform( &vx, &Vertices[ p->VertexIDs[ y ] ].Position, &Transform );
      if ( XOver0 && XBelow0 && ZBelow0 && vx.x < 0 ) p->Texcoords[ y ][ Channel ].x += 1.0f;
#ifdef PHX_MESH_UV_HAS_CLIPPING
      if ( clipUV )
      {
        auto& uv = p->Texcoords[ y ][ Channel ];
        uv.x = max( 0, min( 1, uv.x ) );
        uv.y = max( 0, min( 1, uv.y ) );
      }
#endif
    }
    if ( TangentNotCalculated ) 
    {
      float xv = 0;
      for ( int i = 0; i < p->VertexCount; i++ )
        xv += p->Texcoords[ i ][ Channel ].x;
      p->Texcoords[ BuggyTangent ][ Channel ].x = xv / (float)( p->VertexCount - 1 );
    }
  }
}
int uvmodulo( int a, int b )
{
  return ( ( a%b ) + b ) % b;
}
#ifdef PHX_MESH_CALCULATETINT
void CphxMesh::CalculateTint( int TextureChannel, ID3D11Texture2D *SrcTexture, int Saturation )
{

 const auto&head=sources[(int)SrcTexture];
 unsigned short *inimg=head.texels;
 if(!inimg)__builtin_trap();

// Phoenix/Mesh.cpp
  
  for ( int x = 0; x < Vertices.NumItems(); x++ )
  {
    for ( int y = 0; y < 4; y++ )
      Vertices[ x ].Color[ y ] = 0;
    Vertices[ x ].ColorCount = 0;
  }
  for ( int x = 0; x < Polygons.NumItems(); x++ )
    for ( int y = 0; y < Polygons[ x ].VertexCount; y++ )
    {
      D3DXVECTOR2 &uv = Polygons[ x ].Texcoords[ y ][ TextureChannel ];
      int p = ( uvmodulo( (int)( uv.x*head.dwWidth ), head.dwWidth ) + uvmodulo( (int)( uv.y*head.dwHeight ), head.dwHeight )*head.dwWidth ) * 4;
      for ( int z = 0; z < 4; z++ )
        Vertices[ Polygons[ x ].VertexIDs[ y ] ].Color[ z ] += ( (int)( inimg[ p + z ] / 256 ) ) / 256.0f; 
      Vertices[ Polygons[ x ].VertexIDs[ y ] ].ColorCount++;
    }
  for ( int x = 0; x < Vertices.NumItems(); x++ )
  {
    for ( int y = 0; y < 4; y++ )
    {
      Vertices[ x ].Color[ y ] /= (float)Vertices[ x ].ColorCount;
      Vertices[ x ].Color[ y ] = min( 1, Vertices[ x ].Color[ y ] * ( 1 + Saturation ) );
    }
  }
}
#endif
#ifdef PHX_MESH_CALCULATETINTSHAPE
void CphxMesh::CalculateTintShape( int shape, int op, int power, D3DXVECTOR3 Scale, D3DXQUATERNION Rotate, D3DXVECTOR3 Translate )
{
  D3DXMATRIX m;
  D3DXMatrixTransformation( &m, NULL, NULL, &( D3DXVECTOR3( 1, 1, 1 ) + Scale ), NULL, &Rotate, &Translate );
  D3DXMatrixInverse( &m, nullptr, &m );
  for ( int x = 0; x < Vertices.NumItems(); x++ )
  {
    D3DXVECTOR4 pos;
    D3DXVec3Transform( &pos, &Vertices[ x ].Position, &m );
    pos /= pos.w;
    float p = float( power );
    float val;
    switch ( shape )
    {
    case 0: 
      val = 1 - max( max( fabs( pos.x ), fabs( pos.y ) ), fabs( pos.z ) ) * 2.0f;
      break;
    case 1: 
      val = 1 - D3DXVec3Length( (D3DXVECTOR3*)&pos ) * 2.0f;
      break;
    case 2: 
      val = pos.y;
      break;
    }
    val /= p / 16.0f;
    for ( int y = 0; y < 4; y++ )
    {
      switch ( op )
      {
      case 0:
        Vertices[ x ].Color[ y ] = val;
        break;
      case 1:
        Vertices[ x ].Color[ y ] += val;
        break;
      case 2:
        Vertices[ x ].Color[ y ] -= val;
        break;
      case 3:
        Vertices[ x ].Color[ y ] *= val;
        break;
      }
      if ( Vertices[ x ].Color[ y ] < 0 )
        Vertices[ x ].Color[ y ] = 0;
      if ( Vertices[ x ].Color[ y ] > 1 )
        Vertices[ x ].Color[ y ] = 1;
    }
  }
}
#endif
#ifdef PHX_MESH_MAPXFORM
void CphxMesh::MapXForm( D3DXVECTOR3 Scale, D3DXQUATERNION Rotate, D3DXVECTOR3 Translate )
{
  D3DXVECTOR3 Axis;
  float Angle;
  D3DXQuaternionToAxisAngle( &Rotate, &Axis, &Angle );
  for ( int x = 0; x < Vertices.NumItems(); x++ )
  {
    float col = Vertices[ x ].Color[ 0 ];
    D3DXMATRIX m;
    D3DXQUATERNION q;
    D3DXQuaternionRotationAxis( &q, &Axis, Angle*col );
    D3DXMatrixTransformation( &m, NULL, NULL, &( D3DXVECTOR3( 1, 1, 1 ) + Scale*col ), NULL, &q, &( Translate*col ) );
    D3DXVec3Transform3( &Vertices[ x ].Position, &Vertices[ x ].Position, &m );
  }
}
#endif
#ifdef PHX_MESH_BEVEL
void CphxMesh::Bevel( float Percent )
{
  float bck = SmoothGroupSeparation;
  SmoothGroupSeparation = 2.0f;
  SkipNormalCalculation = false;
  CalculateNormals();
  SmoothGroupSeparation = bck;
  for ( int x = 0; x < Edges.NumItems(); x++ )
  {
    Vertices[ Edges[ x ].VertexIDs[ 0 ] ].EdgeIDs.Add( x );
    Vertices[ Edges[ x ].VertexIDs[ 1 ] ].EdgeIDs.Add( x );
  }
  int OriginalVertexCount = Vertices.NumItems();
  for ( int x = 0; x < OriginalVertexCount; x++ )
  {
    Vertices[ x ].StoredPosition = nullvector3;
    Vertices[ x ].ColorCount = 0;
  }
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Polygons[ x ];
    D3DXVECTOR3 center = nullvector3;
    for ( int y = 0; y < p->VertexCount; y++ )
      center += Vertices[ p->VertexIDs[ y ] ].Position;
    center /= (float)p->VertexCount;
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      D3DXVECTOR3 nv = ( Vertices[ p->VertexIDs[ y ] ].Position - center )*( 1 - Percent ) + center;
      int vxID = p->VertexIDs[ y ];
      CphxEdge *e1 = &Edges[ p->EdgeIDs[ y ] ];
      D3DXVECTOR3 dir = Vertices[ e1->VertexIDs[ 1 ] ].Position - Vertices[ e1->VertexIDs[ 0 ] ].Position;
      D3DXVECTOR3 dir2 = nv - Vertices[ e1->VertexIDs[ 0 ] ].Position;
      D3DXVECTOR3 cross;
      D3DXVec3Cross( &cross, &dir, &dir2 );
      int ep = ( e1->VertexIDs[ 0 ] == vxID ) ? 0 : 1;
      int pp = ( D3DXVec3Dot( &cross, &p->PolyNormal ) < 0 ) ? 0 : 1;
      e1->NewVertexIDs[ ep ][ pp ] = Vertices.NumItems();
      e1 = &Edges[ p->EdgeIDs[ ( y + p->VertexCount - 1 ) % p->VertexCount ] ];
      dir = Vertices[ e1->VertexIDs[ 1 ] ].Position - Vertices[ e1->VertexIDs[ 0 ] ].Position;
      dir2 = nv - Vertices[ e1->VertexIDs[ 0 ] ].Position;
      D3DXVec3Cross( &cross, &dir, &dir2 );
      ep = ( e1->VertexIDs[ 0 ] == vxID ) ? 0 : 1;
      pp = ( D3DXVec3Dot( &cross, &p->PolyNormal ) < 0 ) ? 0 : 1;
      e1->NewVertexIDs[ ep ][ pp ] = Vertices.NumItems();
      Vertices[ p->VertexIDs[ y ] ].StoredPosition += nv;
      Vertices[ p->VertexIDs[ y ] ].ColorCount++;
      AddVertex( nv );
      p->VertexIDs[ y ] = Vertices.NumItems() - 1;
    }
  }
  for ( int x = 0; x < OriginalVertexCount; x++ )
    Vertices[ x ].Position2 = Vertices[ x ].Position = Vertices[ x ].StoredPosition / (float)Vertices[ x ].ColorCount;
  for ( int x = 0; x < Edges.NumItems(); x++ )
  {
    CphxEdge *e = &Edges[ x ];
    if ( !( e->NewVertexIDs[ 0 ][ 0 ] == -1 || e->NewVertexIDs[ 1 ][ 0 ] == -1 || e->NewVertexIDs[ 0 ][ 1 ] == -1 || e->NewVertexIDs[ 1 ][ 1 ] == -1 ) )
      AddPolygon( e->NewVertexIDs[ 0 ][ 0 ], e->NewVertexIDs[ 1 ][ 0 ], e->NewVertexIDs[ 1 ][ 1 ], e->NewVertexIDs[ 0 ][ 1 ] );
  }
  for ( int x = 0; x < OriginalVertexCount; x++ )
  {
    int eCount = Vertices[ x ].EdgeIDs.NumItems();
    for ( int y = 0; y < eCount; y++ )
    {
      CphxEdge *e1 = &Edges[ Vertices[ x ].EdgeIDs[ y ] ];
      int eid = ( e1->VertexIDs[ 0 ] == x ) ? 0 : 1;
      if ( e1->NewVertexIDs[ eid ][ 0 ] == -1 || e1->NewVertexIDs[ eid ][ 1 ] == -1 )
        continue;
      D3DXVECTOR3 v1 = Vertices[ e1->NewVertexIDs[ eid ][ 0 ] ].Position - Vertices[ x ].Position;
      D3DXVECTOR3 v2 = Vertices[ e1->NewVertexIDs[ eid ][ 1 ] ].Position - Vertices[ x ].Position;
      D3DXVECTOR3 cross;
      D3DXVec3Cross( &cross, &v1, &v2 );
      float d = D3DXVec3Dot( &cross, &Vertices[ x ].Normal );
      int p = ( d < 0 ) ? 1 : 0;
      if ( e1->NewVertexIDs[ eid ][ p ] == -1 || e1->NewVertexIDs[ eid ][ ( p + 1 ) & 1 ] == -1 )
        continue;
      AddPolygon( x, e1->NewVertexIDs[ eid ][ p ], e1->NewVertexIDs[ eid ][ ( p + 1 ) & 1 ] );
    }
  }
}
#endif
#ifdef PHX_MESH_CREATEGEOSPHERE
#define _v1 0.42532540417602f
#define _v2 0.26286555605956f
static float IcosaVertexData[] =
{
  _v1, -_v2, 0,
  _v1, _v2, 0,
  _v2, 0, _v1,
  0, -_v1, _v2,
  0, -_v1, -_v2,
  _v2, 0, -_v1,
  0, _v1, _v2,
  -_v2, 0, _v1,
  -_v1, -_v2, 0,
  -_v2, 0, -_v1,
  0, _v1, -_v2,
  -_v1, _v2, 0
};
static char IcosaPolyData[] =
{
  0, 1, 2,
  0, 2, 3,
  0, 3, 4,
  0, 4, 5,
  0, 5, 1,
  1, 10, 6,
  2, 6, 7,
  3, 7, 8,
  4, 8, 9,
  5, 9, 10,
  6, 2, 1,
  7, 3, 2,
  8, 4, 3,
  9, 5, 4,
  10, 1, 5,
  11, 7, 6,
  11, 8, 7,
  11, 9, 8,
  11, 10, 9,
  11, 6, 10,
};
void CphxMesh::CreateGeoSphere( int Iterations )
{
  for ( int x = 0; x < 12; x++ )
    AddVertex( IcosaVertexData + x * 3 );
  char *data = (char*)IcosaPolyData;
  for ( int y = 0; y < 20; y++ )
  {
    AddPolygon( data[ 0 ], data[ 1 ], data[ 2 ] );
    data += 3;
  }
  for ( int i = 0; i < Iterations; i++ )
  {
    RebuildEdgeList();
    int OriginalVertexCount = Vertices.NumItems();
    for ( int x = 0; x < Edges.NumItems(); x++ )
    {
      D3DXVECTOR3 v = Vertices[ Edges[ x ].VertexIDs[ 0 ] ].Position + Vertices[ Edges[ x ].VertexIDs[ 1 ] ].Position;
      D3DXVec3Normalize( &v, &v );
      AddVertex( v / 2.0f );
    }
    for ( int z = Polygons.NumItems() - 1; z >= 0; z-- )
    {
      for ( int x = 0; x < 3; x++ )
      {
        AddPolygon( Polygons[ z ].VertexIDs[ x ], OriginalVertexCount + Polygons[ z ].EdgeIDs[ x ], OriginalVertexCount + Polygons[ z ].EdgeIDs[ ( x + 2 ) % 3 ] );
        Polygons[ z ].VertexIDs[ x ] = OriginalVertexCount + Polygons[ z ].EdgeIDs[ x ];
      }
    }
  }
  for ( int x = 0; x < 4; x++ )
    CalculateTextureCoordinates( flareTextureMap_Spherical, x );
}
#endif
#ifdef PHX_MESH_SCATTER
D3DXMATRIX GetScatterTransformation( PHXSCATTERORIENTATIONTYPE Orientation, D3DXMATRIX *ObjPos, D3DXMATRIX *ShapePos, D3DXMATRIX *NormalPos, D3DXVECTOR3 Position, D3DXVECTOR3 Normal, D3DXVECTOR3 Up, float ScaleThreshold, bool ForceYScale, float OffsetThreshold, float Tint )
{
  D3DXVECTOR4 n;
  D3DXVec3Transform3( &Position, &Position, ShapePos );
  D3DXVec4Transform( &n, &( D3DXVECTOR4( Normal.x, Normal.y, Normal.z, 0 ) ), NormalPos );
  D3DXVec3Normalize( &Normal, (D3DXVECTOR3*)&n );
  D3DXVec4Transform( &n, &( D3DXVECTOR4( Up.x, Up.y, Up.z, 0 ) ), NormalPos );
  D3DXVec3Normalize( &Up, (D3DXVECTOR3*)&n );
  D3DXMATRIX m, t;
  D3DXMatrixIdentity( &m );
  D3DXVECTOR3 x, z;
  D3DXVec3Cross( &x, &Normal, &Up );
  if ( D3DXVec3Length( &x ) == 0 )
  {
    D3DXVec4Transform( &n, &xvector4, NormalPos );
    x = *(D3DXVECTOR3*)&n;
  }
  D3DXVec3Normalize( &x, &x );
  D3DXVec3Cross( &z, &x, &Normal );
  *( (D3DXVECTOR3*)m.m[ 0 ] ) = x;
  *( (D3DXVECTOR3*)m.m[ 1 ] ) = Normal;
  *( (D3DXVECTOR3*)m.m[ 2 ] ) = z;
  float fScale = lerp( ScaleThreshold, 1 / ScaleThreshold, ( rand() / (float)RAND_MAX )*Tint );
  D3DXVECTOR3 Scale = D3DXVECTOR3( 1, 1, 1 )*fScale;
  if ( ForceYScale ) Scale.x = Scale.z = 1;
#ifdef PHX_SCATTER_HAS_ORIENTATION_FULLROTATE
  D3DXVECTOR3 Axis = GetRandomVertexOnSphere(); 
  if ( Orientation != flareScatterOrientation_FullRotate )
    Axis = yvector;
#else
  D3DXVECTOR3 Axis = yvector;
#endif
  float Angle = (float)rand();
#if defined PHX_SCATTER_HAS_ORIENTATION_NORMAL || defined PHX_SCATTER_HAS_ORIENTATION_ORIGINAL
  if ( Orientation == flareScatterOrientation_Normal || Orientation == flareScatterOrientation_Original )
    Angle = 0;
#endif
  D3DXVECTOR3 Pos = Position + Normal*OffsetThreshold*( rand() / (float)RAND_MAX )*Tint;
  D3DXQUATERNION q;
  D3DXMatrixTransformation( &t, NULL, NULL, &Scale, NULL, D3DXQuaternionRotationAxis( &q, &Axis, Angle ), NULL );
  D3DXMatrixMultiply( &m, &t, &m );
#ifdef PHX_SCATTER_HAS_ORIENTATION_ORIGINAL
  if ( Orientation == flareScatterOrientation_Original )
    m = t;
#endif
  D3DXMatrixMultiply( &m, ObjPos, D3DXMatrixMultiply( &m, &m, D3DXMatrixTranslation( &t, Pos.x, Pos.y, Pos.z ) ) );
  return m;
}
void CphxMesh::Scatter( CphxMesh *Object, D3DXMATRIX *ObjPos, CphxMesh *Shape, D3DXMATRIX *ShapePos, unsigned char RandSeed, float VertexProbability, float EdgeProbability, float PolyProbability, unsigned char MaxPerPoly, unsigned char ProbabilityTint, PHXSCATTERORIENTATIONTYPE Orientation, float ScaleThreshold, bool ForceYScale, float OffsetThreshold, unsigned char ScaleOffsetTint )
{
  Shape->CalculateNormals();
  srand( RandSeed );
  D3DXVECTOR3 pos, norm, up;
  float probtint, offstint;
  D3DXMATRIX Transformation;
  D3DXMATRIX InvTransp;
  D3DXMatrixInverse( &InvTransp, NULL, ShapePos );
  D3DXMatrixTranspose( &InvTransp, &InvTransp );
  if ( EdgeProbability > 0 || VertexProbability > 0 )
    Shape->RebuildEdgeList( VertexProbability > 0 );
#ifdef PHX_SCATTER_HAS_VERTEX_SUPPORT
  for ( int x = 0; x < Shape->Vertices.NumItems(); x++ )
  {
    CphxVertex *vx = &Shape->Vertices[ x ];
    pos = vx->Position;
    up = yvector;
    if ( vx->EdgeIDs.NumItems() )
    {
      int *vxids = Shape->Edges[ vx->EdgeIDs[ 0 ] ].VertexIDs;
      D3DXVec3Normalize( &up, &( Shape->Vertices[ vxids[ 1 ] ].Position - Shape->Vertices[ vxids[ 0 ] ].Position ) );
    }
    Transformation = GetScatterTransformation( Orientation, ObjPos, ShapePos, &InvTransp, pos, vx->Normal, up, 1 - ScaleThreshold, ForceYScale, OffsetThreshold, 1 - vx->Color[ ScaleOffsetTint ] );
    if ( rand() / (float)RAND_MAX < VertexProbability*( 1 - vx->Color[ ProbabilityTint ] ) )
      CopyInstance( Object, &Transformation );
  }
#endif
#ifdef PHX_SCATTER_HAS_EDGE_SUPPORT
  for ( int x = 0; x < Shape->Edges.NumItems(); x++ )
  {
    int *vxids = Shape->Edges[ x ].VertexIDs;
    norm = pos = nullvector3;
    probtint = offstint = 0;
    D3DXVECTOR3 edge = up = Shape->Vertices[ vxids[ 1 ] ].Position - Shape->Vertices[ vxids[ 0 ] ].Position;
    float length = D3DXVec3Length( &edge );
    for ( int y = 0; y < 2; y++ )
    {
      CphxVertex &v = Shape->Vertices[ vxids[ y ] ];
      pos += v.Position / 2.0f;
      if ( Shape->Edges[ x ].PolyIDs[ y ] >= 0 )
        norm += Shape->Polygons[ Shape->Edges[ x ].PolyIDs[ y ] ].PolyNormal / 2.0f;
      probtint += v.Color[ ProbabilityTint ] / 2.0f;
      offstint += v.Color[ ScaleOffsetTint ] / 2.0f;
    }
    D3DXMATRIX scaleMat;
    Transformation = GetScatterTransformation( Orientation, ObjPos, ShapePos, &InvTransp, pos, norm, up, 1 - ScaleThreshold, ForceYScale, OffsetThreshold, 1 - offstint );
    D3DXMatrixMultiply( &Transformation, D3DXMatrixScaling( &scaleMat, 1, 1, length ), &Transformation );
    if ( rand() / (float)RAND_MAX < EdgeProbability*( 1 - probtint ) )
      CopyInstance( Object, &Transformation );
  }
#endif
#ifdef PHX_SCATTER_HAS_POLY_SUPPORT
  for ( int x = 0; x < Shape->Polygons.NumItems(); x++ )
  {
    CphxPolygon *p = &Shape->Polygons[ x ];
    int *vxids = p->VertexIDs;
    pos = nullvector3;
    probtint = offstint = 0;
    D3DXVec3Normalize( &up, &( Shape->Vertices[ vxids[ 1 ] ].Position - Shape->Vertices[ vxids[ 0 ] ].Position ) );
    norm = p->PolyNormal;
    for ( int y = 0; y < p->VertexCount; y++ )
    {
      CphxVertex &vx = Shape->Vertices[ vxids[ y ] ];
      pos += vx.Position / (float)p->VertexCount;
      probtint += vx.Color[ ProbabilityTint ] / (float)p->VertexCount;
      offstint += vx.Color[ ScaleOffsetTint ] / (float)p->VertexCount;
    }
    Transformation = GetScatterTransformation( Orientation, ObjPos, ShapePos, &InvTransp, pos, norm, up, 1 - ScaleThreshold, ForceYScale, OffsetThreshold, 1 - offstint );
    if ( rand() / (float)RAND_MAX < PolyProbability*( 1 - probtint ) )
      CopyInstance( Object, &Transformation );
# ifdef PHX_SCATTER_HAS_POLY_MORE_THAN_1_INSTANCE_SUPPORT
    int count = (int)( rand() / (float)RAND_MAX*( MaxPerPoly ) );
    for ( int y = 0; y < count; y++ )
    {
      float vxweights[ 4 ];
      float w = 0;
      for ( int z = 0; z < p->VertexCount; z++ )
      {
        vxweights[ z ] = rand() / (float)RAND_MAX;
        w += vxweights[ z ];
      }
      pos = nullvector3;
      for ( int z = 0; z < p->VertexCount; z++ )
        pos += Shape->Vertices[ vxids[ z ] ].Position*vxweights[ z ] / w;
      CopyInstance( Object, &GetScatterTransformation( Orientation, ObjPos, ShapePos, &InvTransp, pos, norm, up, 1 - ScaleThreshold, ForceYScale, OffsetThreshold, 1 - offstint ) );
    }
# endif
  }
#endif
}
#endif
#if defined(PHX_MESH_COPY) || defined(PHX_MESH_SCATTER)
void CphxMesh::CopyInstance( CphxMesh *a, D3DXMATRIX *Transformation )
{
  int VxCount = Vertices.NumItems();
  for ( int x = 0; x < a->Vertices.NumItems(); x++ )
  {
    Vertices.Add( a->Vertices[ x ] );
    CphxVertex *vx = &Vertices[ Vertices.NumItems() - 1 ];
    D3DXVec3Transform3( &vx->Position, &vx->Position, Transformation );
    D3DXVec3Transform3( &vx->Position2, &nullvector3, Transformation );
  }
  for ( int x = 0; x < a->Polygons.NumItems(); x++ )
  {
    Polygons.Add( a->Polygons[ x ] );
    CphxPolygon *p = &Polygons[ Polygons.NumItems() - 1 ];
    for ( int y = 0; y < p->VertexCount; y++ )
      p->VertexIDs[ y ] += VxCount;
  }
}
#endif
#ifdef PHX_MESH_REPLICATE
void CphxMesh::Replicate( unsigned char Count, D3DXFLOAT16 *Srt )
{
  int vxcount = Vertices.NumItems();
  int polycount = Polygons.NumItems();
  D3DXMATRIX Transformation;
  D3DXMatrixIdentity( &Transformation );
  for ( int y = 0; y < 3; y++ )
    for ( int x = 0; x < 4; x++ )
      Transformation.m[ x ][ y ] = Srt[ x + ( y << 2 ) ];
  D3DXMATRIX transform = Transformation;
  for ( int x = 0; x < vxcount; x++ )
  {
    CphxVertex *vx = &Vertices[ x ];
    D3DXVec3Transform3( &vx->Position, &vx->Position, &transform );
    D3DXVec3Transform3( &vx->Position2, &vx->Position2, &transform );
  }
  for ( int z = 0; z < Count; z++ )
  {
    int VxBase = Vertices.NumItems();
    for ( int x = 0; x < vxcount; x++ )
    {
      CphxVertex vv = Vertices[ x ]; 
      Vertices.Add( vv );
      CphxVertex *vx = &Vertices[ Vertices.NumItems() - 1 ];
      D3DXVec3Transform3( &vx->Position, &vx->Position, &transform );
      D3DXVec3Transform3( &vx->Position2, &vx->Position2, &transform );
    }
    for ( int x = 0; x < polycount; x++ )
    {
      CphxPolygon pp = Polygons[ x ]; 
      Polygons.Add( pp );
      CphxPolygon *p = &Polygons[ Polygons.NumItems() - 1 ];
      for ( int y = 0; y < p->VertexCount; y++ )
        p->VertexIDs[ y ] += VxBase;
    }
    D3DXMatrixMultiply( &transform, &transform, &Transformation );
  }
}
#endif
#ifdef PHX_MESH_GREEBLE
void CphxMesh::Greeble_SplitPoly( int ply )
{
  CphxPolygon* poly = &Polygons[ ply ];
  int vxc = poly->VertexCount;
  if ( vxc < 3 )
    return;
  poly->TouchedByNormalCalculator = true; 
  int startEdge = rand() % vxc;
  int s1 = ( startEdge + 1 ) % vxc;
  int s2 = ( startEdge + 2 ) % vxc;
  int destEdge = ( startEdge + vxc - 2 ) % vxc;
  int d1 = ( destEdge + 1 ) % vxc;
  int d2 = ( destEdge + 2 ) % vxc;
  int vids[ 4 ];
  memcpy( vids, poly->VertexIDs, 16 );
  int v = Vertices.NumItems();
  CphxVertex &a = Vertices[ vids[ startEdge ] ];
  CphxVertex &b = Vertices[ vids[ s1 ] ];
  D3DXVECTOR2 startUVs[ 4 ];
  for ( int x = 0; x < 4; x++ )
    startUVs[ x ] = ( poly->Texcoords[ startEdge ][ x ] + poly->Texcoords[ s1 ][ x ] ) / 2.0f;
  Vertices.Add( ( a + b ) / 2.0f );
  CphxVertex &c = Vertices[ vids[ destEdge ] ];
  CphxVertex &d = Vertices[ vids[ d1 ] ];
  D3DXVECTOR2 destUVs[ 4 ];
  for ( int x = 0; x < 4; x++ )
    destUVs[ x ] = ( poly->Texcoords[ destEdge ][ x ] + poly->Texcoords[ d1 ][ x ] ) / 2.0f;
  Vertices.Add( ( c + d ) / 2.0f );
  if ( vxc == 3 )
    AddPolygon( v, vids[ s1 ], v + 1, v + 1, (float*)startUVs, (float*)Polygons[ ply ].Texcoords[ s1 ], (float*)destUVs, (float*)destUVs );
  else
    AddPolygon( v, vids[ s1 ], vids[ s2 ], v + 1, (float*)startUVs, (float*)Polygons[ ply ].Texcoords[ s1 ], (float*)Polygons[ ply ].Texcoords[ s2 ], (float*)destUVs );
  AddPolygon( v + 1, vids[ d1 ], vids[ d2 ], v, (float*)destUVs, (float*)Polygons[ ply ].Texcoords[ d1 ], (float*)Polygons[ ply ].Texcoords[ d2 ], (float*)startUVs );
}
void CphxMesh::Greeble( int seed, float extrude, float taper )
{
  srand( seed );
  int polyCount = Polygons.NumItems();
  int x = 0;
  for ( int x = 0; x < polyCount; x++ )
    Polygons[ x ].TouchedByNormalCalculator = false; 
  for ( int y = 0; y < 2; y++ )  
  {
    for ( ; x < polyCount; x++ )
    {
      if ( rand() & 1 )
        Greeble_SplitPoly( x );
    }
    polyCount = Polygons.NumItems(); 
  }
  CphxArray<CphxPolygon> newPolys;
  for ( int x = 0; x < Polygons.NumItems(); x++ )
    if ( !Polygons[ x ].TouchedByNormalCalculator )
      newPolys.Add( Polygons[ x ] );
  Polygons = newPolys;
  polyCount = Polygons.NumItems();
  for ( int x = 0; x < polyCount; x++ )
  {
    float dist = ( rand() & 0xff ) / 255.0f * extrude;
    int v = Polygons[ x ].VertexCount;
    CphxVertex center = Vertices[ Polygons[ x ].VertexIDs[ 0 ] ];
    D3DXVECTOR2 uvCenter[ 4 ];
    memcpy( uvCenter, Polygons[ x ].Texcoords[ 0 ], sizeof( D3DXVECTOR2 ) * 4 );
    D3DXVECTOR2 texCoords[ 4 ][ 4 ];
    for ( int y = 0; y < 4; y++ )
      memcpy( texCoords[ y ], Polygons[ x ].Texcoords[ y ], sizeof( D3DXVECTOR2 ) * 4 );
    for ( int y = 1; y < v; y++ )
    {
      center = center + Vertices[ Polygons[ x ].VertexIDs[ y ] ];
      for ( int z = 0; z < 4; z++ )
        uvCenter[ z ] = uvCenter[ z ] + Polygons[ x ].Texcoords[ y ][ z ];
    }
    center = center / (float)v;
    for ( int y = 0; y < 4; y++ )
      uvCenter[ y ] = uvCenter[ y ] / (float)v;
    D3DXVECTOR3 off = CalculatePolyNormal( x );
    D3DXVec3Normalize( &off, &off );
    int vx = Vertices.NumItems();
    for ( int y = 0; y < v; y++ )
    {
      Vertices.Add( ( Vertices[ Polygons[ x ].VertexIDs[ y ] ] + ( center / -1.0f ) ) / ( 1.0f / taper ) + center );
      Vertices[ Vertices.NumItems() - 1 ].Position2 = ( Vertices[ Polygons[ x ].VertexIDs[ y ] ].Position2 + ( center.Position2 / -1.0f ) ) / ( 1.0f / taper ) + center.Position2;
      float cd = D3DXVec3Length( &( Vertices[ Vertices.NumItems() - 1 ].Position - center.Position ) );
      Vertices[ Vertices.NumItems() - 1 ].Position += off*dist;
      float di = D3DXVec3Length( &( Vertices[ Vertices.NumItems() - 1 ].Position - Vertices[ Polygons[ x ].VertexIDs[ y ] ].Position ) );
      for ( int z = 0; z < 4; z++ )
      {
        texCoords[ y ][ z ] = ( uvCenter[ z ] - texCoords[ y ][ z ] )*( di / ( cd + di ) ) + texCoords[ y ][ z ];
      }
    }
    for ( int y = 0; y < v; y++ )
      AddPolygon( Polygons[ x ].VertexIDs[ y ],         Polygons[ x ].VertexIDs[ ( y + 1 ) % v ],               vx + ( y + 1 ) % v,                 vx + y,
          (float*)Polygons[ x ].Texcoords[ y ], (float*)Polygons[ x ].Texcoords[ ( y + 1 ) % v ], (float*)texCoords[ ( y + 1 ) % v ], (float*)texCoords[ y ] );
    for ( int y = 0; y < v; y++ )
    {
      Polygons[ x ].VertexIDs[ y ] = vx + y;
      memcpy( Polygons[ x ].Texcoords[ y ], texCoords[ y ], sizeof( D3DXVECTOR2 ) * 4 );
    }
  }
}
#ifdef PHX_MESH_INVERT
void CphxMesh::Invert()
{
  for ( int x = 0; x < Polygons.NumItems(); x++ )
  {
    for ( int y = 0; y < Polygons[ x ].VertexCount; y++ )
    {
      auto& p = Polygons[ x ];
      int n1 = p.VertexIDs[ y ];
      p.VertexIDs[ y ] = p.VertexIDs[ p.VertexCount - y - 1 ];
      p.VertexIDs[ p.VertexCount - y - 1 ] = n1;
    }
  }
}
#endif
#ifdef PHX_MESH_SAVEPOS2
void CphxMesh::SavePos2()
{
  for ( int x = 0; x < Vertices.NumItems(); x++ )
    Vertices[ x ].Position2 = Vertices[ x ].Position;
}
#endif
#endif

// Phoenix/Project.cpp
void GenerateMesh( CphxModelObject *o, CphxModel *model )
{
  CphxModelObject_Mesh *m = (CphxModelObject_Mesh*)o;
  unsigned char *Data = m->MeshParameters;
  m->Mesh.SkipNormalCalculation = false;
  static CphxModelObject_Mesh *p[ 255 ];
  for ( int x = 0; x < o->parentobjcount; x++ )
    p[ x ] = (CphxModelObject_Mesh*)model->Objects[ o->parentobjects[ x ] ];
  switch ( o->Primitive )
  {
#ifdef PHX_MESH_CUBE
  case Mesh_Cube:
    m->Mesh.CreateCube();
    break;
#endif
#ifdef PHX_MESH_CREATEGEOSPHERE
  case Mesh_GeoSphere:
    m->Mesh.CreateGeoSphere( Data[ 0 ] );
    break;
#endif
#ifdef PHX_MESH_PLANE
  case Mesh_Plane:
    m->Mesh.CreatePlane( Data[ 0 ], Data[ 1 ] );
    break;
#endif
#ifdef PHX_MESH_SPHERE
  case Mesh_Sphere:
    m->Mesh.CreateSphere( Data[ 0 ], Data[ 1 ], ( Data[ 2 ] + 1 ) / 256.0f, Data[ 3 ] / 256.0f, Data[ 4 ] != 0 );
    break;
#endif
#ifdef PHX_MESH_CYLINDER
  case Mesh_Cylinder:
    m->Mesh.CreateCylinder( Data[ 0 ], Data[ 1 ], Data[ 2 ] != 0 );
    break;
#endif
#ifdef PHX_MESH_CONE
  case Mesh_Cone:
    m->Mesh.CreateCone( Data[ 0 ], Data[ 1 ], ( Data[ 2 ] + 1 ) / 256.0f, Data[ 3 ] != 0 );
    break;
#endif
#ifdef PHX_MESH_ARC
  case Mesh_Arc:
    m->Mesh.CreateArc( Data[ 0 ], ( Data[ 1 ] ) / 255.0f, Data[ 2 ] != 0 );
    break;
#endif
#ifdef PHX_MESH_LINE
  case Mesh_Line:
    m->Mesh.CreateLine( Data[ 0 ] );
    break;
#endif
#ifdef PHX_MESH_SPLINE
  case Mesh_Spline:
    break;
#endif
#ifdef PHX_MESH_LOFT
  case Mesh_Loft:
    m->Mesh.Loft( &p[ 0 ]->Mesh,
                  &p[ 0 ]->GetMatrix(),
                  &p[ 1 ]->Mesh,
                  &p[ 1 ]->GetMatrix(),
                  Data[ 2 ] != 0,
                  Data[ 3 ] != 0,
                  Data[ 4 ] ? ( Data[ 4 ] + 1 ) / 32.0f : 0,
                  Data[ 5 ] / 255.0f,
                  Data[ 6 ] / 255.0f );
    break;
#endif
#ifdef PHX_MESH_SCATTER
  case Mesh_Scatter:
    m->Mesh.Scatter( &p[ 0 ]->Mesh,
                     &p[ 0 ]->GetMatrix(),
                     &p[ 1 ]->Mesh,
                     &p[ 1 ]->GetMatrix(),
                     Data[ 2 ],
                     Data[ 3 ] / 255.0f,
                     Data[ 4 ] / 255.0f,
                     Data[ 5 ] / 255.0f,
                     Data[ 6 ],
                     Data[ 7 ],
                     (PHXSCATTERORIENTATIONTYPE)Data[ 8 ],
                     Data[ 9 ] / 255.0f,
                     Data[ 10 ] != 0,
                     *( (D3DXFLOAT16*)( &Data[ 12 ] ) ),
                     Data[ 11 ] );
    break;
#endif
#ifdef PHX_MESH_LOADSTOREDMESH
  case Mesh_Stored:
    m->Mesh.LoadStoredMesh( m->StoredVertices, m->StoredVertexCount, m->StoredPolygons, m->StoredPolyCount );
    break;
#endif
#ifdef PHX_MESH_LOADSTOREDMINIMESH
  case Mesh_StoredMini:
    m->Mesh.LoadStoredMiniMesh( (unsigned char*)m->StoredVertices, m->StoredVertexCount / 3, (unsigned char*)m->StoredPolygons, m->StoredPolyCount / 3 );
    break;
#endif
#ifdef PHX_MESH_CREATETREE
  case Mesh_Tree:
  {
    m->Mesh.CreateTree( Data[ 1 ], Data + 2, TreeSpecies[ Data[ 0 ] ] );
    break;
  }
#endif
#ifdef PHX_MESH_CREATETREELEAVES
  case Mesh_TreeLeaves:
  {
    m->Mesh.CreateTreeLeaves( Data[ 1 ], Data + 2, TreeSpecies[ Data[ 0 ] ] );
    break;
  }
#endif
#ifdef PHX_MESH_CREATETEXT
  case Mesh_Text:
  {
    m->Mesh.CreateText( Data[ 0 ], m->Text, Data[ 1 ] );
    break;
  }
#endif
#ifdef PHX_MESH_COPY
  case Mesh_Copy:
    m->Mesh.Copy( &p[ 0 ]->Mesh );
    break;
#endif
#ifdef PHX_MESH_MERGE
  case Mesh_Merge:
    m->Mesh.Merge( p, o->parentobjcount );
    break;
#endif
  default:
    break;
  }
}
static float one[]={1,1,1};
EXPORT(generateModel) void generateModel(int x){
 auto Models=demo.Models;
 int objectcount=Models[x].Objects.ItemCount;

// Phoenix/Project.cpp
    bool done = false;
    DEBUGLOG( "--- Generating Meshes for Model %d/%d", x, Count );
    while ( !done )
    {
      done = true;
      for ( int y = 0; y < objectcount; y++ )
      {
        CphxModelObject *o = Models[ x ].Objects.Array[ y ];
        if ( o->minimalGenerated ) continue;
        if ( o->Primitive == Mesh_Clone )
        {
          o->minimalGenerated = true;
          continue;
        }
        done = false;
        bool parentsok = true;
        for ( int z = 0; z < o->parentobjcount; z++ )
          parentsok &= Models[ x ].Objects.Array[ o->parentobjects[ z ] ]->minimalGenerated;
        CphxModelObject_Mesh *m = (CphxModelObject_Mesh*)o;
#ifdef PHX_MESH_CSG
        for ( int z = 0; z < m->FilterCount; z++ )
          if ( m->FilterData[ z ].Type == ModelFilter_CSG )
            parentsok &= Models[ x ].Objects[ m->FilterData[ z ].FilterParams[ 0 ] ]->minimalGenerated;
#endif
        if ( !parentsok ) continue;
        o->minimalGenerated = true;
        DEBUGLOG( "Generating Mesh %d/%d", y, objectcount );


 activeID=int(m->VxBuffer)-1;

// Phoenix/Project.cpp
        GenerateMesh( o, &Models[ x ] );
        for ( int z = 0; z < m->FilterCount; z++ )
        {
          unsigned char *filterparams = m->FilterData[ z ].FilterParams;
          D3DXFLOAT16 *filtertransform = m->FilterData[ z ].filtertransform;
          switch ( m->FilterData[ z ].Type )
          {
          case ModelFilter_UVMap:
            m->Mesh.CalculateTextureCoordinates( (PHXTEXTUREMAPTYPE)filterparams[ 0 ], filterparams[ 1 ] & 0x0f, ( filterparams[ 1 ] & 0xf0 ) != 0,
                                                 D3DXVECTOR3( filtertransform ) + *(D3DXVECTOR3*)one,
                                                 D3DXQUATERNION( filtertransform + 3 ),
                                                 D3DXVECTOR3( filtertransform + 7 ) );
            break;
#ifdef PHX_MESH_MAPXFORM
          case ModelFilter_MapXForm:
            m->Mesh.MapXForm( D3DXVECTOR3( filtertransform ),
                              D3DXQUATERNION( filtertransform + 3 ),
                              D3DXVECTOR3( filtertransform + 7 ) );
            break;
#endif
#ifdef PHX_MESH_SMOOTH
          case ModelFilter_MeshSmooth:
            m->Mesh.CatmullClark( filterparams[ 0 ] != 0, filterparams[ 1 ] );
            break;
#endif
          case ModelFilter_SmoothGroup:
            m->Mesh.SmoothGroupSeparation = filterparams[ 0 ] / 255.0f*2.0f;
            m->Mesh.SkipNormalCalculation = false;
            break;
#ifdef PHX_MESH_CALCULATETINT
          case ModelFilter_TintMesh:
            

 m->Mesh.CalculateTint(filterparams[0],(ID3D11Texture2D*)(*(unsigned short*)filtertransform),filterparams[1]);

// Phoenix/Project.cpp
            break;
#endif
#ifdef PHX_MESH_CALCULATETINTSHAPE
          case ModelFilter_TintMeshShape:
            m->Mesh.CalculateTintShape( filterparams[ 0 ], filterparams[ 1 ], filterparams[ 2 ],
                                        D3DXVECTOR3( filtertransform ),
                                        D3DXQUATERNION( filtertransform + 3 ),
                                        D3DXVECTOR3( filtertransform + 7 ) );
            break;
#endif
#ifdef PHX_MESH_BEVEL
          case ModelFilter_Bevel:
            m->Mesh.Bevel( filterparams[ 0 ] / 255.0f );
            break;
#endif
#ifdef PHX_MESH_REPLICATE
          case ModelFilter_Replicate:
            m->Mesh.Replicate( filterparams[ 0 ], filtertransform );
            break;
#endif
#ifdef PHX_MESH_NORMALDEFORM
          case ModelFilter_NormalDeform:
            m->Mesh.NormalDeform( filterparams[ 0 ] / 255.0f*( filterparams[ 1 ] - 127 ) );
            break;
#endif
#ifdef PHX_MESH_CSG
          case ModelFilter_CSG:
          {
            D3DXMATRIX currObjMatInv;
            D3DXMatrixInverse( &currObjMatInv, nullptr, &m->GetMatrix() );
            D3DXMATRIX result;
            D3DXMatrixMultiply( &result, &Models[ x ].Objects[ filterparams[ 0 ] ]->GetMatrix(), &currObjMatInv );
            m->Mesh.CSG( &( (CphxModelObject_Mesh*)Models[ x ].Objects[ filterparams[ 0 ] ] )->Mesh, &result, filterparams[ 1 ] );
          }
            break;
#endif
#ifdef PHX_MESH_GREEBLE
          case ModelFilter_Greeble:
            m->Mesh.Greeble( filterparams[ 0 ], filterparams[ 1 ] / 255.0f, filterparams[ 2 ] / 255.0f );
            break;
#endif
          }
        }
        PHXMESHPRIMITIVE prim = o->Primitive;
        if ( prim != Mesh_Clone
#ifdef PHX_MESH_ARC
             && prim != Mesh_Arc
#endif
#ifdef PHX_MESH_LINE
             && prim != Mesh_Line
#endif
#ifdef PHX_MESH_SPLINE
             && prim != Mesh_Spline
#endif
             )
          DEBUGLOG( "Building Mesh %d/%d", y, objectcount );
        m->Mesh.BuildMesh( m->VxBuffer, m->IndexBuffer, m->WireBuffer, m->VxCount, m->TriCount, m->EdgeCount );
        m->dataBuffer = m->Mesh.dataBuffer;
        m->dataBufferView = m->Mesh.dataBufferView;
      }
    }

 // Once the whole model has been built, no other model in this project refers to its control mesh.
 for(int j=0;j<objectcount;j++){
  auto obj=Models[x].Objects[j];
  if(obj->Primitive!=Mesh_Clone) ((CphxModelObject_Mesh*)obj)->Mesh.~CphxMesh();
 }
}

#include "texhost.hpp"
