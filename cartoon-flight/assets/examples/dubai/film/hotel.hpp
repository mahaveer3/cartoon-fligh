// The front faces +X. Heights in approximate metres, Y up.
enum Mat {Porcelain,BlueGlass,Fabric,Pearl,Steel,Gold,Deck,Dark,Aqua,Stone,Sand,Leaf,LeafLit,Trunk,City,City2,Tarmac,Light,Boat,Wake,Red,Roof,Pool,Wave,Line,Pad,Beach,Dune,Grass,Walk,Road,Canopy,Coral,Marina,Timber,Hull,Sails,Turq,Flora,Stucco,Apricot,BeachGlass,PoolBlue,Trim,Window1,Window2,Window3,Window4,Chrome,Crown,Ember,Swash,Board,Asphalt};
struct Hotel:Scene{
 float front(float y){return 44.f+.207f*y-.00178f*y*y;}
 float width(float y){return 46.f+.125f*y-.0011f*y*y;}
 V corner(float h,float s){return {front(h),h,s*width(h)};}
 V arc(float y,float s){
  if(y<210)return corner(y,s)+V{-24,0,5*s};
  return mix(corner(210,s)+V{-24,0,5*s},V{-40,271,s*3},(y-210)/61);
 }
 void tower(){
  // Two wings, each with double-height window ribbons and bright slab edges.
  for(float s:{-1.f,1.f}){
   auto pt=[&](float h,int i){
    V a=corner(h,s);
    if(i==0)return V{-43,h,s*6};
    if(i==1)return V{-38,h,s*13};
    if(i==2)return a+V{-10,0,0};
    if(i==3)return a;
    if(i==4)return a+V{0,0,-s*17};
    return V{front(h)-.12f,h,0};
   };
   for(int j=0;j<28;j++){
    float h=7+j*7.6f;
    for(int k=0;k<5;k++){
     auto band=[&](float y,float b,int m){face(pt(y,k),pt(y,k+1),pt(b,k+1),pt(b,k),m);};
     band(h,h+.92f,Pearl);band(h+.92f,h+7.6f,BlueGlass);
     if(k!=4)beam(pt(h+.7f,k),pt(h+.7f,k+1),.24f,Porcelain,-1,5);
    }
    for(int k:{1,2,3,4})beam(pt(h,k),pt(h+7.6f,k),k==4?.66f:.33f,Porcelain);
   }
   for(int k=0;k<5;k++){
    mat=Roof;tri({-19,219.8f,0},pt(219.8,k),pt(219.8,k+1));
    beam(pt(219.8,k),pt(219.8,k+1),.58f,Pearl);
   }
   // Curved white outer spine and three paired cable braces.
   for(int i=0;i<54;i++){
    float y=6+i*4.9f;
    beam(arc(y,s),arc(y+4.9f,s),2.28f,Porcelain,-1,10);
   }
   auto rear=[&](float h){return V{-43,h,s*(12-.032f*h)};};
   beam(rear(6),rear(272),4.1f,Pearl,2.3f,12);
   for(float h:{10.f,73.f,136.f,199.f}){
    V a=arc(h,s),b=rear(h);
    beam(a,b,1.12f,Porcelain);
    beam(a+Y*1.72f,b,1.15f,Pearl,.48f);
    if(h<190)for(float offset:{8.f,14.f}){
     V e=arc(h+63,s);
     V from=mix(rear(h),a,.1f)+Y*.9f;
     V to=mix(e,rear(h+63),.09f)+Y*(offset-10);
     beam(from,to,.33f,Porcelain,-1,5);
    }
   }
   face({-42,219,s*8},{-30,219,s*7},{-37,263,s*4},{-42,272,s*3},Pearl);
  }
  // Double-curvature fabric with ribs running across the atrium.
  auto sail=[&](float u,float h,float t){
    float w=width(h)-17;
    return V{front(h)+(.55f+10.5f*(1-u*u))+2.15f*sinf(pi*t)*(1-.67f*u*u),h,u*w};
  };
  for(int i=0;i<13;i++){
   float h=9+15*i;
   for(int j=0;j<12;j++)for(int k=0;k<20;k++){
    float a=j/12.f,b=(j+1)/12.f,u=k/10.f-1;
    face(sail(u,h+15*a,a),sail(u+.1f,h+15*a,a),sail(u+.1f,h+15*b,b),sail(u,h+15*b,b),Fabric);
   }
  }
  // Crown and signal mast
  beam({-42,7,0},{-42,272,0},7.1f,Porcelain,5.f,14);
  beam({-42,272,0},{-42,321,0},1.25f,Pearl,.48f);
  beam({-42,320.6,0},{-42,321.3,0},.7f,Red);
  for(int i=0;i<6;i++){
   float y=220+8*i;beam({-29,y,0},{-30,y+8,0},1.1f,Porcelain);
   beam({-39,y,0},{-29,y,0},.8f,Porcelain);
  }
  // Cantilever restaurant and glazed end caps
  // Helideck railing and maintenance landing
  for(int side:{-1,1}){
   for(int i=0;i<13;i++){
    V p={12+1.64f*i,211.6f,3.8f*side};
    beam(p,p+Y*1.15f,.075f,Steel,-1,5);
   }
   for(float h:{211.96f,212.7f})beam({12,h,side*3.8f},{32,h,side*3.8f},.075f,Porcelain,-1,5);
   beam({13,210,side*5.f},{36,210,side*5.f},.61f,Steel);
  }
  box({21.7f,211,0},{24,1.25,8},Pearl);
  for(float z:{-2.8f,2.8f})box({22,211.66f,z},{21,.05f,.14f},Light);
  box({-61,202,0},{39,5,14},Steel);
  disk({-75,201,0},8,35,1.5,Porcelain);disk({-75,202.5,0},7.5,34.5,5.4,BlueGlass);
  disk({-75,207.9,0},9,36,.95,Pearl);
  // Roof helipad, flared underside, fine painted markings in the material shader
  for(int s:{-1,1}){
   beam({18,199,s*9.f},{43,210,s*6.f},1.38f,Porcelain);
   beam({14,210,s*6.f},{44,210,s*6.f},1.25f,Pearl);
  }
  beam({44,205,0},{44,211,0},3.7f,Pearl,13.7f,48);
  disk({44,210.8,0},14.4,14.4,.76,Porcelain);
  disk({44,211.27,0},14.44,14.44,.17f,Gold);
  disk({44,211.56,0},14,14,.12,Pad);
  for(int i=0;i<36;i++){float u=2*pi*i/36;V p={44+14.1f*cosf(u),211.6f,14.1f*sinf(u)};
   beam(p,p+Y*.28f,.175f,i%3?Light:Red,-1,5);
   float w=u+2*pi/36;
   V q={44+14.1f*cosf(w),211.6f,14.1f*sinf(w)};
   V e=p+V{1.0f*cosf(u),.04f,1.0f*sinf(u)},g=q+V{cosf(w),.04f,sinf(w)};
   beam(e,g,.057f,Steel,-1,4);beam(p,e,.065f,Steel,-1,4);
   for(int n=1;n<=2;n++)beam(mix(p,e,n/3.f),mix(q,g,n/3.f),.023f,Steel,-1,4);}
 }
};
