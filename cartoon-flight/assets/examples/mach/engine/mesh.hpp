#pragma once
#include "render.hpp"
#include <fstream>
namespace render{
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
struct Tri{V a,b,c;int mat;};
struct Mesh{
 std::vector<Tri> faces;
 int mat=0;
 virtual V finish(V color,V normal,V eye,int material)const{return color;}
 virtual bool glass(int)const{return false;}
 virtual bool scene(float,float,V&)const{return false;}
 virtual V glaze(V,V c)const{return c;}
 virtual V paint(V,int,V c)const{return c;}
 V center{167,0,0};
 V colors[32]={{135,165,187},{40,81,107},{81,102,125}};
 void tri(V a,V b,V c){faces.push_back({a,b,c,mat});}
 void quad(V a,V b,V c,V d){tri(a,b,c);tri(a,c,d);}
 void obj(const char* path){
 std::ofstream f(path);int i=1;
 for(auto t:faces){for(auto p:{t.a,t.b,t.c})f<<"v "<<p.x<<" "<<p.y<<" "<<p.z<<"\n";
 f<<"f "<<i<<" "<<i+1<<" "<<i+2<<"\n";i+=3;}
 }
 void draw(const char* path,V right,V up,float span,int w,int h,bool dusk=false){
 V axis=cross(right,up);auto project=[&](V p){p=p-center;return V{w*.5f+dot(right,p)*w/span,h*.5f-dot(up,p)*w/span,dot(axis,p)};};
 std::vector<float> depth(w*h,-1e6);std::vector<unsigned char> rgb(w*h*3,255);
 V palette[32];std::copy(colors,colors+32,palette);
 if(dusk){
 palette[0]={95,119,151};palette[1]={12,47,77};palette[2]={48,66,94};
 }
 std::vector<float> window(w*h,-1e6);
 for(auto t:faces){
 V a=project(t.a),b=project(t.b),c=project(t.c),u=b-a,v=c-a;
 float det=u.x*v.y-u.y*v.x;if(fabs(det)<.0001)continue;
 V n=unit(cross(t.b-t.a,t.c-t.a));if(dot(axis,n)<0)n=n*(-1);
 V col=palette[t.mat]*(.78f+.47f*dot(n,unit(V{-.38f,.9f,.37f})));
 if(dusk){
 float sun=std::max(0.f,dot(n,unit({-.45f,.85f,-.27f})));
 float rim=powf(1-std::min(1.f,dot(n,axis)),4);
 col=palette[t.mat]*(.32f+.85f*sun)+V{2,14,38}*(1-sun)+V{115,120,102}*rim;
 }
 for(int y=std::max(0,(int)std::min({a.y,b.y,c.y}));y<=std::min(h-1,(int)std::max({a.y,b.y,c.y}));y++)
 for(int x=std::max(0,(int)std::min({a.x,b.x,c.x}));x<=std::min(w-1,(int)std::max({a.x,b.x,c.x}));x++){
 float r=((x-a.x)*v.y-(y-a.y)*v.x)/det,s=((y-a.y)*u.x-(x-a.x)*u.y)/det;
 if(r<-.0001||s<-.0001||s+r>1.0001)continue;
 int k=y*w+x;float z=a.z+r*u.z+s*v.z;if(glass(t.mat)){window[k]=std::max(window[k],z);continue;}if(z<=depth[k])continue;depth[k]=z;
 V ink=paint(t.a+(t.b-t.a)*r+(t.c-t.a)*s,t.mat,col);
 if(dusk)ink=finish(ink,n,axis,t.mat);
 for(int ch=0;ch<3;ch++)rgb[k*3+ch]=std::clamp(ch==0?ink.x:ch==1?ink.y:ink.z,0.f,255.f);
 }}
 if(dusk){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
 int k=y*w+x;
 float u=float(x)/w,v=float(y)/h;
 if(depth[k]<-1e5){
 V bg; if(scene(u,v,bg)){rgb[k*3]=bg.x;rgb[k*3+1]=bg.y;rgb[k*3+2]=bg.z;if(window[k]>-1e5)depth[k]=-1e4;continue;}
 float wave=.014f*sinf(48*u)+.006f*sinf(128*u)+.002f*sinf(349*u);
 float cloud=0;
 for(int i=0;i<11;i++){
 float dx=(u-(i*.105f))/ .16f,dy=(v-.73f-.125f*cosf(i*2.4f)+wave)/.32f;
 cloud=std::max(cloud,1-dx*dx-dy*dy);
 }
 float light=std::min(1.f,cloud*4)*(.65f+.35f*cloud);
 V c=V{10,36,83}+V{82,134,157}*v+V{153,112,76}*(light*(1-.45f*v));
 rgb[3*k]=c.x;rgb[3*k+1]=c.y;rgb[3*k+2]=std::min(255.f,c.z);
 }else if(y>4 && (depth[k-4*w]<-1e5 || (x>=3 && depth[k-3]<-1e5))){
 rgb[3*k]=255;rgb[3*k+1]=241;rgb[3*k+2]=197;
 }
 }
 }
 for(int k=0;k<w*h;k++)if(window[k]>depth[k]){
 auto a=rgb.data()+3*k;
 V c=glaze(center+right*((k%w-w*.5f)*span/w)+up*((h*.5f-k/w)*span/w)+axis*window[k],{float(a[0]),float(a[1]),float(a[2])});
 a[0]=c.x;a[1]=c.y;a[2]=c.z;
 }
 std::ofstream f(path,std::ios::binary);f<<"P6\n"<<w<<" "<<h<<"\n255\n";f.write((char*)rgb.data(),rgb.size());
 }
};
}



