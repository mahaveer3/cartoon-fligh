#include "render.hpp"
#include "ink.hpp"
using namespace render;
constexpr C K=0x211e2c,B=0x192b41,G=0x526982,L=0xb7cddd,W=0xfff8e7,Y=0xffbd38,R=0xef5731;
float ease(float t,float a,float b){return smooth((t-a)/(b-a));}
float rnd(int i){unsigned u=unsigned(i)*2654435761u;u^=u>>16;u*=2246822519u;return (u>>8)/16777216.f;}
struct Movie{
 static constexpr int width=720,height=1280,frames=810;
 World world;
 View camera(float s)const{return {{0,2,0},0,-.12f-.35f*ease(s*809/30,21.85,23.4),.59f};}
 V shade(V o,V d,Hit h)const{
 if(h.index==-2)return mix({255,228,183},{47,147,203},sat(d.y*2.72f));
 return mix({95,180,196},{14,90,133},sat(-d.y*2.2f));
 }
 void pilot(Ink a,float t)const{
 float glance=ease(t,22.3,23.65), wave=ease(t,24,24.65);
 a.line(K,62,0,-7,0,69);a.line(0x44706b,55,0,-8,0,68);
 a.line(Y,6,-19,14,8,49);a.line(Y,6,19,14,-8,49);
 a.line(K,6,-22,22,-36,44);
 float elbow=45-40*wave,theta=wave*(-2.26f+.45f*sin(11*(std::min(t,26.48f)-24.6f)));
 float x=-36+47*cos(theta),y=elbow+47*sin(theta);
 a.line(K,5,-22,22,-36,elbow);a.line(K,5,-36,elbow,x,y);a.oval(K,x,y,6,6);if(wave>.25f){for(int j=-1;j<=1;j++)a.line(K,3.5f,x+j*3,y,x+j*5,y-(9-abs(j)*2)*wave);}
 auto state=a.push(0,-30,1,-8*glance);
 a.oval(K,0,0,49,47);a.oval(0xfff4e8,1,-2.4f,46,42.7f);
 a.poly(K,{{-51,1},{-50,-28},{-33,-49},{-9,-56},{22,-53},{46,-34},{51,-14},{39,-20},{-30,-21},{-43,6}});
 a.poly(0xf58a27,{{-48,-8},{-47,-28},{-31,-46},{-8,-53},{21,-50},{42,-33},{46,-20},{25,-27},{-30,-25}});
 a.poly(W,{{-20,-50},{-9,-53},{3,-52},{10,-26},{-6,-25}});
 a.line(B,7,-39,-21,42,-23);
 a.oval(K,-43,0,10,16);a.oval(G,-43,0,7,12);
 a.line(K,2,-44,9,-29,23);a.line(K,5,-29,23,-22,23);
 int f=int(round(t*30));float blink=1;
 for(int close:{110,372,508,699,742,788})if(abs(close-f)<2)blink=close==f?.13f:.35f;
 float shift=12-21*glance;
 for(int j:{-1,1}){
 float ex=shift+12.74f*j;
 a.oval(K,ex,0,4.4f,6.2f*blink);
 a.line(K,3,ex-7,-5+1*glance,ex+7,-5+1*glance);
 a.line(K,3,ex-6,-13+2*j*(1-glance),ex+6,-13-2*j*(1-glance));}
 a.line(K,3,shift-4,14,shift+4,14);a.pop(state);
 }
 void jet(Ink a,float t,float drop,float angle)const{
 auto st=a.push(0,-drop,1,-angle);
 float retract=ease(t,21.1,23);
 for(float x:{-125.f,218.f}){
 auto wheel=a.push(x,-97,1,73*retract);
 a.line(B,15,0,0,0,73);a.line(L,7,0,0,0,73);a.line(G,7,-41,-4,0,56);
 float r=x<0?27:22;
 auto wh=a.push(0,97-r,1,t*468);a.oval(K,0,0,r,r);a.oval(G,0,0,r*.61f,r*.61f);a.oval(L,0,0,r*.43f,r*.43f);a.line(B,5,-7,0,7,0);a.pop(wh);a.pop(wheel);}
 float b=0;for(float when:{4.38f,5.55f,6.85f})b+=30*std::max(0.f,1-powf((t-when)/.29f,2));
 auto hk=a.push(-244,-112,1,-asin((112-15-b)/185)*57.2958f+35*retract);
 a.line(K,12,0,0,-185,0);a.line(L,6,0,-1,-185,-1);
 for(int i=0;i<5;i++)a.line(R,7,-110-i*15,0,-116-i*15,0);
 a.poly(K,{{-173,-7},{-194,-11},{-189,6},{-171,16},{-169,6},{-181,0}});a.pop(hk);
 a.poly(B,{{-308,-163},{-368,-282},{-305,-288},{-165,-159}});
 a.poly(G,{{-272,-168},{-336,-298},{-279,-298},{-135,-167}});
 a.poly(R,{{-336,-298},{-279,-298},{-253,-274},{-324,-274}});
 a.text(L"07",-267,-236,28,W);
 a.poly(G,{{-35,-187},{-195,-247},{-149,-249},{145,-164}});
 a.box(B,-356,-174,80,63);a.box(G,-357,-169,77,21);
 for(int j=0;j<5;j++)a.box(K,-349+10*j,-174,4,62);
 if(t>11.65f)a.poly(Y,{{-356,-168},{-415.f-15*sin(t*51),-144},{-356,-122}},185);
 a.oval(B,167,-182,109,95);a.oval(0x82c9d9,168,-184,103,88);
 a.line(W,5,105,-239,143,-260,178);
 auto ps=a.push(174,-199,.81f);pilot(a,t);a.pop(ps);
 a.poly(B,{{-320,-186},{85,-205},{156,-172},{272,-184},{353,-164},{453,-125},{311,-102},{138,-74},{-174,-77},{-320,-110}});
 a.poly(L,{{-317,-181},{84,-200},{152,-165},{275,-179},{352,-160},{438,-126},{104,-110},{-217,-117},{-316,-138}});
 a.poly(0x7691aa,{{-316,-136},{438,-126},{300,-109},{129,-80},{-171,-82},{-316,-113}});
 a.poly(G,{{354,-159},{449,-126},{354,-115}});
 a.line(R,6,145,-146,317,-150);a.text(L"07",254,-126,28,B);
 a.poly(B,{{-242,-150},{113,-151},{79,-91},{-301,-64},{-365,-81}});
 a.poly(0x9ab6cd,{{-239,-147},{101,-147},{70,-99},{-303,-72},{-352,-81}});
 a.poly(W,{{-303,-96},{-283,-107},{-210,-79},{-241,-76}});
 a.poly(R,{{-352,-81},{-303,-95},{-242,-76},{-303,-72}});
 a.poly(B,{{129,-139},{169,-137},{143,-97},{114,-96}});
 a.pop(st);
 }
 void overlay(unsigned char* rgb,int w,int h)const;
 mutable int frameNo=0;
};

#include "scene.inc"


