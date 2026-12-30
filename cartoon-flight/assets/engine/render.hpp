#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <thread>
#include <cstdio>
#include <cstdint>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
namespace render {
struct V {
 float x,y,z;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
};
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V unit(V a){return a*(1/std::sqrt(dot(a,a)));}
inline float sat(float a){return std::clamp(a,0.f,1.f);}
inline float smooth(float a){a=sat(a);return a*a*(3-2*a);}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
struct Object {V center;float radius,height;int material;}; // height zero denotes a sphere
struct View {V eye;float yaw,pitch,tanHalfFov;};
struct World {
 std::vector<Object> objects;
 V sun;
 void sphere(V p,float r,int m){objects.push_back({p,r,0,m});}
 void cylinder(V bottom,float r,float h,int m){objects.push_back({bottom,r,h,m});}
};
struct Hit {float t=1e5f; V normal{};int index=-2;};
inline Hit intersect(const World& w,V o,V d){
 Hit h;
 if(d.y<-.0001f)h={-o.y/d.y,{0,1,0},-1};
 int i=-1;
 for(auto &s:w.objects){
  ++i; V a=o-s.center;
  if(!s.height){
   float b=dot(a,d),q=b*b-dot(a,a)+s.radius*s.radius;
   if(q<0)continue;
   float t=-b-std::sqrt(q);
   if(t>0 && t<h.t)h={t,(a+d*t)*(1/s.radius),i};
  }else{
   float b=a.x*d.x+a.z*d.z,k=d.x*d.x+d.z*d.z;
   float q=b*b-k*(a.x*a.x+a.z*a.z-s.radius*s.radius);
   if(q<0)continue;
   float t=(-b-std::sqrt(q))/k,y=a.y+t*d.y;
   if(t>0 && t<h.t && y>=0 && y<=s.height)
    h={t,{(a.x+d.x*t)/s.radius,0,(a.z+d.z*t)/s.radius},i};
   if(std::abs(d.y)>.00001f){
    t=((d.y<0?s.height:0)-a.y)/d.y;
    V p=a+d*t;
    if(t>0 && t<h.t && p.x*p.x+p.z*p.z<=s.radius*s.radius)
     h={t,{0,d.y<0?1.f:-1.f,0},i};
   }
  }
 }
 return h;
}
// Approximate a finite light by softening the projected silhouettes.
inline float visibility(const World& w,V p){
 float v=1;V l=w.sun;
 for(auto &s:w.objects){
  V a=s.center-p;
  float t;
  if(!s.height)t=std::max(0.f,dot(a,l));
  else {
   t=std::clamp((a.x*l.x+a.z*l.z)/(1-l.y*l.y),a.y/l.y,(a.y+s.height)/l.y);
   a.y=t*l.y;
  }
  V off=a-l*t;float pen=.012f+.075f*t;
  float delta=dot(off,off);
  if(delta<(s.radius+pen)*(s.radius+pen))
   v=std::min(v,smooth(.5f+.5f*(std::sqrt(delta)-s.radius)/pen));
 }
 return v;
}
template<class Film> void frame(const Film& film,View c,int width,int height,int samples){
 V right{std::cos(c.yaw),0,std::sin(c.yaw)},flat{right.z,0,-right.x},up{0,1,0};
 V forward=flat*std::cos(c.pitch)+up*std::sin(c.pitch);
 up=up*std::cos(c.pitch)-flat*std::sin(c.pitch);
 std::vector<unsigned char> rgb(width*height*3);
 int workers=std::clamp((int)std::thread::hardware_concurrency(),1,16);
 std::vector<std::thread> pool;
 for(int i=0;i<workers;i++)pool.emplace_back([&,i]{
  for(int y=i;y<height;y+=workers)for(int x=0;x<width;x++){
   V color{};
   for(int sy=0;sy<samples;sy++)for(int sx=0;sx<samples;sx++){
    float u=(2*(x+(sx+.5f)/samples)-width)*c.tanHalfFov/height;
    float v=(height-2*(y+(sy+.5f)/samples))*c.tanHalfFov/height;
    V dir=unit(forward+right*u+up*v);
    Hit h=intersect(film.world,c.eye,dir);
    color=color+film.shade(c.eye,dir,h);
   }
   int k=(y*width+x)*3;
   auto byte=[&](float z){return (unsigned char)std::clamp(z/(samples*samples)+.5f,0.f,255.f);};
   rgb[k]=byte(color.x);rgb[k+1]=byte(color.y);rgb[k+2]=byte(color.z);
  }
 });
 for(auto& t:pool)t.join();
 if constexpr(requires{film.overlay(rgb.data(),width,height);}) film.overlay(rgb.data(),width,height);
 if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())std::exit(1);
}
template<class Film> int play(const Film& film,int argc,char** argv){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 int start=argc>1?std::atoi(argv[1]):0,end=argc>1?start+1:film.frames;
 for(int f=start;f<end;f++){
  frame(film,film.camera(float(f)/(film.frames-1)),film.width,film.height,argc>2?1:2);
  if(f%10==0)fprintf(stderr,"Frame %d of %d\n",f+1,film.frames);
 }
 return 0;
}
}

