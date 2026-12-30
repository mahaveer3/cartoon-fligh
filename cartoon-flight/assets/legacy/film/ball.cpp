#include "render.hpp"
using namespace render;
struct BallStudy {
 static constexpr int width=1080,height=1920,frames=90;
 World world;
 BallStudy(){
  world.sun=unit({-.85f,1.1f,.47f});
  world.sphere({0,.76f,0},.76f,1);
  post(-1.46f,-1.3f,2.58f);
  post(1.08f,.52f,2.18f);
 }
 void post(float x,float z,float h){
  world.cylinder({x,0,z},.216f,.095f,3);
  world.cylinder({x,.095f,z},.163f,.12f,3);
  world.cylinder({x,.215f,z},.141f,h-.215f,2);
  world.cylinder({x,h,z},.149f,.06f,3);
 }
 View camera(float time)const{
  float x=(.7f*time+.3f*smooth(time)-.5f)*2.05f;
  return {{x,1.42f,5.55f},-.144f*x,-.049f,.565f};
 }
 V shade(V o,V d,Hit hit)const{
  V haze{246,232,202};
  if(hit.index==-2){
   V sky=mix(haze,{83,169,210},sat(d.y*2.45f));
   float u=d.x/(-d.z);
   float hill=.032f+.018f*std::sin(u*13)+.016f*std::sin(u*28+1.4f);
   if(d.y<hill)sky=mix({162,196,184},haze,sat(1-d.y*18)*.68f);
   return sky;
  }
  V p=o+d*hit.t;
  if(hit.index==-1){
   float dist=hit.t;
   V floor={108,181,173};
   float g=std::max(std::abs(p.x-std::round(p.x)),std::abs(p.z-std::round(p.z)));
   float line=sat((g-.494f)*160)*sat(1-dist*.065f);
   floor=mix(floor,{229,247,219},line*.65f);
   float r=std::sqrt(p.x*p.x+p.z*p.z);
   float ao=sat(1-r*1.26f);
   floor=mix(floor,{41,86,105},(1-visibility(world,p))*.76f);
   floor=floor*(1-.52f*ao*ao);
   return mix(floor,haze,smooth((dist-6)/27));
  }
  V n=hit.normal;int m=world.objects[hit.index].material;
  float light=dot(n,world.sun),view=-dot(d,n);
  V dark,bright;
  if(m==1){
   dark={146,27,53};bright={255,80,48};
   float band=std::abs(dot(n,unit({.42f,1,.07f})));
   if(band<.102f || (band>.136f && band<.162f))m=4;
  }else if(m==2){
   dark={169,80,29};bright={255,198,65};
   float y=world.objects[hit.index].height+.215f-p.y;
   if((y>.17f&&y<.33f)||(y>.38f&&y<.43f))m=4;
  }else{dark={20,38,63};bright={56,83,96};}
  if(m==4){dark={166,171,178};bright={255,249,220};}
  V col=mix(dark,bright,.62f*smooth((light+.14f)*3)+.38f*sat(light+.22f));
  if(hit.index==0){
   float spec=dot(n,unit(world.sun-d));
   col=mix(col,{255,242,217},.85f*smooth((spec-.981f)*150));
   col=mix(col,{255,167,103},.28f*smooth((-n.y-.52f)*3));
   col=col*(.63f+.37f*smooth(p.y*3));
  }
  return mix({43,41,56},col,smooth((view-.167f)*22));
 }
};
int main(int argc,char** argv){return play(BallStudy{},argc,argv);}


