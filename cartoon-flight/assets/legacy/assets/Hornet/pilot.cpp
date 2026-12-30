#include "mesh.hpp"
using namespace render;
struct Face{
 float brow[2]={0,0},lid[2]={1,1},look[2]={0,0},mouth=0;
};
struct Pilot:Mesh{
 enum {ink=3,skin,suit,shade,white,visor,strap,buckle,seat,light,lip};
 V paint(V p,int m,V c) const override{
 if(m<3)return c;
 float s=.94f+.06f*p.y/150;
 if(m==skin)s=1-.10f*smooth((-p.x-35)/70)-.08f*smooth((88-p.y)/68);
 if(m==ink)s=1;
 return colors[m]*s;
 }
 void oval(int m,float x,float y,float w,float h,float z,float tilt=0){
 mat=m;
 auto pt=[&](int i){float a=i*.09817477f;return V{x+w*cosf(a),y+h*sinf(a)+tilt*cosf(a),z};};
 for(int i=0;i<64;i++)tri({x,y,z},pt(i),pt(i+1));
 }
 void line(int m,V a,V b,float r){
 mat=m;V u=unit({a.y-b.y,b.x-a.x,0})*r;
 quad(a+u,a-u,b-u,b+u);oval(m,a.x,a.y,r,r,a.z);oval(m,b.x,b.y,r,r,b.z);
 }
 void curve(int m,V a,V b,V c,float r){
 V prev=a;
 for(int i=1;i<=18;i++){float t=i/18.f;V p=mix(mix(a,b,t),mix(b,c,t),t);line(m,prev,p,r);prev=p;}
 }
 void body(int m,float w,float top,float bottom,float z){
 mat=m;
 auto pt=[&](int i){float a=i*.09817477f,u=cosf(a),v=sinf(a);
 float t=copysignf(powf(fabsf(v),.57f),v);
 return V{w*(1-.105f*t)*copysignf(powf(fabsf(u),.67f),u),(top+bottom+t*(top-bottom))*.5f,z};};
 for(int i=0;i<64;i++)tri({0,(top+bottom)*.5f,z},pt(i),pt(i+1));
 }
 Pilot(Face f,float head,bool seated,float wave=0,float swing=0){
 colors[ink]={38,22,37};colors[skin]={255,244,242};colors[suit]={252,123,43};colors[shade]={159,58,28};colors[white]={241,247,249};colors[visor]={72,85,105};colors[strap]={74,67,76};colors[buckle]={178,197,206};colors[seat]={66,86,106};colors[light]={255,190,65};colors[lip]={170,68,73};
 if(seated){
 body(seat,164,253,-298,-85);body(visor,148,240,-274,-80);
 for(float d:{-1.f,1.f})line(2,{146*d,-206,-50},{146*d,60,-50},24);
 }
 int start=faces.size();body(ink,90,37,-217,0);body(shade,80,32,-206,1);body(suit,75,29,-199,2);
 line(shade,{0,1,3},{0,-187,3},3);
 for(float d:{-1.f,1.f}){
 line(ink,{53*d,20,5},{26*d,-146,5},13);
 line(strap,{53*d,20,6},{26*d,-146,6},8);
 line(buckle,{41*d,-52,7},{39*d,-64,7},10);
 if(seated){
 curve(ink,{34*d,-188,10},{97*d,-92,45},{89*d,-188,64},8);
 line(ink,{89*d,-188,64},{78*d,-287,78},8);
 line(ink,{63*d,-25,12},{116*d,-112,38},8);
 float a=d>0?wave:0;
 V hand={109*d+a*(100+swing),-53+a*166,112};
 curve(ink,{116*d,-112,38},{125*d+97*a,-135+67*a,110},hand,8);
 line(seat,{109*d,-128,59},{109*d,-29,59},11);
 oval(light,109*d,-29,7,5,60);
 oval(ink,hand.x,hand.y,17,17,113);
 oval(strap,hand.x,hand.y+2,7,6,114);
 }else{
 curve(ink,{34*d,-189,10},{50*d,-330,11},{77*d,-481,12},8);
 curve(ink,{65*d,-18,12},{126*d,-76,13},{118*d,-199,14},8);
 oval(ink,118*d,-199,17,17,15);oval(white,118*d,-199,4,4,16);
 }
 }
 line(ink,{-67,-153,9},{67,-153,9},13);line(strap,{-67,-153,10},{67,-153,10},8);
 line(buckle,{-13,-153,11},{13,-153,11},12);
 if(!seated)for(int j=start;j<(int)faces.size();j++)for(V* v:{&faces[j].a,&faces[j].b,&faces[j].c})v->y*=1.30f;
 float x=head,y=134;
 oval(ink,x,y,150,143,90);
 oval(skin,x+6,y+5,139,132,91);
 // Helmet crown and raised visor
 for(int i=-144;i<144;i++){
 float a=i/150.f,h=143*sqrtf(1-a*a),b=75-54*a*a+8*a;
 if(h<b)continue;
 mat=ink;quad({x+i,y+b-7,92},{x+i+1,y+b-7,92},{x+i+1,y+h,92},{x+i,y+h,92});
 if(h>b+7){mat=(i>=-12 && i<=10)?light:white;
 quad({x+i,y+b,93},{x+i+1,y+b,93},{x+i+1,y+h-7,93},{x+i,y+h-7,93});}
 }
 curve(ink,{x-121,y+50,94},{x-15,y+134,94},{x+124,y+62,94},10);
 curve(visor,{x-121,y+50,95},{x-15,y+134,95},{x+124,y+62,95},5);
 for(int i=0;i<2;i++){
 float d=i?1:-1;
 oval(ink,x+d*141,y-8,17,39,96);oval(visor,x+d*143,y-5,10,30,97);
 float u=x+6+39*d+f.look[i]*10,v=y+2;
 oval(ink,u,v,13.5,19*f.lid[i]+1,99);
 curve(ink,{u-23,v+14*f.lid[i],100},{u,v+19*f.lid[i],100},{u+23,v+14*f.lid[i],100},4.2);
 float h=v+37+f.brow[i];
 curve(ink,{u-22,h-4*d,101},{u,h+7,101},{u+22,h+4*d,101},4.4);
 oval(ink,u,h+1,20,5,102,4*d);
 }
 oval(ink,x+6+f.look[0]*9,y-49,11+6*f.mouth,4+10*f.mouth,103,-2);
 if(f.mouth>.7)oval(lip,x+14,y-56,8,3,104);
 }
};
#ifndef ASSET_ONLY
int main(){
 for(int i=0;i<60;i++){
 Face f;float t=smooth((i-10)/4.f);
 f.look[0]=f.look[1]=t;f.brow[0]=8*t;f.brow[1]=-8*t;f.mouth=t;
 if(abs(i-37)<2)f.lid[0]=f.lid[1]=abs(i-37)*.35f;
 Pilot p(f,16*smooth((i-15)/8.f),true);
 char file[64];sprintf(file,"pilot%02d.ppm",i);
 p.center={0,0,0};p.draw(file,{1,0,0},{0,1,0},524,900,1080,true);
 if(i==0){Pilot q(f,0,false);q.center={0,-180,0};q.draw("standing.ppm",{1,0,0},{0,1,0},512,1024,1980,true);}
 }
}


#endif
