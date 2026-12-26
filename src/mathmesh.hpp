// D3DX operations needed by the mesh filters.
struct D3DXVECTOR2{
 float x,y;
 D3DXVECTOR2()=default;
 D3DXVECTOR2(float a,float b):x(a),y(b){}
 D3DXVECTOR2(const float*p):x(p[0]),y(p[1]){}
 operator float*(){return &x;}
 operator const float*()const{return &x;}
 D3DXVECTOR2 operator+(D3DXVECTOR2 b)const{return {x+b.x,y+b.y};}
 D3DXVECTOR2 operator-(D3DXVECTOR2 b)const{return {x-b.x,y-b.y};}
 D3DXVECTOR2 operator*(float s)const{return {x*s,y*s};}
 D3DXVECTOR2 operator/(float s)const{return {x/s,y/s};}
 D3DXVECTOR2& operator/=(float f){return *this=*this/f;}
 D3DXVECTOR2& operator+=(D3DXVECTOR2 b){return *this=*this+b;}
};
V& operator/=(V&a,float s){return a=a/s;}
float D3DXVec3Dot(const V*a,const V*b){return dot(*a,*b);}
M* D3DXMatrixTranslation(M*m,float x,float y,float z){D3DXMatrixIdentity(m);m->m[3][0]=x;m->m[3][1]=y;m->m[3][2]=z;return m;}
M* D3DXMatrixScaling(M*m,float x,float y,float z){D3DXMatrixIdentity(m);m->m[0][0]=x;m->m[1][1]=y;m->m[2][2]=z;return m;}
void D3DXQuaternionToAxisAngle(const Q*q,V*axis,float*angle){*axis=q->v();*angle=2*acosf(q->w);}
Q* D3DXVec4Transform(Q*r,const Q*v,const M*m){
 Q t={}; for(int i=0;i<4;i++)for(int j=0;j<4;j++)t[i]+=(*v)[j]*m->m[j][i];*r=t;return r;
}

