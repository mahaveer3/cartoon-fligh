 // Longitudinal body loft. Each cross section has a rolled sill, shoulder and crown.
 struct Body{V pos;float yaw;int paint;};
 std::vector<Body> bodies;
 void saloon(V pos,float ang,int m,int detail,float t){
  std::vector<std::pair<int,int>> wheels;
  int start=faces.size(),first=actors.size();
  float age=(t-98)/30,ride=.008f*sinf(pos.z*1.94f+pos.x*1.83f),pitch=m==CYAN?.064f*finish::response(age,14,5):0;
  if(m==RED && t>120 && t<279){
   float angle=0, velocity=0, heave=0, heaveVelocity=0;
   constexpr float dt=1.f/240;
   for(float time=242;time<t;time+=dt*30){
    float u=sat((time-242)/26);
    float accel=(time>=242 && time<268)?7.52f*6*(1-2*u)/sq(26.f/30):0;
    velocity+=(1.93f*std::clamp(accel,-8.f,8.f)-112.f*angle-14.f*velocity)*dt;
    angle+=velocity*dt;
    heaveVelocity+=(.62f*fabsf(accel)-155.f*heave-18.f*heaveVelocity)*dt;
    heave+=heaveVelocity*dt;
   }
   pitch=-angle;ride-=heave;
  }
  float spin=finish::wheelAngle(pos.x*sinf(ang)+pos.z*cosf(ang),.356f);
  int mat=2000+bodies.size();bodies.push_back({pos,ang,m});
  if(t<279){
   disk({-.095,.003,.08},1.175,2.57,.004,38,44);
   disk({0,.008,0},1.032,2.34,.003,39,44);
  }
  auto body=[&](float z,int i,float side){
   float k=sat((fabsf(z)-1.76f)/.67f),w=1-.255f*k*k-.012f*sq(z);
   float h=1.006f-.085f*sq(z*.47f)-.108f*e(z,1,2.44f);
   float xs[]={.88,.963,.976,.97,.998,.992,.95,.87,.73,0};
   float ys[]={.194,.256,.391,.57,.783,.85,.924,.964,.984,1};
   float x=xs[i]*w,arch=std::max(0.f,.394f*.394f-sq(fabsf(z)-1.46f));
   float bottom=arch>0?.352f+sqrtf(arch):.168f;
   float y=ys[i]*h;
   if(i<6)y=std::max(y,bottom+.006f*i);
   return V{x*side,y,z};
  };
  for(float j:{-1.f,1.f}){
   for(int l=0;l<76;l++){
    float z=-2.43f+l*4.86f/76,b=z+4.86f/76;
    for(int k=0;k<9;k++){
     if(k>=7&&z<1.055f&&z>-1.735f)continue;
     face(body(z,k,j),body(b,k,j),body(b,k+1,j),body(z,k+1,j),mat);
    }
    if(l%2==0)beam(body(z,7,j),body(b+.064f,7,j),.008,CHROME,-1,5);
   }
   for(float end:{-2.43f,2.43f})for(int i=0;i<8;i++)
     face(body(end,i,j),body(end,i+1,j),Y*body(end,i+1,j).y+Z*end,Y*body(end,i,j).y+Z*end,mat);
   for(float z:{-1.44f,.845f}){
    for(int k=1;k<7;k++)beam(body(z,k,j)+X*(j*.003f),body(z,k+1,j)+X*(j*.003f),.004,BLACK,-1,4);
    
   }
   V a{.885f*j,.929,1.104},b{.713f*j,1.559,.342},c{.715f*j,1.547,-.927},d{.878f*j,.91,-1.753};
   beam(a,b,.041,mat,.033,14);beam(b,c,.044,mat);beam(c,d,.063,mat,.107,14);
   beam(a,d,.013,BLACK);beam(a+Y*.017,d+Y*.017,.005,CHROME);
   beam({j*.879f,.946,-.664},{j*.717f,1.57,-.651},.039,BLACK);
   face(a,b,c,d,detail>=2?36:GLASS);
   V mirror={1.095f*j,1.034,.841};
   beam(a-Z*.197,mirror,.028,BLACK);egg(mirror,{.153,.061,.089},mat,20);egg(mirror-Z*.054,{.127,.046,.042},CHROME,16);
   for(int i=0;i<21;i++){
    float z=-1.02f+i*.067f;
    auto top=[&](float x,float z){return V{x,1.628f-.080f*sq(x/.77f)-.041f*sq((z+.345f)/.704f),z};};
    for(int l=0;l<6;l++){
     float u=l*.122f*j,v=u+.122f*j;
     face(top(u,z),top(v,z),top(v,z+.067f),top(u,z+.067f),detail>=2&&i>1&&i<20&&l<5?37:mat);
    }
    beam(top(j*.72f,z),top(j*.72f,z+.067f),.012,CHROME,-1,5);
   }
   for(float z:{1.46f,-1.46f}){
    int firstWheel=faces.size();
    V q={j*.965f,.358f,z};V axle=X*j;
    beam(q-axle*.179f,q+axle*.059f,.357,RUBBER,-1,40);
    beam(q+axle*.056f,q+axle*.07f,.245,BLACK,-1,40);
    ring(q+axle*.072,Y,Z,.235,.009,CHROME,36);
    beam(q+axle*.071,q+axle*.081,.161,STEEL,-1,24);
    for(int k=0;k<10;k++){
     float theta=k*pi*.2+spin;V v=Y*cosf(theta)+Z*sinf(theta);
     beam(q+axle*.086,q+axle*.075+v*.232,.019,CHROME,.012,5);
    }
    beam(q+axle*.084,q+axle*.102,.063,RUBBER,-1,12);
    wheels.push_back({firstWheel,int(faces.size())});
    for(int k=0;k<24;k++){
     auto trim=[&](float a){return q+axle*.035+Y*(.39f*sinf(a))+Z*(.39f*cosf(a));};
     beam(trim(k*pi/24),trim((k+1)*pi/24),.014,mat,-1,6);
    }
   }
   // Window seals, side mouldings, chrome sill and split door.
   beam({j*.982f,.248,-1.01},{j*.982f,.248,1.01},.028,RUBBER,-1,6);
   beam({j*1.002f,.269,-1.01},{j*1.002f,.269,1.01},.007,CHROME,-1,6);
   beam({j*.889f,.94,-1.64},{j*.893f,.956,1.08},.011,BLACK);
   beam({j*.887f,.933,-.662},{j*.721f,1.545,-.651},.011,CHROME);
   for(int k=1;k<7;k++)beam(body(-.667f,k,j)+X*(j*.004f),body(-.667f,k+1,j)+X*(j*.004f),.006,BLACK,-1,4);
   for(float zs:{-.42f,-1.19f}){
    V q={j*(.987f-.012f*zs*zs),.751f,zs};
    egg(q,{.021,.036,.129},RUBBER,12);
    beam(q+X*(j*.022f)-Z*.084,q+X*(j*.022f)+Z*.084,.017,CHROME,-1,8);
   }
   // Bumper intakes with horizontal fins, rear reflector and rolled exhaust.
   box({j*.597f,.303,2.432},{.176,.109,.033},RUBBER);
   for(int l=0;l<3;l++)box({j*.597f,.267f+l*.033f,2.453},{.144,.009,.012},STEEL);
   beam({j*.49f,.239,-2.34},{j*.49f,.239,-2.486},.054,CHROME,-1,16);
   beam({j*.49f,.239,-2.485},{j*.49f,.239,-2.492},.043,BLACK,-1,16);
   beam({j*.511f,.39,-2.45},{j*.664f,.39,-2.448},.018,TAILLAMP);
   for(int l=0;l<7;l++){
    V q={j*(.271f+.066f*l),.724,-2.495};
    beam(q,q+Y*.051,.008,TAILLAMP);
   }
   // wrap-around optics
   for(int i=0;i<16;i++){
    float u=i/16.f,v=(i+1)/16.f;
    auto led=[&](float a){return V{j*(.39f+.505f*a),.621f+.105f*a,2.437f-.334f*powf(a,3.75f)};};
    beam(led(u),led(v),.051,BLACK,-1,8);
    beam(led(u)+V{.037f*j,.031,.029},led(v)+V{.037f*j,.031,.029},.011,35,-1,6);
    if(i<10&&i%3==1)egg(led(u)+Z*.045,{.025,.02,.014},35,12);
   }
   beam({j*.23f,.748,-2.447},{j*.762f,.762,-2.417},.059,TAILLAMP,.038);
   beam({j*.27f,.762,-2.5},{j*.76f,.771,-2.462},.009,35);
  }
  for(int i=0;i<20;i++){
   auto window=[&](float t,bool back,bool top){
    float x=t*.1f-1;
    return V{x*(top?.715f:.889f),(top?1.535f:.932f)+.05f*(1-x*x),(back?-1.f:1.f)*((back?(top?.944f:1.762f):(top?.348f:1.113f))+.072f*(1-x*x))};
   };
   for(bool b:{false,true}){
    V a=window(i,b,false),q=window(i+1,b,false),r=window(i+1,b,true),s=window(i,b,true);
    face(a,q,r,s,!b&&detail>=2?36:GLASS);
    beam(a,q,.013,BLACK);beam(r,s,.022,mat);
   }
  }
  if(m==YELLOW){
   box({0,1.689,-.18},{.481,.15,.22},BLACK);
   box({0,1.689,-.059},{.424,.108,.021},YELLOW);
   for(float j:{-1.f,1.f})for(int k=-8;k<=8;k++){
    float z=.116f*k;
    box({j*(.991f-.012f*z*z),.681f+(k%2?.054f:0.f),z},{.014,.053,.116},BLACK);
   }
  }
  box({0,.429,2.442},{1.13,.212,.036},BLACK);
  for(int i=-18;i<=18;i++)beam({i*.029f,.344,2.464},{i*.029f+.04f,.519,2.464},.006,STEEL,-1,4);
  for(float h:{.312f,.553f,.611f})beam({-.595f,h,2.468},{.595f,h,2.468},.009,CHROME);
  box({0,.34,2.481},{.333,.089,.018},WHITE);
  box({0,.578,-2.453},{.373,.129,.02},WHITE);
  for(int i=-4;i<=4;i++)for(float dir:{-1.f,1.f})box({.031f*i,dir>0?.34f:.578f,dir>0?2.494f:-2.47f},{.018,.047,.009},STEEL);
  box({0,.28,0},{1.76,.2,3.918},RUBBER);
  for(int j:{-1,1}){
   beam({.42f*j,.988,1.129},{.42f*j-.317f,1.027,1.12},.012,RUBBER);
   beam({.42f*j,.988,1.129},{.42f*j-.098f,1.012,1.147},.009,STEEL);
  }
  if(detail>=2)interior(detail,t);
  else{box({0,.93,-.31},{1.637,.05,2.2},LEATHER);}
  for(int i=start;i<faces.size();i++)for(auto q:{&faces[i].a,&faces[i].b,&faces[i].c}){
   bool wheel=false;
   for(auto range:wheels)wheel|=i>=range.first&&i<range.second;
   if(!wheel&&faces[i].mat!=38&&faces[i].mat!=39)q->y+=ride-pitch*q->z;
  }
  for(int i=first;i<actors.size();i++){
    V a=actors[i].p;
    actors[i].p=pos+V{a.x*cosf(ang)+a.z*sinf(ang),a.y+ride-pitch*a.z,a.z*cosf(ang)-a.x*sinf(ang)};
  }
  turn(start,pos,ang);
 }

