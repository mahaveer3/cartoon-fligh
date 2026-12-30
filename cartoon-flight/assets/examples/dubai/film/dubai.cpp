#include "architecture.hpp"
#include "path.hpp"
#include "hotel.hpp"
#include "coast.hpp"
#include "perspective.hpp"
#include "light.hpp"
#include "ocean.hpp"
#include <atomic>
#include <cstdlib>
#include <string>
Coast city;
std::vector<unsigned char> draw(int frame,int width){
 float t=frame/30.f;
 Key key=camera(t);
 Coast world=city;world.boat(t);
 Pass view(key,width,world,false),refl(key,width,world,true);
 std::vector<V> normals;
 for(auto tr:world.faces){
  V n=cross(tr.b-tr.a,tr.c-tr.a);
  normals.push_back(dot(n,n)>1.e-10f?unit(n):Y);
 }
 std::vector<unsigned char> data(view.W*view.H*3);
 for(int k=0;k<view.W*view.H;k++){
  int x=k%view.W,y=k/view.W;
  auto hit=view.z[k];
  V ray=view.ray(k),d=unit(ray),c;
  float ocean=ray.y<0?-ray.y/view.eye.y:0;
  if(hit.iz>ocean){
   V p=view.eye+ray*(1/hit.iz);
   c=shade(p,normals[hit.id],world.faces[hit.id].mat,d,t,1/hit.iz);
  }else if(ocean>0){
   c=water(view.eye+ray*(1/ocean),d,t,refl,x,y,1/ocean);
  }else c=sky(d,t);
  float edge=sq(x/float(view.W)-.5f)+sq(y/float(view.H)-.5f);
  c=c*(1.036f-.195f*edge);
  auto ch=[](float a){return (unsigned char)std::clamp(a,0.f,255.f);};
  data[3*k]=ch(c.x);data[3*k+1]=ch(c.y);data[3*k+2]=ch(c.z);
 }
 return data;
}
int main(int argc,char**argv){
 for(int i=0;i<512*512;i++)noiseTile[i]=rnd(i);
 int w=atoi(argv[1]);city.build();shadow.bake(city,sun);
 fprintf(stderr,"%zu triangles\n",city.faces.size());
 if(argc>2){
  for(int i=2;i<argc;i++){int n=atoi(argv[i]);auto data=draw(n,w);
   std::ofstream out("study/f"+std::to_string(n)+".ppm",std::ios::binary);
   out<<"P6\n"<<w<<" "<<w*9/16<<"\n255\n";out.write((char*)data.data(),data.size());}
  return 0;
 }
 #ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
 #endif
 for(int batch=0;batch<300;batch+=4){
  std::vector<unsigned char> frames[4];
  std::vector<std::thread> jobs;
  for(int i=0;i<4;i++)jobs.emplace_back([&,i](){frames[i]=draw(batch+i,w);});
  for(auto& th:jobs)th.join();
  for(auto& frame:frames)fwrite(frame.data(),1,frame.size(),stdout);
  if(batch%20==0)fprintf(stderr,"%d/300\n",batch+4);
 }
}
