#include <stdexcept>
#include "mesh.hpp"
using namespace render;
struct Section{float x,bottom,top,width,z=0;};
struct X15:Mesh {
 #include "skin.hpp"
 #include "export.hpp"

 void loft(std::initializer_list<Section> list){
 auto at=[](Section a,int i){float t=i*6.2831853f/48;return V{a.x,(a.top+a.bottom+(a.top-a.bottom)*cosf(t)*(a.z!=0?1-.68f*fabsf(sinf(t)):1))/2,a.z+a.width*sinf(t)};};
 auto prev=*list.begin();for(auto it=list.begin()+1;it!=list.end();++it){
 for(int i=0;i<48;i++)quad(at(prev,i),at(*it,i),at(*it,i+1),at(prev,i+1));prev=*it;}
 for(auto p:{*list.begin(),prev})for(int i=0;i<48;i++)tri({p.x,(p.top+p.bottom)/2,p.z},at(p,i),at(p,i+1));
 }
 void plate(std::initializer_list<V> shape,V thick){
 auto a=shape.begin();int n=shape.size();
 for(int i=1;i<n-1;i++){tri(a[0],a[i],a[i+1]);tri(a[0]+thick,a[i]+thick,a[i+1]+thick);}
 for(int i=0;i<n;i++){V b=a[i],c=a[(i+1)%n];quad(b,c,c+thick,b+thick);}
 }
 X15(){
 if(!std::ifstream(dataDir+"ink.rgb",std::ios::binary).read((char*)ink.data(),ink.size())) throw std::runtime_error("Missing or truncated ink.rgb");
 for(int i=0;i<8;i++)colors[i]={45,51,62};
 colors[8]={98,93,90};colors[9]={18,20,25};colors[10]={154,152,144};
 center={193.5,0,0}; 
 loft({{0,-1,1,1},{37,-1,1,1},{53,-5,5,5},{76,-9,9,9},{103,-12,13,12},{130,-14,15,14},{190,-15,15,15},{310,-15,15,15},{377,-14,14,13},{387,-12,12,12}});

 mat=3;loft({{84,7,11,3},{94,7,13,6},{103,7,17.7,7},{115,7,18.5,7.5},{128,9,18,7},{144,11,16,5},{156,13,15,1}});
 mat=0;plate({{164,14,0},{166,17,0},{172,17,0},{169,14,0}},{0,0,.65});
  for(float d:{-1.f,1.f}){
 mat=2;loft({{129,-1,1,1,13*d},{134,-5,5,4,13*d},{190,-8,8,9,13*d},{228,-9,9,11,13*d},{300,-9,9,11,13*d},{378,-5,5,9,12*d}});
 mat=4;plate({{222,-1,21*d},{262,-1,76.4f*d},{283,-1,76.4f*d},{303,-1,21*d}},{0,2,0});
 mat=5;plate({{322,-4,19*d},{366,-10,61.75f*d},{380,-10,61.75f*d},{369,-4,19*d}},{0,1.6,0});
 }
 // Wedge fins widen toward the trailing edge.
 for(float d:{-1.f,1.f}){
 mat=7;V a{303,10*d,0},b{326,44.7f*d,0},c{379,44.7f*d,4},e{379,10*d,6},f=c,g=e;
 f.z=-4;g.z=-6;
 quad(a,b,c,e);quad(a,g,f,b);quad(c,f,g,e);tri(b,f,c);tri(a,e,g);
 }

 // Annular nozzle with recessed throat and a separate exit lip.
 auto pt=[](float x,float r,int i){float a=i*.065449847f;return V{x,r*cosf(a),r*sinf(a)};};
 for(int i=0;i<96;i++){
 mat=8;quad(pt(385,10,i),pt(390,10.6,i),pt(390,10.6,i+1),pt(385,10,i+1));
 mat=10;quad(pt(390,10.6,i),pt(390,9.9,i),pt(390,9.9,i+1),pt(390,10.6,i+1));
 mat=i%3?9:8;quad(pt(390,9.9,i),pt(387.2,7,i),pt(387.2,7,i+1),pt(390,9.9,i+1));
 mat=9;tri({387.2,0,0},pt(387.2,7,i),pt(387.2,7,i+1));
 if(i%4==0){V q=pt(390,10.24,i);tri(q+V{.1f,.17f,0},q+V{.1f,-.17f,.14f},q+V{.1f,-.17f,-.14f});}
 }
 for(float d:{-1.f,1.f}){
 mat=8;loft({{374,-.8,.8,.8,20*d},{395,-.55,.55,.55,20*d}});
 mat=10;loft({{394,-.7,.7,.7,20*d},{397,-.7,.7,.7,20*d}});
 mat=6;plate({{378,12*d,-4},{379,43*d,-3.8},{379,43*d,3.8},{378,12*d,4}},{1.2,0,0});
 }
 }
};
