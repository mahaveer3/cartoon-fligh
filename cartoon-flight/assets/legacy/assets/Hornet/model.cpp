#include "mesh.hpp"
using namespace render;
struct Section{float x,bottom,top,width,z=0;};
struct Hornet:Mesh{
 V paint(V p,int m,V c)const override{
 float x=p.x,y=p.y,z=fabsf(p.z);
 V gold{255,186,45},white{216,232,241},dark{22,38,59};
 if(m==1)return fabsf(x+0.35f*y-97)<.6f?dark:c;
 if(m==2)return fabsf(remainderf(y,3))<.13f?c*.55f:c;
 if(y>12 && z>16 && x>229){
 if(y>48 && y<54)return gold;
 if(y>45 && y<47)return dark;
 float u=x-276-.45f*(y-33),v=y-33;
 if(fabsf(u)<10 && fabsf(v)<7 && (fabsf(v+fabsf(u)*.6f-3)<1.6f))return white;
 if(fabsf(x-.18f*y-278)<.25f)return dark;
 }
 if(z<24){
 for(float a:{37,57,137,154,176,202,242,282}){
 if(fabsf(x-a)<.15f)return c*.56f;
 if(fabsf(x-a-1.3f)<.4f && hypotf(x-a-1.3f,remainderf(y,2.4f))<.34f)return mix(c,white,.52f);
 }
 float u=x-113,v=y-4;
 if(hypotf(u,v)<7 || (fabsf(u)<14 && fabsf(v)<2.6f)){
 if(hypotf(u,v)<6)return fabsf(u)+fabsf(v)*.64f<3.7f?white:dark;
 return fabsf(v)<.85f?gold:white;
 }
 if(x>60 && x<76 && fabsf(y-6)<.8f)return gold;
 }
 if(z>28 && y<10 && x<253 && (fabsf(x-234)<.23f || fabsf(z-79)<.24f))return c*.62f;
 return c;
 }
 void loft(std::initializer_list<Section> list){
 auto at=[](Section a,int i){float t=i*6.2831853f/48;return V{a.x,(a.top+a.bottom+(a.top-a.bottom)*cosf(t))/2,a.z+a.width*sinf(t)};};
 auto prev=*list.begin();for(auto it=list.begin()+1;it!=list.end();++it){
 for(int i=0;i<48;i++)quad(at(prev,i),at(*it,i),at(*it,i+1),at(prev,i+1));prev=*it;}
 for(auto p:{*list.begin(),prev})for(int i=0;i<48;i++)tri({p.x,(p.top+p.bottom)/2,p.z},at(p,i),at(p,i+1));
 }
 void plate(std::initializer_list<V> shape,V thick){
 auto a=shape.begin();int n=shape.size();
 for(int i=1;i<n-1;i++){tri(a[0],a[i],a[i+1]);tri(a[0]+thick,a[i]+thick,a[i+1]+thick);}
 for(int i=0;i<n;i++){V b=a[i],c=a[(i+1)%n];quad(b,c,c+thick,b+thick);}
 }

 void intake(float d){
 // D-shaped lip, recessed throat, then a gradual transition to round engine bays.
 auto ring=[&](int j,int i){
 float x[]={193,176,176,185,203,244,269,293};
 float z[]={16,16,16,15,13,12,12,12};
 float w[]={5,6,7.3f,8,10,11,11,10.5f};
 float lo[]={-10,-11,-13,-14,-14,-13,-14,-16};
 float hi[]={5,6,7,9,11,12,12,11};
 float t=i*6.2831853f/48, a=sinf(t),b=cosf(t);
 if(j<4)a=std::max(a,-.73f);
 return V{x[j]+(j<3?2*(1-b):0),(hi[j]+lo[j]+(hi[j]-lo[j])*b)/2,d*(z[j]+w[j]*a)};
 };
 for(int i=0;i<48;i++){
 mat=1;tri({193,-3,16*d},ring(0,i),ring(0,i+1));
 for(int j=0;j<7;j++){
 mat=j==0?2:0;
 quad(ring(j,i),ring(j+1,i),ring(j+1,i+1),ring(j,i+1));
 }
 }
 }
 Hornet(){
 loft({{0,-.4,.4,.45},{2,-1.3,1.8,3.8},{6,-2.5,3.5,6},{13,-4.2,6,8.4},{22,-6,8.3,10},{37,-7,12,10.5},{57,-7.5,16,10.6},{86,-8,16,10.7},{120,-8,18,11},{137,-8.5,25.5,11},{153,-9,25,11},{187,-10,22,12},{213,-11,20,14},{235,-11,17,16},{259,-10,13,16},{281,-9,12,12},{294,-7,10,6},{314,-4,5,2.2},{326,-1,2,1}});
 mat=1;loft({{57,15,16,1},{67,14,19.3,5},{78,14,24,8},{89,14,28.6,9.4},{97,15,30,9.5},{104,15,31,9.4},{113,16,30,9.4},{122,17,28.4,8},{133,18,25.5,6},{139,20,24,3}});
 mat=0;
 for(float d:{-1.f,1.f}){
 intake(d);
 mat=2;loft({{292,-15.8,11,10.5f,12*d},{302,-11,10,10,11.5f*d},{314,-10,9,9.3f,10*d},{326,-6,8,7.5f,10*d}});mat=0;
 plate({{63,14,9*d},{67,13,14*d},{78,12,18.5f*d},{111,12,20*d},{149,10,26*d},{173,9,26*d},{193,9,9*d}}, {0,2,0});
 plate({{172,8,22*d},{212,1,115*d},{249,1,114*d},{253,6,21*d}},{0,2.9,0});
 plate({{191,1,113*d},{201,1,119*d},{248,1,119*d},{249,1,113*d}},{0,3,0});
 plate({{230,10,16*d},{275,56.5,33*d},{295,56,34*d},{287,9,19*d}},{0,0,2*d});
 plate({{244,4,15*d},{252,4,23*d},{277,2,35*d},{287,2,35*d},{303,2,15*d}},{0,2,0});
 plate({{266,1,20*d},{317,0,62*d},{330,0,62*d},{334,0,55*d},{315,1,18*d}},{0,2,0});
 }
 }
};
#ifndef ASSET_ONLY
int main(){
 Hornet m;m.obj("Hornet.obj");
 m.draw("side.ppm",{1,0,0},{0,1,0},380,2280,960);
 m.draw("top.ppm",{0,0,-1},{-1,0,0},380,2280,2280);
 m.draw("front.ppm",{0,0,1},{0,1,0},380,2280,960);
 V r=unit({.65,0,-.76});r.z=-r.z;V up=unit({.32,1,-.274});m.draw("angle.ppm",r,up,360,2040,1400);
 m.draw("dusk.ppm",r,up,362,2172,1272,true);
 m.draw("pass.ppm",{1,0,0},{0,1,0},380,2280,1080,true);
 m.center={111,9,0};m.draw("close.ppm",{1,0,0},{0,1,0},147,2205,1000,true);
}



#endif
