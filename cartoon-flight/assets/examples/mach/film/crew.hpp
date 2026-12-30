#include <string>
struct Crew:Mesh {
 enum {black=11,orange,ivory,skin,rose,steel,cushion,web,red,gold,blue,shadow};
 std::vector<std::pair<int,std::string>> parts;
 void part(std::string s){parts.push_back({int(faces.size()),s});}
 void ball(int m,V p,V r){
 mat=m;
 auto pt=[&](int i,int j){float a=i*6.2831853f/48,b=j*3.14159265f/32;
 return p+V{r.x*cosf(a)*sinf(b),r.y*cosf(b),r.z*sinf(a)*sinf(b)};};
 for(int i=0;i<48;i++)for(int j=0;j<32;j++){
 auto a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1);
 if(j)tri(a,b,c);if(j<31)tri(a,c,d);}
 }
 void rod(int m,V a,V b,float r){
 mat=m;V w=unit(b-a),u=unit(cross(w,fabsf(w.y)<.9?V{0,1,0}:V{1,0,0})),v=cross(w,u);
 auto pt=[&](int i){return (u*cosf(i*.39269908f)+v*sinf(i*.39269908f))*r;};
 for(int i=0;i<16;i++){auto l=pt(i),h=pt(i+1);quad(a+l,a+h,b+h,b+l);tri(a,a+h,a+l);tri(b,b+l,b+h);}
 }
 void box(int m,V p,V r){
 mat=m;for(int i=0;i<3;i++){V axes[]={{r.x,0,0},{0,r.y,0},{0,0,r.z}};
 for(float d:{-1.f,1.f}){auto q=p+axes[i]*d,u=axes[(i+1)%3]*d,v=axes[(i+2)%3];quad(q-u-v,q+u-v,q+u+v,q-u+v);}}
 }
 V paint(V p,int m,V c)const override{
   return mix(colors[m],c,m==black?.04f:.19f);
 }
 // The same rig is posed standing for measurement or strapped in for flight.
 Crew(float blink=0,float gaze=0,float open=.12f,bool stand=false){
 colors[black]={42,29,44};colors[orange]={248,122,44};colors[ivory]={255,248,231};
 colors[skin]={255,247,241};colors[rose]={226,213,223};colors[steel]={128,157,171};
 colors[cushion]={55,70,91};colors[web]={46,63,85};colors[red]={192,66,33};
 colors[gold]={255,195,63};colors[blue]={35,93,126};colors[shadow]={78,52,51};
 if(!stand){
 part("Seat");
 box(web,{0,-4,-2.72},{3.1,5.4,.35});box(cushion,{0,-8.45,0},{3,.4,3});
 }
 part("Flight_suit");
 // Rounded, slightly tapered torso
 auto suit=[&](int m,float r,float dz){
 mat=m;
 auto pt=[&](int i,int j){float a=i*.130899694f,t=j*.09817477f;
 float w=powf(std::max(0.f,sinf(t)),.56f)*(1-.13f*cosf(t));
 return V{1.75f*w*cosf(a)*r,-5.12f+2.93f*r*cosf(t),dz+1.1f*w*sinf(a)*r};};
 for(int i=0;i<48;i++)for(int j=0;j<32;j++)quad(pt(i,j),pt(i+1,j),pt(i+1,j+1),pt(i,j+1));
 };
 suit(black,1,0);suit(orange,.907,.51);
 for(float d:{-1.f,1.f}){
 std::string side=d<0?"L_":"R_";
 part(side+"Leg");
 V hip{d*.76f,-7.49f,1.25f},knee{d*1.05f,stand?-11.5f:-7.9f,stand?1.f:5.5f};
 V foot{d*1.43f,stand?-15.3244f:-12.3f,stand?1.f:6.6f};
 ball(black,hip,{.167,.167,.167});rod(black,hip,knee,.167);rod(black,knee,foot,.167);
 ball(black,knee,{.167,.167,.167});ball(black,foot,{.17,.17,.27});
 part(side+"Harness");
 rod(black,{d*1.08f,-2.5,1.09},{d*.46f,-6.1,1.69},.235);
 rod(blue,{d*1.08f,-2.5,1.24},{d*.46f,-6.1,1.86},.139);
 part(side+"Arm");
 V a{d*1.32f,-3.51,1.24},b{d*2.36f,stand?-5.1f:-6.26f,1.5},
 h{d*2.52f,stand?-7.68f:-5.27f,stand?1.4f:4.7f};
 rod(black,a,b,.174);rod(black,b,h,.174);
 for(V q:{a,b})ball(black,q,{.175,.175,.175});
 if(stand)ball(black,h,{.35,.34,.35});
 else{
 part(d<0?"Right_aerodynamic_stick":"Left_ballistic_stick");
 box(web,{d*2.86f,-8.01f,2.39f},{.86f,1.12f,3.54f});
 box(steel,{d*2.86f,-6.91f,2.39f},{.88f,.08f,3.54f});
 box(cushion,{d*2.65f,-6.65f,1.53f},{.59f,.21f,1.47f});
 for(int j=0;j<7;j++){
 float z=.48f+.68f*j;
 box(black,{d*3.39f,-6.79f,z},{.19,.06,.21});
 rod(j==5?red:ivory,{d*3.39f,-6.77f,z},{d*3.39f,-6.58f,z+.05f},.067);
 }
 ball(black,{h.x,-6.82,4.7},{.48,.26,.48});
 rod(steel,{h.x,-6.68,4.7},{h.x,-5.68,4.7},.14);
 rod(black,h-V{0,.54,0},h+V{0,.63,0},.235);
 ball(web,h+V{0,.56,0},{.31,.28,.29});
 ball(d<0?red:gold,h+V{0,.79,0},{.14,.105,.14});
 part(d<0?"Right_glove":"Left_glove");
 ball(black,h,{.46,.43,.47});
 ball(ivory,h+V{0,0,.055},{.398,.37,.448});
 ball(steel,h+V{-.28f*d,.18,.21},{.165,.215,.16});
 for(float y:{-.115f,.065f})rod(web,h+V{-.18f,y,.504},h+V{.18f,y,.504},.022);
 }
 }
 if(!stand){
 part("Center_stick");
 rod(web,{0,-12,6},{0,-6.21,5.62},.17);
 rod(black,{0,-6.3,5.62},{0,-5.36,5.52},.24);
 ball(red,{0,-5.35,5.52},{.15,.11,.15});
 part("Instrument_panel");
 box(cushion,{0,-12.85,3},{3.45,.25,5.18});box(web,{0,-10.6,8.12},{4.4,2.05,.25});box(web,{0,-5.75,8.12},{4.4,2.92,.25});
 box(black,{0,-2.86,8},{4.52,.15,.47});
 for(int i=-3;i<=3;i++)for(int j=0;j<3;j++){
 float x=i*1.2f,y=-3.82f-j*1.38f;
 rod(steel,{x,y,7.87},{x,y,7.76},.53);
 rod(black,{x,y,7.76},{x,y,7.71},.46);
 for(int k=0;k<10;k++){
 float t=k*.62832f;V a{cosf(t),sinf(t),0},p{x,y,7.69};
 rod(ivory,p+a*.34f,p+a*.41f,.018);
 }
 rod(gold,{x,y,7.66},{x+.31f*cosf(i+j),y+.31f*sinf(i+j),7.66},.03);
 }
 }
 part("Buckle");box(black,{0,-6.09,1.7},{.63,.35,.18});box(steel,{0,-6.09,1.91},{.44,.2,.05});
 rod(black,{0,-6.4,1.6},{0,-7.74,1.16},.055);
 part("Head");
 ball(black,{0,0,0},{3,2.88,1.65});
 // Dark shell follows the face into three-quarter views.
 for(int i=0;i<96;i++)for(int j=0;j<28;j++){
 auto shell=[](int i,int j){float t=i*.065449847f,r=j/28.f;return V{3*r*sinf(t),2.88f*r*cosf(t),.92f};};
 mat=black;quad(shell(i,j),shell(i+1,j),shell(i+1,j+1),shell(i,j+1));
 if(j==27)quad(shell(i,28),shell(i+1,28),shell(i+1,28)-V{0,0,.8},shell(i,28)-V{0,0,.8});
 }
 // 12 clock sectors from STYLE.md, normalized to a six-unit head.
 float rim[]={.019,.019,.023,.025,.038,.060,.075,.070,.058,.047,.032,.022};
 auto face=[&](int i,int j){
 float t=i*.032724923f,k=(i%192)/16.f;int l=int(k);
 float w=6*(rim[l]+(rim[(l+1)%12]-rim[l])*(k-l)),r=j/32.f;
 return V{(3-w)*r*sinf(t),(2.88f-w)*r*cosf(t),.94f+1.56f*sqrtf(std::max(0.f,1-r*r))};
 };
 for(int i=0;i<192;i++)for(int j=0;j<32;j++){
 mat=j>=30 && i>95?rose:skin;
 quad(face(i,j),face(i+1,j),face(i+1,j+1),face(i,j+1));
 }
 // Facial strokes sit on the curved front of the head.
 auto surface=[](float x,float y){return .94f+1.56f*sqrtf(std::max(0.f,1-x*x/7.8f-y*y/7.f));};
 for(float d:{-1.f,1.f}){
 std::string side=d<0?"L_":"R_";
 part(side+"Eye");
 float x=d*.78f+gaze,y=.02f;
 ball(black,{x,y,surface(x,y)+.05f},{.27f,.34f*(1-blink)+.02f,.14f});
 rod(black,{x-.43f,y+.29f*(1-blink),2.46},{x+.43f,y+.29f*(1-blink)+.03f,2.46},.074);
 part(side+"Brow");
 V a{d*.36f,.84,2.43},b{d*.86f,.93,2.38},e{d*1.33f,.94,2.23};
 rod(black,a,b,.105);rod(black,b,e,.105);ball(black,b,{.106,.106,.106});
 }
 part("Mouth");ball(black,{0,-.94,2.445},{.275f,open,.1f});
 // Fitted navy flight cap, visible forehead and a small wing badge.
 part("Flight_cap");
 for(int i=0;i<48;i++){
 auto pt=[](int i,float r,float y){float a=i*.130899694f;return V{r*cosf(a),y+.18f*sinf(a),r*1.21f*sinf(a)};};
 auto band=[&](int m,float r,float y,float s,float z){mat=m;quad(pt(i,r,y),pt(i+1,r,y),pt(i+1,s,z),pt(i,s,z));};
 band(black,0,1.46,2.43,1.46);band(black,2.43,1.46,2.48,1.68);band(blue,2.48,1.68,2.18,2.44);
 band(black,2.18,2.44,2.08,2.56);band(web,2.08,2.56,0,3.06);
 }
 ball(gold,{0,2.2,2.96},{.24,.235,.065});
 for(float d:{-1.f,1.f})rod(gold,{0,2.16,2.95},{d*.69f,2.31,2.85},.073);
 auto pos=[](V p){return V{108-p.z,14+p.y,p.x};};
 for(auto &t:faces){t.a=pos(t.a);t.b=pos(t.b);t.c=pos(t.c);}
 }
};







