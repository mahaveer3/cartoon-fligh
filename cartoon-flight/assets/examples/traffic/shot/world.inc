void building(float x,float z,float w,float d,float h,int m){
  box({x,h/2,z},{w,h,d},m);
  box({x,h,z},{w+.34f,.43f,d+.34f},CURB);
  if(m==TOWER){
   if(int(x+z)%3==0){
    box({x,h+1.77f,z},{w*.73f,3.42f,d*.69f},TOWER);
    box({x,h+3.61f,z},{w*.745f,.32f,d*.71f},STEEL);
    beam({x,h+3.8f,z},{x,h+8,z},.14,STEEL,.044f,5);
   }
  }
  if(m!=TOWER){
   int style=abs(int(x*5+z*3))%4;
   box({x,h-.28f,z},{w+.52f,.128f,d+.52f},style==1?STEEL:CREAM);
   if(m==AQUA||m==BRICK||m==APRICOT){
    for(float sign:{-1.f,1.f}){
     float front=z+sign*(d*.5f+.097f);
     for(int i=-1;i<=1;i++){
       V q={x+i*(w*.48f),h*.5f,front};
       box(q,{.25f,h,.21f},m==BRICK?BROWN:CREAM);
       box(q+Y*(h*.5f),{.51,.53,.37},CREAM);
     }
     if(style==1||m==AQUA){
      for(int j=1;j*3.19f<h-1;j++){
       V q={x-w*.233f,3.19f*j,front+sign*.49f};
       box(q,{w*.33f,.135,1.18},CREAM);
       box(q+Y*.485f+Z*(sign*.574f),{w*.32f,.855,.064},GLASS);
       box(q+Y*.928f+Z*(sign*.574f),{w*.34f,.074,.077},STEEL);
       for(int i=-2;i<=2;i++)box(q+Y*.485f+Z*(sign*.604f)+X*(w*i*.08f),{.042,.901,.055},STEEL);
      }
     }
    }
   }
   if(style==0&&h>8){
    V c={x+w*.19f,h,z-d*.23f};
    for(float a:{-1.f,1.f})for(float b:{-1.f,1.f})beam(c+V{a*.85f,0,b*.85f},c+V{a*.85f,1.52f,b*.85f},.091,STEEL);
    beam(c+Y*1.43,c+Y*4.1,1.48,BROWN,-1,20);
    for(float i:{1.46f,2.04f,3.57f,4.09f})beam(c+Y*i,c+Y*(i+.095f),1.52,STEEL,-1,20);
    beam(c+Y*4.15,c+Y*5.33,1.71,STEEL,.08,20);
   }
   if(h>6)for(float sign:{-1.f,1.f}){
    float front=z+sign*(d*.5f+.04f);
    for(int i=-2;i<=2;i++){
     float X0=x+i*w*.177f;
     box({X0,1.32f,front},{w*.152f,2.53,.14},GLASS);
     box({X0,2.76f,front+sign*.42f},{w*.174f,.13,.99},i%2?WHITE:(m==AQUA?GREEN:RED));
     box({X0,2.63f,front+sign*.9f},{w*.174f,.22,.07},i%2?WHITE:(m==AQUA?GREEN:RED));
    }
    if(m==BRICK||m==AQUA)for(int k=1;k*3.19f<h-1;k++){
     V b={x+w*.2f,k*3.19f,front+sign*.54f};
     box(b,{3.65,.13,1.14},STEEL);
     beam(b-X*1.8+Y*.85+Z*(sign*.52),b+X*1.8+Y*.85+Z*(sign*.52),.038,BLACK);
     for(int i=-6;i<=6;i++){V p=b+X*(i*.3f)+Z*(sign*.52);beam(p,p+Y*.87,.022,BLACK,-1,4);}
     if(k>1)for(float s:{-.36f,.36f})beam(b+Z*s-X*1.48,b+Z*s+X*1.48-Y*3.19,.075,STEEL,-1,4);
    }
   }
   for(int floor=1;floor*3.19f<h;floor++){
    box({x,floor*3.19f,z},{w+.12f,.101f,d+.12f},floor%3==0?CURB:m);
   }
   if(h>7){
    for(int side:{-1,1}){
      V q{x+side*(w*.5f+.11f),2.69f,z};
      box(q,{.4f,.26f,d*.82f},STEEL);
      for(int j=-2;j<=2;j++)box(q+Z*(j*d*.142f)-Y*1.38f,{.179f,2.49f,d*.125f},GLASS);
      for(int i=0;i<4;i++){V r={x+side*w*.26f,h+.52f,z+d*(i*.136f-.23f)};
       box(r,{1.14,.98,1.22},STEEL);disk(r+Y*.49,.44,.44,.055,RUBBER,12);}
    }
   }
   box({x-1,h+.57f,z+2},{w*.33f,1.2f,d*.27f},LOT);
   box({x-1,h+1.21f,z+2},{w*.35f,.14f,d*.28f},WHITE);
   beam({x+2,h,z-2},{x+2,h+1.7f,z-2},.21,STEEL);
   if(int(x+z)%4==0){beam({x,h,z},{x,h+4,z},1.6,BROWN);beam({x,h+4,z},{x,h+5,z},1.74,STEEL,.07);}
  }
 }
 void lamp(float x,float z){
  beam({x,0,z},{x,7,z},.07,STEEL);beam({x,7,z},{x,7,z+2.8f},.059,STEEL);
  box({x,7,z+2.9f},{.38,.14,1},RUBBER);
 }
 void build(){
  box({-38,-.19,0},{430,.28,386},ROAD);
  int mats[]={BRICK,APRICOT,AQUA,CREAM,BRICK,APRICOT};
  for(int i=-9;i<=8;i++)for(int j=-7;j<8;j++){
   float x=i*20.f,z=j*18.f;
   if((x>=-159&&x<=60&&z>=-54&&z<=81)||rnd(i*13+j)<.45)continue;
   float h=6+15*rnd(i*55+j)+20*rnd(j-i);
   building(x,z,13+5*rnd(j),14,h*(.52f+.55f*rnd(j*51+i)),TOWER);
  }
  for(int i=-4;i<=3;i++){
   building(i*17-30,-67,16,13,3.6f+2*rnd(i),i%2?BRICK:CREAM);
   building(i*17-30,67,16,14,15+13*rnd(i+144),mats[i+4<6?i+4:4]);
  }
  for(int j=0;j<5;j++){
   building(26,16*j-21,13,15,13+6*rnd(j),j%2?BRICK:APRICOT);
   building(-20-17*j,52,16,13,11+7*rnd(38+j),mats[j]);
   if(j==2)building(-21-17*j,14,15,14,11+4*rnd(j+644),mats[j]);
   if(j>0)building(-24-17*j,-8,15,18,8+6*rnd(j+432),mats[4-j]);
  }
  building(-35,8,10,11,7,BRICK);
  building(-36,18,11,9,6,BRICK);
  building(-26,1,13,6,10,APRICOT);
  building(-115,12,12,9,16,TOWER);building(-132,54,10,8,24,TOWER);building(-90,14,15,16,9.6,AQUA);
  // Glazed bays and deep piers on the checkpoint corner
  for(int i=0;i<6;i++){
   float x=-96.36f+i*2.54f;
   box({x,4.74,22.26},{.23,9.48,.56},AQUA);
   for(int j=0;j<3;j++){
    V p={x+1.21f,1.69f+j*3.11f,22.16f};
    box(p,{1.78,2.54,.19},BLACK);
    box(p+Z*.109,{1.59,2.41,.028},j==2&&i%2?CREAM:GLASS);
    box(p+Z*.165,{.054,2.42,.061},STEEL);
    box(p+Z*.17+Y*.49,{1.66,.065,.07},CREAM);
    box(p+Z*.26-Y*1.31,{2.13,.11,.51},CREAM);
   }
  }
  for(int i=0;i<5;i++)box({-82.29,4.78,8.5f+i*3.18f},{.52,9.56,.27},AQUA);
  building(-102,12,8,18,12,CREAM);
  building(-122,8,9,11,26,BRICK);
  building(-138,14,11,14,33,TOWER);
  beam({-138,33,14},{-138,39,14},6.64,STEEL,.12,4);
  building(-154,16,10,9,42,TOWER);
  building(-175,35,6,7,44,TOWER);
  building(-140,59,9,8,29,APRICOT);
  
  building(-69,14,13,14,11,APRICOT);
  
  building(-21,-6,9,10,23,TOWER);
  building(-17,-18,10,11,19,TOWER);
  for(float z:{-21.2f,-18.1f,-15.0f})box({-11.89,9.5f,z},{.24,19,.25},CREAM);
  for(int i=0;i<8;i++)box({-11.86f,2.2f*i,-18},{.32,.17,11.31},CREAM);
  building(-44,-31,15,14,14,BRICK);
  building(-62,-32,17,15,9,CREAM);
  building(-80,-31,13,14,17,APRICOT);
  building(-154,37,6,8,17,TOWER);
  beam({-154,17,37},{-154,21,37},3.7,STEEL,.11,4);
  building(-164,27,7,7,38,TOWER);
  building(-86,0,19,11,14,CREAM);
  for(int i=0;i<8;i++){
   float z=7+i*1.94f;
   box({-82.43f,.92,z},{.3,1.89,1.67},GLASS);
   box({-82.16f,2.55,z},{.84,.13,1.97},i%2?CREAM:GREEN);
  }
  for(int i=0;i<8;i++)for(int j=0;j<3;j++){
   float x=-96.4f+i*1.82f,y=2.91f+j*3.21f;
   box({x,y,22.19},{1.1,.12,.36},WHITE);
   if(i%3==0&&j>0){
    box({x,y+.36f,22.55},{.91,.67,.46},CURB);
    for(int k=-3;k<=3;k++)box({x+k*.105f,y+.36f,22.8},{.035,.46,.032},STEEL);
   }
  }
  for(int j=0;j<9;j++){
   float x=-46-j*7.3f;
   for(float side:{-1.f,1.f}){
    V p={x,.11f,33+side*9.6f};
    box(p+Y*.39,{1.92,.78,.65},CREAM);
    for(int k=-2;k<=2;k++)egg(p+V{k*.37f,.812f,.01},{.39f,.52f+rnd(j+k)*.31f,.44f},k%2?LEAF:GREEN,8);
    if(j%2==0){beam(p+X*2,p+X*2+Y*2.36,.035,STEEL);
     box(p+X*2+Y*2.35,{.056,.53,.58},WHITE);box(p+X*2.04f+Y*2.36,{.036,.36,.41},BLUE);}
   }
  }
  building(-17,-32,10,14,3.9,CREAM);
  building(-18,-47,11,14,4.3,APRICOT);
  for(int l=0;l<4;l++){box({-16.2f,4.35f,-36.f+l*3},{2,.93,1.5},STEEL);}
  for(int i=0;i<6;i++){float x=-41-i*8;box({x,.018f,23.5},{4,.13,1.4},CURB);lamp(x,23.51);}
  
  building(-211,28,14,14,29,TOWER);
  building(-190,46,9,12,55,TOWER);
  building(-176,18,14,12,22,CREAM);
  for(int i=0;i<6;i++)for(float j:{-1.f,1.f})building(-106-i*17,33+j*19,15,15,(i==0&&j<0)?8.1f:9+11*rnd(231+i*33+int(j)),i==0?CREAM:mats[i]);
  for(int i=0;i<5;i++){
    building(-77.f-18*i,-11,15,16,13+8*rnd(i+265),mats[i]);
    building(-112.f-17*i,68,16,14,16+10*rnd(i+315),mats[i]);
    building(-204,9+17*i,18,16,28+14*rnd(i+101),TOWER);
    car({-102.f-i*13,0,30},-pi/2,i%2?RED:BLUE,0,0);
   }
   for(float side:{-1.f,1.f}){
   box({-123,.012f,33+side*10.5f},{232,.18,3.6},CURB);
   for(int i=0;i<17;i++){
    float x=-13-8*i;if(fabs(x+78)<6)continue;
    V p={x,.1f,33+side*10.64f};beam(p,p+Y*3,.13,BROWN);
    for(int k=0;k<3;k++)egg(p+V{float(k-1)*.8f,3.21f+rnd(i+k),.3f*k},{1.08,1.22,1.19},k%2?LEAF:GREEN,8);
    if(x<-35&&i%5!=1&&fabsf(x+86)>7)car({x+2,0,33+side*7.68f},side*pi/2,7+(i%6),0,0);
   }
   for(float lane:{2.f,5.5f})for(int k=0;k<39;k++){
    float x=-13-5*k;if(fabsf(x+79)<6)continue;box({x,.001f,33+side*lane},{2.4,.015,.085},WHITE);
   }
   for(int k=0;k<21;k++)box({-79.f+side*5,.008f,25.f+k*.79f},{2.23,.012,.37},WHITE);
   for(int k=0;k<13;k++)box({-84.f+k*.83f,.008f,33+side*7.69f},{.41,.012,2.3},WHITE);
  }
  box({-70,.055,32},{13,.15,2.18},CURB);
  for(int i=0;i<7;i++)lamp(-33-17*i,24.7);
  for(float z:{25.f,41.f}){
   beam({-81,0,z},{-81,6,z},.094,STEEL);beam({-81,5.9,z},{-81,5.9,33},.086,STEEL);
   for(float j:{.41f,.78f}){
    V p={-81,5.38f,z+(33-z)*j};box(p,{.36,1.18,.42},RUBBER);
    for(int l=0;l<3;l++)beam(p+V{.18f,(l-1)*.358f,0},p+V{.24f,(l-1)*.358f,0},.122f,l==2?TAILLAMP:BLACK);
   }
  }
  box({-23,.001,14},{25,.12,19},LOT);
  for(int j=0;j<4;j++){
    V p={-12.14f-j*4.98f,.14f,4.42f};
    beam(p,p+Y*3.66,.049,STEEL);
    for(int k=0;k<3;k++)face(p+Y*(3.6f-k*.32f),p+Y*(3.6f-k*.32f)+X*.81,p+Y*(3.29f-k*.32f)+X*.67,p+Y*(3.29f-k*.32f),k==1?WHITE:STOP);
  }
  for(int i=0;i<4;i++)for(int j=0;j<7;j++){
   float x=-14-i*5.84f,z=5.46f+j*2.68f;box({x,.069f,z-1.38f},{5.44,.016,.09},WHITE);
   if(rnd(15*i+j)>.026)car({x,.069f,z},pi*.5f+.07f*(rnd(j*8+i)-.5f),(int[]){RED,BLUE,WHITE,ORANGE,SKY,GREEN,STEEL}[int(rnd(i*9+j+7)*7)],0,0);
  }
  beam({-19,0,18},{-19,4.35,18},.29,RUBBER);
  box({-19,6,18},{.34,3.55,9.5},RED);label({-18.8f,6,18},Z*(-1),Y,8.9,3.21,4);
  // Elevated road
  box({-1,-.52,-24},{17,1,112},ROAD);
  for(float x:{-8.65f,5.6f}){
   box({x,.45,-23},{.51,.89,74},CURB);
   box({x,.944,-23},{.53,.098,74},STEEL);
   box({x+(x>0?-.43f:.43f),0,-14},{.124,.021,56},STRIP);
  }
  for(int i=0;i<4;i++)for(int k=0;k<13;k++)box({-5.58f+i*3.61f,.002f,k*4.54f-41},{.108,.015,2.51},WHITE);
  for(int k=0;k<6;k++)lamp(-8,13-k*12);
  for(int k=0;k<36;k++){
   auto turn=[&](int i,float r){return V{-19+r*cosf(i*pi/72),.012f,14+r*sinf(i*pi/72)};};
   for(float r:{10.35f,24.6f}){
    V a=turn(k,r),b=turn(k+1,r);
    face(a,b,b+Y*.87,a+Y*.87,CURB);
    beam(a+Y*.91,b+Y*.91,.078,STEEL,-1,6);
    beam(a+Y*.53,b+Y*.53,.067,k%4<2?YELLOW:BLACK,-1,4);
    if(k%3==0)beam(a,a+Y*.96,.067,STEEL);
   }
   for(float r:{13.4f,17.f,20.6f})if(k%5<3)beam(turn(k,r),turn(k+1,r),.05,WHITE,-1,4);
  }
  for(int j=0;j<5;j++)lamp(-20-j*8,39);

  for(int j=0;j<2;j++)for(float s:{-1.f,1.f})beam({-3.82f,0,10.f+j*2},{-3.82f+s*1.05f,0,11.4f+j*2},.084,WHITE,-1,4);
  beam({-8,0,4},{-8,6,4},.162,STEEL);beam({-8,6,4},{3,6,4},.15,STEEL);
  box({-3,6,4},{6,2.18,.15},GREEN);label({-3,6,3.91},X*(-1),Y,5.8,2,5);
 }
 void oct(V p,V v,int id){
  V u=Z*(-1),n=cross(u,v);
  for(int j=0;j<2;j++){
   V c=p+n*(j*.009f);float r=j?.45:.485;int m=j?100+labels.size():WHITE;
   if(j)labels.push_back({c,u,v,.855,.855,id});
   for(int i=0;i<8;i++){
    float a=(i+.5f)*pi/4,b=a+pi/4;
    mat=m;tri(c,c+(u*cosf(a)+v*sinf(a))*r,c+(u*cosf(b)+v*sinf(b))*r);
   }
  }
 }
 void police(float t){
  V p={-73.86f,.13f,32.98f};
  beam(p,p+Y*5.45,.048,STEEL);box(p,{.52,.09,.52},STEEL);
  for(float h:{2.38f,4.58f})oct(p+Y*h+X*.068,Y,0);
  beam(p+Y*3.48,p+Y*3.48+X*.11,.484,STEEL,-1,8);
  box(p+Y*1.68,{.109,.286,.69},WHITE);
  label(p+Y*1.68+X*.061,Z*(-1),Y,.63,.24,2);
  box(p+Y*.99,{.13,.52,1.04},CREAM);
  label(p+Y*.99+X*.071,Z*(-1),Y,1,.49,1);
  V b={-76.35f,1.36,27.16};
  for(float j:{-1.f,1.f})beam(b+Z*j*1.18-Y*1.36,b+Z*j*1.18+Y*.61,.046,STEEL);
  box(b,{.17,1.05,2.66},STEEL);label(b+X*.09,Z*(-1),Y,2.51,.94,3);
  for(float h:{.43f,.82f})box({b.x,h,b.z},{.20,.25,2.95},STRIP);
  for(int i=0;i<3;i++){
   V q={-75.21f+i*1.18f,.14f,33.36f};
   disk(q,.161,.161,.046,INK,10);beam(q,q+Y*.98,.073,ORANGE,.049);
   for(float h:{.52f,.76f})beam(q+Y*h,q+Y*(h+.11f),.068,WHITE);
  }
  float u=e(t,260,274);
  person({-74,.135f,31.56f-.085f*u},.907,1.5f+.08f*u,1,t);
  // A loose sign slides down its mounting rail and settles against the curb.
  float sec=std::max(0.f,(t-232)/30);
  float fall=std::min(2.975f,4.905f*sec*sec);
  float impact=sec-sqrtf(2.975f/4.905f);
  float lift=impact>0?std::max(0.f,1.35f*impact-5.7f*impact*impact):0;
  V panel=p+X*.195f+Y*(3.48f-fall+lift)-Z*(1.07f*e(t,229,246)-.55f*e(t,248,263));
  float a=.47f*e(t,230,246)+1.085f*e(t,246,266);panel.x+=.66f*e(t,241,261);panel.y-=.479f*(1-cosf(a))*e(t,248,266);
  if(t<238)beam(p+Y*3.48,panel,.041,STEEL);
  oct(panel,{sinf(a),cosf(a),0},6);
 }
 void moving(float t,int mode){
  if(mode==0&&!checking){
   float z=-27+32*std::min(t/72,1.f)+.36f*std::max(0.f,t-72);
   auto drive=[&](float x,float dz,int paint,int type){
     float r=19+x,d=std::max(0.f,dz-14),a=std::min(pi*.5f,d/r);
     car({-19+r*cosf(a)-std::max(0.f,d-r*a),0,std::min(14.f,dz)+r*sinf(a)},-a,paint,type,t);
   };
   if(t<=120)drive(0,z+19*e(t,72,94)+.729f*std::max(0.f,t-94),RED,t<72?2:1);
   float f=e(t,98,117);
   car({-3.33f+.43f*f,0,std::min(19.14f,z-2.44f+8.17f*e(t,11,36)*(1-e(t,65,88))+2.21f*e(t,62,84)+.194f*std::max(0.f,t-70))+.62f*f},.41f*f,CYAN,1,t);
   drive(-6.36,11+t*.146f,SKY,1);
   for(int i=0;i<8;i++){
    float s=std::max(0.f,(t-98)/30),a=i*2.4f;
    V p={-4.62f+i%4*.524f+s*3.2f*cosf(a),.025f+finish::bounce(s,2.1f+2.3f*rnd(i)),21.22f+(i/4)*.57f+s*3*sinf(a)};
    float tilt=smooth(s*3)*(1.45f+rnd(i)*.2f)+finish::response(s,11,4)*.16f;
    V axis=Y*cosf(tilt)+V{cosf(a),0,sinf(a)}*sinf(tilt);
    p.y+=.29f*sinf(tilt);beam(p,p+axis*.94,.286,YELLOW,-1,16);
    for(float h:{.09f,.72f})beam(p+axis*h,p+axis*(h+.076f),.295,STRIP,-1,16);
    if(s>0)for(int k=0;k<3;k++)box(p+V{2*s*rnd(k),finish::bounce(s,2.4f+3*rnd(i+k)),s*2*sinf(i+k)},{.14,.23,.15},YELLOW);
   }
  }
  if(t>120){
   float pos=-39-.372f*(std::min(t,217.f)-143);
   pos=std::min(-36.f,pos)-2.36f*e(t,145,173)*(1-e(t,190,212));
   pos-=7.52f*e(t,242,268);
   car({pos,0,29.94f},-pi/2,RED,t>246?3:1,t);
   car({-79.81,0,30.68f},-pi/2,GREEN,1,t);
   car({-86+12.42f*e(t,186,239),0,35.73f},pi/2,YELLOW,1,t);
   car({-83.95,0,24.93f+.48f*e(t,170,206)},0,BLUE,1,t);
   car({-84.1,0,40.2f-.38f*e(t,149,206)},pi,WHITE,1,t);
   car({-93,0,35.41f},pi/2,YELLOW,1,t);
   if(!checking)police(t);
  }
 }
};


