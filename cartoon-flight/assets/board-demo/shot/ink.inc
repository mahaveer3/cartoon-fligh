// Camera-facing ink cels. World-space anchors, all curves measured in head radii.
struct Cel{
 struct P {float x,y;P operator+(P b)const{return{x+b.x,y+b.y};}P operator*(float s)const{return{x*s,y*s};}};
 int W,H;std::vector<int> pix;std::vector<float> iz;
 float bodyShade=0,side=0;float lightSide=0,envShade=0;bool cabin=false;float ox,oy,r,z,tilt=0,lean=0;bool head=false;
 static constexpr int ink=0x251c28,white=0xfcf6ef,soft=0xe2dfdf,navy=0x191826;
 Cel(int w,int h):W(w),H(h),pix(W*H,-1),iz(W*H,0){}
 P map(P p){
  if(head)p={p.x*cosf(tilt)-p.y*sinf(tilt),p.x*sinf(tilt)+p.y*cosf(tilt)};
  else p.x+=lean*p.y;
  return {ox+p.x*r,oy+p.y*r};
 }
 void fill(std::vector<P> q,int color){
  float a=H,b=0;for(auto &p:q){p=map(p);a=std::min(a,p.y);b=std::max(b,p.y);}
  std::vector<float> xs;xs.reserve(12);
  for(int y=std::max(0,int(ceilf(a)));y<=std::min(H-1,int(b));y++){
   xs.clear();P u=q.back();
   for(P v:q){if((u.y>y)!=(v.y>y))xs.push_back(u.x+(y-u.y)*(v.x-u.x)/(v.y-u.y));u=v;}
   std::sort(xs.begin(),xs.end());
   for(int j=1;j<xs.size();j+=2){
    int l=std::max(0,int(ceilf(xs[j-1]))),h=std::min(W-1,int(xs[j]));
    for(int x=l;x<=h;x++){float u=(x-ox)/(100*r),v=(y-oy)/(100*r);
      float edge=sat((u*u+v*v-.29f)*1.43f);
      float shade=head?.15f*edge+.094f*sat(v-u*lightSide)+.144f*(1-e(v+.13f*u,-.57f,-.35f)):
       .23f*(1-e(v,.87f,1.24f))+.14f*sat(-u*lightSide+.29f)+.13f*e(v,1.94f,2.42f);
      shade+=envShade*(.11f+.14f*e(v+.33f*u,-.19f,.65f));
      if(cabin){
       float sun=e(u*lightSide-.41f*v,-.28f,.28f);
       shade+=.08f*e(v+.33f*u,.23f,.65f)-.093f*sun;
       shade=std::max(.014f,shade);
      }
      if(!head){
       float a=u-lean*v;
       float fold=e(fabsf(a),.33f,.72f);
       float chin=1-e(v+.22f*side*a+.46f*a*a,.98f,1.39f);
       float cast=e(-side*a+.085f*v,.12f,.37f);
       shade=.045f+.34f*chin+.15f*fold+.22f*cast+.19f*bodyShade+.13f*e(v,2.08f,2.65f);
       shade+=.017f*cosf(102*a)+.018f*sinf(115*v);
       shade=std::min(shade,.68f);
      }else shade+=.08f*e(-side*u+.35f*v,.17f,.89f);
      if(color==ink)shade*=.38f;
      int red=(color>>16)*(1-shade),g=((color>>8)&255)*(1-shade*.91f),b=(color&255)*(1-shade*.67f);
      pix[y*W+x]=(red<<16)|(g<<8)|b;iz[y*W+x]=z;}
   }
  }
 }
 void dot(float x,float y,float a,float b,int c){
  std::vector<P> q;int n=a>50?120:32;
  for(int i=0;i<n;i++){float f=2*pi*i/n;q.push_back({x+a*cosf(f),y+b*sinf(f)});}fill(q,c);
 }
 void pen(P a,P b,float w,int c=ink){
  float dx=b.x-a.x,dy=b.y-a.y;P n=P{-dy,dx}*(w*.5f/sqrtf(.0001f+dx*dx+dy*dy));
  fill({a+n,b+n,b+n*(-1),a+n*(-1)},c);
  dot(a.x,a.y,w*.5,w*.5,c);dot(b.x,b.y,w*.5,w*.5,c);
 }
 void line(std::vector<P> q,float w,int c=ink,bool closed=false){
  for(int i=1;i<q.size();i++)pen(q[i-1],q[i],w,c);
  if(closed)pen(q.back(),q.front(),w,c);
 }
 void shape(std::vector<P> q,int c,float w=4){fill(q,c);line(q,w,ink,true);}
 std::vector<P> curve(P a,P b,P c,P d){
  std::vector<P> q;for(int i=0;i<=16;i++){float v=i/16.f,u=1-v;q.push_back(a*(u*u*u)+b*(3*u*u*v)+c*(3*u*v*v)+d*(v*v*v));}return q;
 }
 void arc(P a,P b,P c,P d,float w,int col=ink){line(curve(a,b,c,d),w,col);}
 void draw(const Camera &v,V anchor,int kind,float size,float t,bool seated){
  V p=v.view(anchor);if(p.z<.16f)return;P center={v.proj(p).x,v.proj(p).y};
  r=size*v.f/p.z/100;ox=center.x;oy=center.y;z=1/p.z;
  if(ox<-190*r||ox>W+190*r||oy<-400*r||oy>H+150*r)return;
#include "style.inc"
