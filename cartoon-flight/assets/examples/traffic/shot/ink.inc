// Camera-facing ink cels. World-space anchors, all curves measured in head radii.
struct Cel{
 struct P {float x,y;P operator+(P b)const{return{x+b.x,y+b.y};}P operator*(float s)const{return{x*s,y*s};}};
 int W,H;std::vector<int> pix;std::vector<float> iz;
 float lightSide=0,envShade=0;bool cabin=false;float ox,oy,r,z,tilt=0,lean=0;bool head=false;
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
  bool cop=kind==1,kid=kind==2,driver=kind==0;
  cabin=!cop;float turn=cop&&!seated?e(t,255,269):0,reach=e(t,282,297);
  float wave=e(t,208,220)*(1-e(t,232,244));
  lean=driver?-.18f+.022f*sinf(t*.19f):kid?.108f-.092f*reach:.012f*sinf(t*.21f);
  head=false;
  if(cop){
    for(float j:{-1.f,1.f}){
     P shoe={j*31,336};pen({j*30,205},shoe,9);
     dot(shoe.x+4*turn,336,13,6,ink);
    }
    float raise=e(t,230,242)*(1-e(t,249,258));
    arc({-58,117},{-97,144},{-116,161-54*raise},{-64-43*raise,203-180*raise},9);
    arc({54,122},{92,164},{108,169-wave*31},{100+15*wave,197-wave*150},9);
    dot(100+15*wave,197-wave*150,7,8,ink);
  }else{
    for(float j:{-1.f,1.f}){
     P knee={j*69+(kid?115.f:-117.f),251};
     pen({j*40,215},knee,14);pen(knee,knee+P{kid?45.f:-45.f,83},13);
    }
  }
  int shirt=cop?0xd1e738:kid?0xd62822:0xa9c9eb;
  dot(0,155,driver?63:79,kid?108:100,ink);
  dot(0,155,driver?57:73,kid?102:94,shirt);
  if(cop){
   shape({{-57,85},{53,85},{76,216},{-76,216}},0xc7df2b,6);
   for(float y:{154.f,187.f})shape({{-65,y},{65,y},{68,y+12},{-68,y+12}},0xf2eee0,2);
   pen({turn*43,99},{turn*51,216},3);
   shape({{-14+turn*40,95},{14+turn*40,95},{turn*42,117}},white,3);
   if(turn>.4f){
    float touch=e(t,258,269);
    arc({-42,108},{-50,135},{-48,194},{-36,211},9);
    arc({-39,174},{-14,181},{32,189},{37+72*touch,198-71*touch},10);
    dot(37+72*touch,198-71*touch,7,7,ink);
   }
  }else if(driver){
   shape({{-43,91},{-8,95},{-25,126},{-51,114}},0xbad7f5,3);
   shape({{-12,97},{25,87},{21,124},{1,116}},0xbad7f5,3);
   shape({{-22,95},{-4,96},{-10,112},{-14,217},{-28,229},{-36,218},{-22,112}},0x993343,5);
   pen({-18,108},{-29,208},2,0xf18b85);
   arc({37,114},{48,134},{48,183},{38,216},16);
   pen({38,216},{-24,228},14);dot(-25,228,10,8,ink);
   for(int i=0;i<4;i++)dot(-3,133+i*19,1.8,1.8,ink);
  }else{
   float u=e(t,282,295);
   P hand={60-108*u,109+77*u+8*sinf(u*pi)+3*sinf(2*pi*e(t,295,299))};
   if(u>0){
    pen({64,83},hand+P{2,6},23,0x801f27);
    pen({67,204},hand+P{0,6},16,0x81161c);
    pen({63,77},hand,20,navy);pen({68,199},hand,13,navy);
    pen({58,81},hand,2,0x463e46);
    shape({{hand.x-6,hand.y-7},{hand.x+12,hand.y-6},{hand.x+11,hand.y+6},{hand.x-7,hand.y+5}},0xdad3bd,3);
   }
   P elbow={-99+7*u,153+20*u};pen({-64,108},elbow,13);hand=hand+P{-31*e(t,295,299),-18*e(t,295,299)};pen(elbow,hand,13);
   dot(hand.x,hand.y,8,9,ink);
   pen({61,108},{88,184},11);
   pen({-48,240},{-48,196},13,0x2e2730);
   shape({{-60,190},{-38,190},{-38,212},{-60,212}},0x484049,4);
   pen({-55,194},{-43,194},4,0xc63836);
   if(u>.92f){shape({{-58,180},{-38,180},{-37,192},{-58,192}},0xd7c8af,3);pen({-53,185},{-43,185},3,ink);}
  }
  // Features rotate on a rigid circular contour. No nonuniform projection.
  head=true;
  tilt=driver?.067f+.041f*sinf(t*.166f)-.082f*e(t,34,43):kid?-.38f*(1-e(t,279,292))+.025f*sinf(.6f*t):.105f*sinf(.22f*t);
  dot(0,0,100,100,ink);dot(1,-.6,93,93,soft);dot(5,-5,88.5,88.5,white);
  float blink=1;for(float b:{36.f,58.f,222.f,259.f,291.f})blink*=sat(fabsf(t-b)/1.65f);
  if(driver){
   auto hair=curve({-85,-42},{-61,-119},{57,-128},{89,-36});
   hair.insert(hair.end(),{{97,-7},{74,-6},{62,-10},{42,-44},{25,-50},{5,-67},{-17,-54},{-54,-53}});
   shape(hair,0x5e4739,5);
   arc({-70,-55},{-39,-82},{-7,-68},{6,-82},3);
   arc({6,-81},{20,-76},{22,-67},{40,-65},3);
   arc({-48,-74},{-22,-91},{-8,-77},{-1,-88},2,0xad8768);
   float sy=-48+12*e(t,32,62);
   shape({{-54,sy-14},{-62,sy-2},{-62,sy+6},{-57,sy+10},{-49,sy+9},{-46,sy+2}},0xa7d1f7,3);
   dot(-57,sy,2,4,white);
  }else{
   if(cop)shape({{-91,-34},{-81,-65},{69,-74},{88,-47},{61,-52},{57,-29},{9,-43},{-50,-48},{-56,-19}},0x766551,4);
   int cap=kid?0x3557a9:0xf3efdb;
   auto top=curve({-95,-90},{-78,-111},{74,-107},{95,-89});
   top.insert(top.end(),{{80,-58},{-77,-58}});shape(top,cap,6);
   arc({-80,-88},{-22,-101},{48,-96},{77,-91},3,kid?0x6486cb:0xffffff);
   if(kid)arc({-26,-99},{-31,-88},{-28,-76},{-29,-62},2);
   arc({-81,-60},{-30,-64},{43,-58},{84,-60},11,ink);
   if(cop){arc({-79,-68},{-24,-64},{32,-66},{79,-68},4,0xcaa353);
    dot(turn*65,-61,10,12,ink);dot(turn*65,-61,6,8,0xf8ca37);}
   else{dot(33,-64,23,12,ink);arc({-69,-85},{-48,-92},{-38,-87},{-30,-90},2,0x718ed3);for(int i=0;i<5;i++)dot(17+7*i,-64,1.8,1.8,white);}
  }
  if(turn>.82f){
    shape({{-92,-41},{-77,-59},{68,-59},{54,-27},{53,-6},{39,1},{34,-25},{-64,-28},{-88,-13}},0x726158,4);
    arc({-74,-44},{-40,-53},{14,-50},{52,-43},2,0x998774);
    arc({47,-18},{27,-28},{26,6},{43,9},4);
    arc({39,-12},{31,-8},{40,3},{41,0},2);
    arc({75,-18},{81,-21},{85,-21},{88,-15},4);return;
  }
  float shift=driver?-13.f:kid?5.f:turn*69;
  for(float j:{-1.f,1.f}){
   float x=shift+j*(driver?24.f:25.f)*(1-turn*.6f);
   if(driver){
    arc({x-j*17,-27},{x-j*9,-35},{x+j*8,-40},{x+j*17,-38},6);
    if(blink<.1){pen({x-15,0},{x+15,1},4);continue;}
    dot(x,-5,19,20*blink,ink);dot(x,-5,14.5,15.5*blink,0xfffcf4);
    dot(x-3-4*e(t,27,32),-5+7*blink,3.6,3.7*blink,ink);
   }else{
    float a=(kid?1.f:.7f);
    shape({{x-j*18,-26},{x+j*16,-37*a-4},{x+j*21,-34*a},{x-j*14,-20}},ink,2);
    arc({x-13,-12},{x-3,-16},{x+10,-14},{x+13,-12},4);
    if(blink>.1f){dot(x+2*sinf(t*.33f),-5,8,11*blink,ink);dot(x+2,-8,1.8,1.8,white);}
   }
  }
  if(driver){
   arc({-24,33},{-19,34},{-21,18},{-15,29},4.6);
   arc({-15,29},{-8,39},{-9,17},{-3,30},4.6);pen({-3,30},{1,33},4.3);
  }else if(cop&&t>208&&t<231){dot(shift,30,14,9,ink);dot(shift,34,9,3,0xe57568);}
  else arc({shift-8,31},{shift-4,23},{shift+6,24},{shift+8,31},4);
 }
};

