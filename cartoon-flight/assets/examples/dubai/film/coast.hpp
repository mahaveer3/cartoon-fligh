struct Coast: Hotel{
 void palm(V p,int seed){
  float h=6+5*rnd(seed);V top=p+V{rnd(seed+1)*2,h,rnd(seed+2)*2};
  beam(p,top,.32,Trunk,.18,5);
  for(int i=0;i<12;i++){
   float a=i*2.4f+seed;V d={cosf(a),0,sinf(a)},t=cross(d,Y)*.62f;
   V b=top+d*1.8f+Y*(1+1.3f*rnd(seed+i*77)),c=top+d*(3.3f+rnd(i+seed*18))+Y*(i%2?-.75f:.54f);
   mat=i%2?Leaf:LeafLit;tri(top,b+t,b-t);tri(c,b+t,b-t);
  }
 }
 void build(){
  tower();
  disk({0,-4,0},104,91,8,Stone);
  disk({0,4,0},103,90,1.4,Sand);disk({0,5.4,0},100,87,1,Porcelain);
  disk({0,6.4,0},70,64,3,BlueGlass);
  disk({0,9.4,0},71,65,1,Pearl);
  disk({0,10.4,0},68,61,.2,Roof);
  for(int i=0;i<60;i++){
   float a=i*pi/30;
   if(fabsf(sinf(a))>.215f&&rnd(i)<.84f)palm({87*cosf(a),6.4f,76*sinf(a)},28*i);
   V p={102*cosf(a),5.2f,90*sinf(a)};
   beam(p,p+Y*1.2f,.27f,Light,-1,4);
  }
  // Road bridge and street lamps
  box({222,5,0},{264,1.55,14},Pearl);
  box({222,5.84,0},{264,.18,12},Tarmac);
  for(int j=0;j<16;j++){
   float x=105+j*16;
   for(float s:{-1.f,1.f}){
    beam({x,-1,s*4},{x,4.4f,s*4},1.1f,Stone,1.5f);
    beam({x,6,s*6},{x,9.5,s*6},.1f,Steel,-1,4);beam({x,9.5,s*6},{x,10,s*5},.14f,Light);
    box({x,6.2f,s*6.4f},{16,.68,.34},Porcelain);
   }
   box({x,5.96f,0},{5,.02f,.17f},Light);
  }
  // Seaward pool terrace and rows of cabanas
  disk({-126,-1,0},75,72,4,Stone);
  disk({-126,3,0},75,72,.7f,Sand);
  disk({-141,3.75f,0},42,54,.1f,Pool);
  for(int i=-5;i<=5;i++){
   float z=i*10.f;
   box({-184+z*z*.011f,5,z},{6,2.8f,7},Pearl);
   box({-184+z*z*.011f,6.6f,z},{7,.5,8},Roof);
  }
  waterfront();
 }
 #include "waterfront.inc"
 void boat(float t){
  traffic(t);
  // Motor launch cutting across the opening water.
  V p={136-12*t,1.12f+.12f*sinf(t*4),260-8*t};
  V f=unit({-12,0,-8}),r=cross(f,Y);
  auto local=[&](float a,float y,float c){return p+f*a+Y*y+r*c;};
  for(float s:{-1.f,1.f}){
   V a=local(-7,0,2.45f*s),b=local(3,.15f,s*2.45f),c=local(9,.76,0);
   face(a,b,local(3,-1.6f,1.5f*s),local(-7,-1.45f,s*1.5f),Boat);
   face(b,c,local(8,-1,0),local(3,-1.6f,1.5f*s),Boat);
   face(a,b,c,local(-7,0,0),Sand);
   face(local(-4,.1,2*s),local(4,.15,2*s),local(1.4,1.8,1.6f*s),local(-4,1.8,1.6f*s),BlueGlass);
  }
  face(local(-4,2,2),local(2,2,2),local(2,2,-2),local(-4,2,-2),Boat);
  beam(p+Y*2,p+Y*4,.11f,Pearl);
 }
};
