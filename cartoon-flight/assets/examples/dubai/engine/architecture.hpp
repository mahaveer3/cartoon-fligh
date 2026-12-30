#pragma once
#include "mesh.hpp"
using namespace render;
constexpr float pi=3.14159265f;
V Y{0,1,0},X{1,0,0},Z{0,0,1};
float sq(float x){return x*x;}
float rnd(int x){unsigned n=(unsigned(x)^94783u)*2531011u;n^=n>>15;n*=0x85ebca6bu;return (n>>8)/16777216.f;}
struct Scene: Mesh{
 void face(V a,V b,V c,V d,int m){mat=m;quad(a,b,c,d);}
 void box(V p,V size,int m){
  V a=X*(size.x*.5f),b=Y*(size.y*.5f),c=Z*(size.z*.5f);
  for(int i=0;i<3;i++){
   for(float s:{-1.f,1.f}){V q=p+c*s;face(q-a-b,q+a-b,q+a+b,q-a+b,m);}
   V t=a;a=b;b=c;c=t;
  }
 }
 void beam(V a,V b,float r,int m,float end=-1,int sides=8){
  if(end<0)end=r;
  V d=unit(b-a),e=unit(cross(d,fabsf(d.y)<.96f?Y:X)),g=cross(d,e);
  mat=m;V last=e;
  for(int i=1;i<=sides;i++){
   float t=i*2*pi/sides;V u=e*cosf(t)+g*sinf(t);
   quad(a+last*r,a+u*r,b+u*end,b+last*end);tri(a,a+last*r,a+u*r);tri(b,b+last*end,b+u*end);last=u;
  }
 }
 void disk(V p,float rx,float rz,float h,int m,int n=64){
  mat=m;V a=p+X*rx,q=Y*h;
  for(int i=1;i<=n;i++){float t=i*2*pi/n;V b=p+V{rx*cosf(t),0,rz*sinf(t)};
   tri(p+q,a+q,b+q);tri(p,a,b);quad(a,b,b+q,a+q);a=b;}
 }
};

