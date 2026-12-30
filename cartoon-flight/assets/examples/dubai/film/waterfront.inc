// Coast, boulevard and beach. One shared spline keeps the promenade,
// beach furniture and trees on solid ground as the shoreline turns.
float coast(float z) {
 float a=fabsf(z);
 return 313+92*expf(-sq((z-560)/183))-64*expf(-sq((z-417)/162))+33*sinf(z*.005f)+12*sinf(z*.016f)-.047f*a
    -79*expf(-sq((a-760)/270)) - 210*smooth((a-1250)/960)
    - 420*smooth((a-2510)/740)-410*smooth((a-4600)/1050);
}
void shoreStrip(float z,float len,float a,float ha,float b,float hb,int m){
 float v=coast(z),w=coast(z+len);
 face({v+a,ha,z},{w+a,ha,z+len},{w+b,hb,z+len},{v+b,hb,z},m);
}
void grove(V p,int seed,float h) {
 float a=rnd(seed)*6.28f;
 V top=p+V{cosf(a)*h*.14f,h,sinf(a)*h*.14f};
 for(V n:{X,Z}) face(p-n*.34f,p+n*.34f,top+n*.19f,top-n*.19f,Trunk);
 for(int j=0;j<9;j++){
  float u=a+2.4f*j;
  V d={sinf(u),0,cosf(u)},k=cross(d,Y)*(h*.088f);
  V mid=top+(d*.22f+Y*(.06f+.16f*rnd(j+seed)))*h;
  V end=top+(d*(.39f+.1f*rnd(j*33+seed))+Y*(.22f*rnd(seed+j*11)-.16f))*h;
  mat=j%2?Flora:Leaf;tri(top,mid+k,mid-k);tri(end,mid-k,mid+k);
 }
}
void shadeTent(V p,int seed){
 int colour=seed%4==0?Coral:seed%3==0?Turq:Trim;
 V tip=p+Y*3.05f;
 for(int i=0;i<8;i++){
  float a=i*pi/4,b=(i+1)*pi/4;
  mat=(i%2==0)?colour:Trim;
  tri(tip,p+V{2.5f*cosf(a),2.12f,2.5f*sinf(a)},p+V{2.5f*cosf(b),2.12f,2.5f*sinf(b)});
 }
 face(p-Z*.11f,p+Z*.11f,tip+Z*.11f,tip-Z*.11f,Timber);
 for(float s:{-1.f,1.f}){
  V c=p+V{-2,.41f,s*1.38f};
  face(c-X*1.3f-Z*.53f,c-X*1.3f+Z*.53f,c+X*1.4f+Z*.53f+Y*.32f,c+X*1.4f-Z*.53f+Y*.32f,Trim);
 }
 // Long shadows in the direction away from the sunset
 V q=p+V{4,.13f,-3};
 face(q-X*1.6f,q-Z*2.3f,q+X*2,q+Z*2.2f,Dune);
}
void resort(int s){
 // A glazed, undulating waterfront hotel with horizontal balcony ribbons.
 auto point=[&](float u,float v,float offset){
  float z=855+223*u;
  float h=13+68*expf(-sq((u+.21f)/.57f))+16*u+20*sq(u);
  return V{364+44*u*u+14*v*v+offset,5+h*v,s*z};
 };
 for(int i=0;i<38;i++){
  float a=-1+i/19.f,b=a+1/19.f;
  for(int j=0;j<15;j++){
   float lo=j/15.f,hi=(j+1)/15.f;
   face(point(a,lo,0),point(b,lo,0),point(b,hi,0),point(a,hi,0),BeachGlass);
   face(point(a,hi,-2),point(b,hi,-2),point(b,hi,-2)+Y*.8f,point(a,hi,-2)+Y*.8f,Trim);
  }
  face(point(a,1,-3),point(b,1,-3),point(b,1,36),point(a,1,36),Chrome);
  for(float strip:{-2.f,9.f,21.f,35.f})
   face(point(a,1,strip)+Y*.35f,point(b,1,strip)+Y*.35f,point(b,1,strip+2)+Y*.35f,point(a,1,strip+2)+Y*.35f,Trim);
  if(i%5==0)face(point(a,1,0)+Y*.5f,point(a+.007f,1,0)+Y*.5f,point(a+.007f,1,35)+Y*.5f,point(a,1,35)+Y*.5f,Trim);
  face(point(a,0,0),point(b,0,0),point(b,0,0)-Y*4,point(a,0,0)-Y*4,Apricot);
  face(point(a,1,-3),point(b,1,-3),point(b,1,-3)-Y*2.7f,point(a,1,-3)-Y*2.7f,Trim);
  if(i%4==0)face(point(a,0,-3),point(a,1,-3),point(a+.005f,1,-3),point(a+.005f,0,-3),Chrome);
 }
 for(float u:{-1.f,1.f})face(point(u,0,0),point(u,1,0),point(u,1,40),point(u,0,40),BeachGlass);
}
void villa(V p,float w,float depth,float h,int seed){
 int m=seed%3?Stucco:Apricot;
 box(p+Y*(h*.5f),{w,h,depth},m);
 box(p+Y*(h+.42f),{w+2.3f,.94f,depth+2.3f},Trim);
 if(seed%4!=0) box(p+V{w*.13f,h+1.8f,0},{w*.48f,3,depth*.53f},m);
 if(seed%3==0)box(p+V{-.33f*w,.68f*h,-.34f*depth},{.26f*w,h*1.31f,depth*.26f},Apricot);
}
void dinghy(V p,float k){
 box(p+Y*k,{k*3.3f,k*1.7f,k*9.1f},Hull);
 box(p+Y*2.1f*k,{k*2.8f,k*1.25f,k*4.6f},BeachGlass);
 box(p+Y*2.84f*k,{k*3.3f,k*.34f,k*5},Trim);
}
void harbor(int s){
 // Hooked breakwater, berths and mast lines
 auto jetty=[s](float u){return V{216-264*sinf(u*2.04f),1.4f,s*(1135-390*(1-cosf(u*2.04f)))};};
 for(int i=0;i<42;i++){
  V a=jetty(i/42.f),b=jetty((i+1)/42.f),n=unit(cross(b-a,Y));
  face(a-n*6,b-n*6,b+n*6,a+n*6,Marina);
  for(float sign:{-1.f,1.f})
   face(a+n*(6*sign),b+n*(6*sign),b+n*(13*sign)-Y*2,a+n*(13*sign)-Y*2,Stone);
  if(i%2==1)box(a+Y*1.1f,{1,2.5,1},Light);
 }
 V end=jetty(1);
 disk(end-Y*2,24,24,3,Stone,18);
 disk(end+Y,20,20,4,BeachGlass,18);
 disk(end+Y*5,24,24,1.7f,Trim,18);
 beam(end+Y*6.6f,end+Y*15,19,Turq,.76f,18);
 for(int j=0;j<4;j++){
  float z=s*(667.f+j*85),x=coast(z)+8;
  box({x-72,1,z},{144,1.3,5},Timber);
  for(int i=0;i<10;i++){
   if(rnd(i*56+j)<.19f)continue;
   float xx=x-18-i*12;
   for(int side:{-1,1}){
    float scale=.95f+.83f*rnd(i*133+side*7+j*32);
    dinghy({xx,0,z+side*13},scale);
    if(i%3==0)beam({xx,0,z+side*13},{xx,16*scale,z+side*13},.21f,Chrome,-1,3);
   }
  }
 }
}
// A varied skyline, with podiums, stepped crowns, faceted glass and setbacks.
void highrise(float x,float z,float h,float w,int seed) {
 int m=Window1+seed%4;
 V o={x,3,z};float d=w*(.65f+.5f*rnd(seed*5));
 box(o+Y*11,{w*1.25f,22,d*1.22f},Apricot);
 if(seed%6==0){
  beam(o,o+Y*h,w*.58f,m,w*.44f,10);
  beam(o+Y*h,o+Y*(h+5),w*.46f,Chrome,w*.45f,10);
 }else{
  box(o+Y*(h*.5f),{w,h,d},m);
  if(h>105){
   for(float s:{-1.f,1.f}){
    V q=o+V{-.493f*w,h*.5f,s*.47f*d};
    box(q,{w*.088f,h+4,d*.068f},seed%2?Chrome:Crown);
   }
   if(seed%3==1){
    V v=o+Y*h;
    face(v-X*(w*.5f)-Z*(d*.5f),v-X*(w*.5f)+Z*(d*.5f),v-X*(w*.5f)+Z*(d*.5f)+Y*38,v-X*(w*.5f)-Z*(d*.5f)+Y*5,m);
    face(v-X*(w*.5f)-Z*(d*.5f),v-X*(w*.5f)-Z*(d*.5f)+Y*5,v+X*(w*.5f)-Z*(d*.5f)+Y*5,v+X*(w*.5f)-Z*(d*.5f),m);
    face(v-X*(w*.5f)+Z*(d*.5f),v-X*(w*.5f)+Z*(d*.5f)+Y*38,v+X*(w*.5f)+Z*(d*.5f)+Y*38,v+X*(w*.5f)+Z*(d*.5f),m);
    face(v-X*(w*.5f)+Z*(d*.5f)+Y*38,v-X*(w*.5f)-Z*(d*.5f)+Y*5,v+X*(w*.5f)-Z*(d*.5f)+Y*5,v+X*(w*.5f)+Z*(d*.5f)+Y*38,Chrome);
   }else if(seed%5==1){
    box(o+Y*h,{w*1.12f,5,d*1.1f},Crown);
    beam(o+Y*h,o+Y*(h+34),w*.45f,Chrome,1,8);
   }else{
    box(o+Y*(h+6),{w*.77f,13,d*.79f},Crown);
    if(seed%2==0)box(o+Y*(h+16),{w*.53f,11,d*.56f},Chrome);
   }
  }
 }
 if(seed%4==1&&h>140)beam(o+Y*h,o+Y*(h+69),2.8f,Chrome,1.8f,4);
}
void skyline(int s){
 for(int band=0;band<6;band++){
  for(int i=0;i<37;i++){
   int seed=band*421+i*17+(s>0?118:333);
   float z=2140+band*568+381*rnd(seed*48);
   float x=coast(z)+126+i*76+36*rnd(seed);
   float height=30+67*rnd(seed*7);
   float cluster=expf(-sq((x-28)/540))+expf(-sq((x-1230)/380));
   height+=(band>0?1:.26f)*cluster*powf(rnd(seed*21),1.55f)*308;
   height*=.46f+.54f*smooth((x+528)/512);
   if(s<0)height*=.89f;
   highrise(x,s*z,height,37+42*rnd(seed*67),seed);
  }
 }
 // Landmark spire, tapering setbacks and three wings.
 V o={-80,3,s*4590.f};
 if(s==1){
  for(int i=0;i<17;i++){
   float h=i*36.f,w=80-i*4.35f;
   beam(o+Y*h,o+Y*(h+38),w,Window2,w*.95f,9);
   for(int j=0;j<3;j++){
    float a=j*pi*2/3+.37f;
    V d={cosf(a),0,sinf(a)};
    if(i<14-j)beam(o+d*(w*.95f)+Y*h,o+d*(w*.92f)+Y*(h+39),w*.46f,Window1,w*.42f,6);
   }
   if(i%2==0)beam(o+Y*(h+34),o+Y*(h+37),w*1.03f,Chrome,-1,9);
  }
  beam(o+Y*612,o+Y*706,11,Chrome,4,7);
  beam(o+Y*706,o+Y*806,3.6f,Crown,.62f,5);
 }
}
void waterfront(){
 for(int i=-525;i<525;i++){
  float z=i*16.f;
  shoreStrip(z,16,-3,-.2f,9,.45f,Beach);
  shoreStrip(z,16,9,.45f,49,2,Beach);
  shoreStrip(z,16,49,2,58,2.15f,Walk);
  shoreStrip(z,16,58,2.15f,74,2.32f,Grass);
  shoreStrip(z,16,74,2.35f,93,2.65f,Road);
  shoreStrip(z,16,93,2.65f,120,3,Grass);
  shoreStrip(z,16,120,3,5300,3,Asphalt);
  if(abs(i)<125&&abs(i)>2){
    for(int j=0;j<2;j++){
     float a=z+8*j;
     grove({coast(a)+56+14*rnd(i*87+j),2,a},i*27+j,8+rnd(i*31+j)*8);
     if(abs(i)<82&&i%5!=1)shadeTent({coast(a)+28,1.22f,a},i+j);
    }
    if(abs(i)<48&&i%3!=0)grove({coast(z)+49,2,z},i*109,9);
    if(i%2==0)grove({coast(z)+102,3,z},i*138,14);
    if(i%2!=0)shadeTent({coast(z)+41,1.78f,z+4},i*9);
  }
 }
 for(int s:{-1,1}){
  skyline(s);
  for(int k=0;k<22;k++){
    float z=1570.f+k*43;
    for(int row=0;row<4;row++)
     villa({coast(s*z)+122+row*63,3,s*z},46,31,14+31*rnd(737*k+41*row),31*k+row);
  }
  if(s==1){
   resort(1);harbor(1);
   for(int k=0;k<6;k++){
    float z=694+62*k;
    V loc={coast(z)+119,4,z};
    disk(loc-Y*1.3f,29,27,1.46f,Trim,18);
    disk(loc+Y*.17f,26,25,.28f,PoolBlue,18);
    for(int a=0;a<9;a++)grove(loc+V{30*cosf(a*.7f),0,30*sinf(a*.7f)},k*16+a,10+5*rnd(a));
   }
  }else{
   for(int k=0;k<4;k++){
    float z=-455-167.f*k,x=coast(z)+145;
    V loc={x,3,z};
    villa(loc,83,118,35+k*4,2);
    for(float side:{-1.f,1.f}){
     V q=loc+V{-41,0,side*53};
     villa(q,26,24,47+4*k,3);
     beam(q+Y*(47.f+4*k),q+Y*(58.f+4*k),17,Apricot,1,4);
     beam(q+Y*(58.f+4*k),q+Y*(65.f+4*k),.66f,Chrome,.19f,4);
    }
    for(int j=0;j<3;j++){
     box(loc+V{-44,8.f+j*9,-1},{11,1.4f,86},Trim);
     for(int i=0;i<12;i++)box(loc+V{-48,12.f+j*9,-40.f+i*7},{1.55,9,1.7},Stucco);
    }
   }
   box({157,1,-967},{223,3.5,11},Marina);
   for(int j=0;j<10;j++)dinghy({64.f+j*17,0,-945},1.32f+rnd(j));
   for(float x:{66.f,150.f}){disk({x,1,-967},23,23,5,BeachGlass,24);beam({x,6,-967},{x,13,-967},26,Trim,2,16);}
  }
  for(int i=0;i<57;i++){
   float z=s*(66.f+38*i),street=coast(z);
   if(i%5!=0&&(i<9||i>27||(s==1&&i<14))){
    villa({street+127,3,z},38,29,9+17*rnd(i*37),i+6);
    if(i%4==0)disk({street+105,3,z+2},12,17,.8f,PoolBlue,12);
   }
   for(int j=0;j<7;j++){
    int r=i*59+j*79+18;
    float x=std::max(street+185,385.f)+j*69+13*rnd(r+1);
    if(s==1&&z>595&&z<1120&&x<485)continue;
    if(s==-1&&z<-365&&z>-1030&&x<street+227)continue;
    if(i>27&&j>0&&(i+j)%4==0)highrise(x,z,33+82*rnd(r+7),34+rnd(r+5)*18,r);
    else villa({x,3,z},37+21*rnd(r+15),26+rnd(r+3)*9,11+37*rnd(r*8),r);
   }
  }
 }
 // Approach to the island and planted turnaround.
 // Bends and overlapping piers support the bridge deck over the sand.
 for(int i=0;i<6;i++)box({305+9.f*i,1.75f,0},{10,4.8f,11},Stone);
 box({367,4,0},{68,2.6f,15},Tarmac);
 disk({384,5,0},20,20,.7f,Road,32);
 disk({384,5.7f,0},12,12,.6f,Grass,24);
 for(int i=0;i<8;i++)grove({384+9*cosf(i*pi/4),6.3f,9*sinf(i*pi/4)},i,8);
 for(float z:{-16.f,16.f})for(int i=0;i<5;i++)grove({347.f+i*10,3,z},i+42,13);
}
void traffic(float t){
 for(int i=0;i<7;i++){
  float u=fmodf(i*43+13*t,244);int s=i%2?1:-1;
  float x=107+(s>0?u:244-u);
  V p={x,6.57f,s*2.4f};
  box(p,{5.2f,1.12f,2.2f},i%3==0?Coral:Trim);
  box(p+Y*.74f,{3,.7f,2},Window1);
 }
 for(int i=0;i<61;i++){
  float s=i%2?1:-1,z=i*32-944+t*14*s;
  V p={coast(z)+83+4*s,3.02f,z};
  box(p,{2.2f,1.24f,5.6f},i%4?Trim:Coral);
  box(p+Y*.81f,{2,.7f,3.4f},BeachGlass);
 }
 for(int i=0;i<70;i++){
  float z=110+20*i+1.22f*t*(i%2?1:-1),x=coast(z)+13+35*rnd(i*13);
  V foot={x,.75f+(x-coast(z)-13)*.037f,z};
  beam(foot,foot+Y*1.64f,.3f,i%4?Coral:Timber,.32f,4);
  beam(foot+Y*1.64f,foot+Y*2,.24f,Timber,-1,4);
 }
 for(int i=0;i<5;i++){
  float z=(i%2?-1:1)*(445+184*i+t*3),x=-110-48.f*i+74*sinf(i*4.7f)+t*4;
  V p={x,0,z};
  dinghy(p,1.55f);
  float a=26+4*rnd(i);
  beam(p,p+Y*a,.22f,Chrome,-1,4);
  mat=Sails;tri(p+Y*a,p+Y*5,p+V{-7,6,-11});
  mat=i%2?Coral:Trim;tri(p+Y*(a*.84f),p+Y*5,p+V{6,6,8});
 }
}

