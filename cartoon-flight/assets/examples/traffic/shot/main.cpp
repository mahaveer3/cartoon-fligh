#include "architecture.hpp"
#include "path.hpp"
#include "perspective.hpp"
#include "shadow.hpp"
#include "quality.hpp"
#include <cstdlib>
#include <string>
enum {INK,RUBBER,LEATHER,CHROME,GLASS,WHITE,SILVER,RED,CYAN,YELLOW,BLUE,GREEN,ORANGE,SKY,BROWN,FACE,SHIRT,VEST,CAP,BLACK,ROAD,CURB,BRICK,APRICOT,AQUA,TOWER,LEAF,LOT,HAIR,STEEL,CREAM,STOP,TAILLAMP,MONITOR,STRIP};
V pal[]={{32,24,31},{29,27,39},{49,39,46},{175,188,211},{46,61,89},{250,247,238},{148,152,161},{134,7,42},{12,153,154},{255,207,13},{30,76,191},{26,120,79},{255,96,17},{107,191,251},{119,79,47},{255,248,231},{187,212,238},{210,247,29},{41,88,188},{16,14,26},{126,117,108},{214,206,195},{188,69,51},{220,146,98},{8,163,143},{112,133,162},{76,142,47},{161,139,120},{76,52,37},{77,82,99},{237,216,175},{197,9,21},{251,37,47},{29,44,72},{245,212,73},{255,255,255}};
float e(float t,float l,float h){return smooth((t-l)/(h-l));}
float frac(float a){return a-floorf(a);}
unsigned char art[7*512*512*3];
struct Label{V p,u,v;float w,h;int id;};
struct City:Scene{
 std::vector<Label> labels;
 void label(V p,V u,V v,float w,float h,int id,bool oct=false){
  int m=100+labels.size();labels.push_back({p,u,v,w,h,id});
  if(!oct){u=u*(w/2);v=v*(h/2);face(p-u-v,p+u-v,p+u+v,p-u+v,m);}
  else beam(p-cross(u,v)*.01,p,.5412f*w,m,-1,8);
 }
 void egg(V p,V r,int m,int n=12){
  auto at=[&](float i,float j){float a=i*2*pi/n,b=(j*2/n-.5f)*pi;return p+V{r.x*cosf(b)*sinf(a),r.y*sinf(b),r.z*cosf(b)*cosf(a)};};
  for(int i=0;i<n;i++)for(int j=0;j<n/2;j++)face(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),m);
 }
 void turn(int start,V p,float ang){
  float c=cosf(ang),s=sinf(ang);
  auto rot=[&](V& q){q=p+V{q.x*c+q.z*s,q.y,q.z*c-q.x*s};};
  for(int i=start;i<faces.size();i++){auto &f=faces[i];rot(f.a);rot(f.b);rot(f.c);}
 }
 void ring(V p,V u,V v,float r,float thick,int m,int n=32){
  V q=p+u*r;for(int i=1;i<=n;i++){float a=i*2*pi/n;V b=p+(u*cosf(a)+v*sinf(a))*r;beam(q,b,thick,m,-1,6);q=b;}
 }
 struct Anchor{V p;int kind;float size;};
 std::vector<Anchor> actors;
 void person(V pos,float scale,float ang,int who,float t){
  actors.push_back({pos+Y*(who==1?1.405f*scale:who==0?.85f:.86f),who,who==1?.405f*scale:who==0?.256f:.272f});
 }
#include "saloon.inc"
 void panel(float z,float length,int m){
  V p[8][40];
  for(int j=0;j<8;j++)for(int i=0;i<40;i++){
   float a=2*pi*i/40,x=cosf(a),v=sinf(a);
   float widths[]={.87,.921,.951,.964,.957,.929,.865,.681};
   float heights[]={.199,.262,.382,.611,.754,.859,.913,.963};
   p[j][i]={widths[j]*copysignf(powf(fabsf(x),.47f),x),heights[j],z+length*copysignf(powf(fabsf(v),.432f),v)*(j==7?.89f:1.f)};
  }
  for(int i=0;i<40;i++){int k=(i+1)%40;
   for(int j=0;j<7;j++)face(p[j][i],p[j][k],p[j+1][k],p[j+1][i],m);
   mat=m;tri(p[7][i],p[7][k],{0,.98f,z});
  }
 }
 struct Footprint {float x,z,rx,rz;};
 bool checking=false;
 std::vector<Footprint> boxes;
 void car(V pos,float ang,int m,int detail,float t){
  if(checking){
   float s=fabsf(sinf(ang)),c=fabsf(cosf(ang));
   boxes.push_back({pos.x,pos.z,2.52f*s+1.26f*c,2.52f*c+1.26f*s});return;
  }
  if(detail){saloon(pos,ang,m,detail,t);return;}
  int actorStart=actors.size();int start=faces.size();
  if(t<279&&detail>0) {
    disk({.15f,.003f,-.085f},1.18,2.62,.002,38,32);
    disk({0,.007f,0},.997,2.35,.002,39,32);
  }
  float travel=pos.x*sinf(ang)+pos.z*cosf(ang);
  float spin=finish::wheelAngle(travel,.365f);
  float hit=detail&&m==CYAN?finish::response((t-98)/30,17,5.6):0;
  float spring=(t>0&&detail)?(.011f*sinf(travel*2.1f)+.006f*sinf(travel*.78f)) :0;
  std::vector<std::pair<int,int>> unsprung;
  if(!detail && pos.x<-48){
   box({0,.61,0},{1.86,.82,4.49},m);box({0,1.17,-.14},{1.62,.56,2.41},GLASS);
   box({0,1.475,-.14},{1.66,.11,2.04},m);
   for(float j:{-1.f,1.f}){box({j*.62f,.74,2.251},{.43,.15,.04},WHITE);box({j*.62f,.74,-2.251},{.43,.17,.04},TAILLAMP);}
   turn(start,pos,ang);return;
  }
  for(float j:{-1.f,1.f}){
   V a{.967f*j,.94f,1.06f},b{.771f*j,1.611f,.47f},c{.777f*j,1.61f,-1.04f},d{.959f*j,.94f,-1.65f};
   beam(a,b,.042,m);beam(b,c,.047,m);beam(c,d,.087,m);
   beam(a+X*(j*.024f),b+X*(j*.024f),.016,CHROME,.009);
   beam(b+X*(j*.026f),c+X*(j*.026f),.013,CHROME);
   if(detail){
    for(int i=0;i<16;i++){
     float u=i/16.f,v=(i+1)/16.f;
     auto rail=[&](float x){return b+(c-b)*x+Y*(.076f*sinf(x*pi));};
     beam(rail(u),rail(v),.031,m);
     face(rail(u),rail(v),c+(b-c)*(1-v),c+(b-c)*(1-u),m);
    }
   }
   beam({j*.96f,.91,-.76},{j*.77f,1.59,-.76},.047,RUBBER);
   face(a,b,c,d,detail<=1?GLASS:36);
   for(int n=0;n<10;n++){
    auto edge=[&](float h,float z){return V{j*(.915f+.068f*sinf(pi*h*.88f)),.307f+h*.631f,z};};
    float u=n*.1f,v=u+.1f;
    face(edge(u,-1.78f),edge(v,-1.78f),edge(v,1.78f),edge(u,1.78f),m);
   }
   box({j*.961f,.93,0},{.034,.021,3.48},CHROME);
   box({j*.981f,.308,0},{.031,.059,3.51},RUBBER);
   for(float z:{-.63f,-1.47f})box({j*.99f,.805,z},{.03,.036,.217},CHROME);
   egg({j*1.042f,1.038,.77},{.157,.08,.09},m);
   beam({j*.372f,.764,2.229},{j*.788f,.76,2.119},.049,STEEL,.031);
   beam({j*.373f,.78,2.264},{j*.785f,.777,2.148},.015,35,.013);
   for(int l=0;l<3;l++)egg({j*(.42f+l*.072f),.748,2.249f-l*.014f},{.024,.022,.021},35,8);
   for(float z:{-.767f,1.08f})beam({j*.979f,.353f,z},{j*.979f,.918f,z},.007,LEATHER);
   beam({j*.985f,.422f,-1.04f},{j*.985f,.425f,1.03f},.011,STEEL);
   box({j*.599f,.77,-2.225},{.64,.154,.047},TAILLAMP);
   for(float z:{-1.41f,1.41f}){
    int beginWheel=faces.size();
    V p{j*.929f,.365f,z};int n=detail?36:12;
    beam(p-X*(.13f*j),p+X*(.082f*j),.365,RUBBER,-1,n);beam(p+X*(.08f*j),p+X*(.091f*j),.241,STEEL,-1,n);
    beam(p+X*(.091f*j),p+X*(.098f*j),.213,RUBBER,-1,n);
    for(int l=0;l<5;l++){
     float a=l*2*pi/5+spin;
     V q=p+X*(.10f*j);
     beam(q,q+V{0,.234f*cosf(a),.234f*sinf(a)},.032,CHROME,.013,5);
    }
    beam(p+X*(.10f*j),p+X*(.129f*j),.062,STEEL,-1,12);
    if(detail){
     ring(p+X*(j*.097f),Y,Z,.235,.009,CHROME,32);
     for(int i=0;i<16;i++){float a=i*pi/16;
      auto lip=[&](float h){return p+X*(.103f*j)+V{0,.377f*sinf(h),.377f*cosf(h)};};
      beam(lip(a),lip(a+pi/16),.014,m);
     }
    }
    unsprung.push_back({beginWheel,int(faces.size())});
   }
  }
  box({0,.269,0},{1.78,.218,3.72},RUBBER);
  panel(1.52,.711,m);panel(-1.77,.46,m);
  box({0,.57,2.242},{1.06,.22,.048},RUBBER);box({0,.81,2.26},{1.41,.032,.032},CHROME);box({0,.416,2.235},{1.31,.036,.054},STEEL);beam({0,.671,2.274},{0,.671,2.293},.061,CHROME,-1,12);
  for(int i=-6;i<=6;i++)box({i*.085f,.563,2.27},{.021,.234,.023},STEEL);
  box({0,.564,-2.227},{.48,.174,.016},WHITE);
  // One continuous panoramic roof panel and fixed transverse rails
  for(float z:{-.995f,.442f})beam({-.77,1.61f,z},{.77,1.61f,z},.049,LEATHER,-1,12);
  face({-.77,1.62,-1.04},{.77,1.62,-1.04},{.77,1.62,.47},{-.77,1.62,.47},detail>=2?37:m);
  for(float j:{-1.f,1.f})beam({j*.77f,1.636,-1.04},{j*.77f,1.636,.47},.018,CHROME);
  face({-.95,.94,-1.65},{.95,.94,-1.65},{.77,1.61,-1.04},{-.77,1.61,-1.04},GLASS);
  face({-.968,.94,1.07},{.968,.94,1.07},{.774,1.61,.477},{-.774,1.61,.477},detail<=1?GLASS:36);
  if(detail>=2)interior(detail,t);
  if(detail==1 && m!=CYAN){
   box({0,1.674,-.23},{1.32,.025,1.25},GLASS);
  }
  for(int i=start;i<faces.size();i++)for(auto q:{&faces[i].a,&faces[i].b,&faces[i].c}){
   if(fabsf(q->z)>2.0f&&fabsf(q->x)>.8f)q->x*=.91f;
   if(q->y>1.44f)q->x*=.95f;
   float hood=sat((q->z-1.10f)/1.14f);
   q->y-=.108f*hood*sat((q->y-.42f)/.48f);
   q->z+=.27f*hood;
   if(q->y>1.5f)q->y-=.042f*sq(q->x/.93f);
   if(q->y>.88f&&q->z>.25f&&q->z<1.12f)q->z+=.17f*(1-sat((q->y-.9f)/.74f));
  }
  for(int i=start;i<faces.size();i++){
   bool wheel=false;for(auto span:unsprung)if(i>=span.first&&i<span.second)wheel=true;
   if(wheel||faces[i].mat==38||faces[i].mat==39)continue;
   for(auto q:{&faces[i].a,&faces[i].b,&faces[i].c}){
    q->y+=spring+hit*(-.061f*q->z-.047f);
    if(detail>=2)continue;
    q->y*=.933f;
    if(q->y>.88f)q->z-=.128f*(q->y-.88f);
    if(q->z>1.62f&&q->y>.50f)q->y-=.076f*(q->z-1.62f);
   }
  }
   for(int i=actorStart;i<actors.size();i++){
    V a=actors[i].p;
    actors[i].p=pos+V{a.x*cosf(ang)+a.z*sinf(ang),a.y+spring,a.z*cosf(ang)-a.x*sinf(ang)};
   }
   turn(start,pos,ang);
 }
 void interior(int mode,float t){
  for(float j:{-1.f,1.f}){
   float x=j*.432f;
   box({x,.49,-.325},{.716,.17,.93},LEATHER);
   box({x,.894,-.605},{.707,.761,.137},RUBBER);
   box({x,1.332,-.59},{.436,.254,.154},LEATHER);
   for(int k=-3;k<=3;k++)box({x+k*.077f,.91,-.534},{.006,.619,.009},STEEL);
   for(float i:{-.29f,.29f})egg({x+i,.91,-.508},{.088,.352,.093},LEATHER);
   box({j*.875f,.744,-.25},{.092,.39,2.26},LEATHER);
   box({j*.849f,.91,-.23},{.073,.08,2.19},RUBBER);
   for(int i=0;i<37;i++)box({j*.848f,.952,-1.31f+i*.055f},{.005,.004,.028},CREAM);
  }
  // leather bucket seats and precision-stitched side bolsters
  for(float j:{-1.f,1.f}){
    V center={j*.438f,.52,-.215};
    egg(center,{.371,.109,.452},LEATHER,24);
    for(float sign:{-1.f,1.f}){
     V q=center+X*(sign*.298f);
     egg(q+Y*.069,{.076,.089,.44},LEATHER,24);
     for(int l=0;l<34;l++){
      V a=q+Z*(.021f*l-.328f)+Y*.147f;
      beam(a,a+Z*.011f,.0017,CREAM,-1,4);
     }
    }
    V q={j*.827f,1,-.46};
    beam(q,q+Z*.979f,.019,CHROME);
    box({j*.84f,.793,.242},{.056,.126,.387},RUBBER);
    box({j*.805f,.792,.243},{.039,.026,.234},CHROME);
    box({j*.856f,.691,-.171},{.071,.133,1.081},LEATHER);
    for(int i=0;i<9;i++)box({j*.8f,.819,.04f+i*.026f},{.009,.012,.014},STEEL);
  }
  for(int i=0;i<15;i++)box({.43f+.014f*i,.955f,.683f},{.006f,.045f,.009f},CHROME);
  // Instrument binnacle, seat seams and textured console
  for(float sign:{-1.f,1.f}){
   V c={.436f*sign,.547f,-.291f};
   for(int q=-4;q<=4;q++)beam(c+V{q*.064f,.029f,-.19f},c+V{q*.064f,.029f,.384f},.004,STEEL,-1,5);
   for(int k=0;k<26;k++)for(float a:{-.235f,.235f}){
    V b=c+V{a,.081f+k*.024f,-.227f};beam(b,b+Y*.011,.0025,CREAM,-1,4);}
   for(int k=0;k<10;k++)box({sign*.546f+k*.016f,.892,.671},{.008,.069,.015},CHROME);
   beam({sign*.854f,.891,-.24},{sign*.854f,.891,.36},.016,CHROME);
  }
  box({.013,.722,.346},{.157,.04,.11},STEEL);
  for(int k=-2;k<3;k++)box({k*.026f,.747,.346},{.019,.008,.044},RUBBER);
  box({0,.776,.882},{1.789,.442,.396},RUBBER);
  box({0,1.056,.704},{.61,.294,.052},RUBBER);
  box({0,1.059,.672},{.592,.266,.012},MONITOR);
  for(int l=0;l<9;l++){
   float h=1.161f-l*.025f;
   box({-.16f,h,.661},{.133f+.046f*rnd(l),.005,.005},l==2?SKY:CHROME);
   box({.066f,h,.661},{.057f+.076f*rnd(l),.006,.005},l%2?STEEL:BLUE);
  }
  for(int i=0;i<11;i++){
   float a=i*.42f+.97f;
   beam({.208f,1.06,.653},{.208f+.087f*cosf(a),1.06f+.087f*sinf(a),.654},.002,SKY);
  }
  ring({.208,1.06,.65},X,Y,.082,.005,CHROME,32);
  for(float x:{.31f,.548f}){V a={x,.996,.592};
   beam(a,a+Z*.053,.113,BLACK,-1,36);
   ring(a,X,Y,.101,.006,CHROME,40);
   for(int i=0;i<25;i++){
    float t=i*pi*.067f-.86f;V v=X*cosf(t)+Y*sinf(t);
    beam(a+v*.078-Z*.002,a+v*.091-Z*.002,.0021,i>21?TAILLAMP:35,-1,5);
   }
   beam(a-Z*.004,a+V{.04,.064,-.005},.004,TAILLAMP);
  }
  for(int i=-5;i<6;i++){box({i*.05f,.937,.721},{.031,.01,.006},i%3?SKY:WHITE);box({.44f+i*.023f,.867,.679},{.009,.071,.012},STEEL);}
  box({0,.616,-.122},{.155,.181,1.02},RUBBER);
  beam({0,.62,.115},{0,.775,.15},.019,STEEL);egg({0,.787,.15},{.032,.043,.031},BLACK);
  for(float z:{-.1f,.06f,.26f})box({.003f,.716f,z},{.134f,.016f,.041f},STEEL);
  // Console surround, selectors, vent louvers and rolled seat edges
  for(float j:{-1.f,1.f}){
   V z={j*.203f,1.00f,.673f};
   beam(z-Y*.13,z+Y*.215,.009,CHROME);
   for(int i=0;i<20;i++){
    V q={j*.782f,.714f,-.49f+i*.055f};
    beam(q,q+Z*.029,.0028,CREAM,-1,4);
   }
   for(float side:{-.145f,.145f}){
    V u={j*.432f+side,1.164f,-.57f};beam(u,u+Y*.166,.015,CHROME);
   }
   V q={j*.434f,1.33,-.568};
   egg(q,{.243,.141,.115},LEATHER,24);
   ring(q+Z*.041,X,Y,.123,.004,BLACK,24);
   for(int i=0;i<7;i++)box({j*.647f,.817f+.012f*i,.663f},{.214,.005,.02},STEEL);
   box({j*.094f,.646,.012},{.013,.15,.716},LEATHER);
   beam({j*.09f,.725,-.327},{j*.09f,.725,.368},.005,CHROME);
  }
  for(float z:{-.21f,-.073f}){
    V q={0,.725f,z};beam(q,q+Y*.005,.057,BLACK,-1,24);ring(q+Y*.006,X,Z,.057,.004,STEEL,24);
  }
  box({0,.722,.191},{.15,.008,.17},BLACK);
  for(int i=0;i<5;i++)box({-.057f,.729f,.128f+i*.028f},{.013,.004,.009},i==2?SKY:WHITE);
  // Double piping follows the seat back. The bolsters meet the occupant at hip height.
  for(float side:{-1.f,1.f}){
   for(float direction:{-1.f,1.f}){
    V hip={side*.438f+direction*.25f,.648f,-.446f};
    V shoulder=hip+V{direction*.025f,.516f,-.062f};
    beam(hip,shoulder,.032,LEATHER,.024,12);
    for(int stitch=0;stitch<29;stitch++){
     V point=mix(hip,shoulder,stitch/29.f)+Z*.031;
     beam(point,point+Y*.009,.0016,CREAM,-1,4);
    }
    beam(hip,hip+Z*.546,.021,LEATHER,.014,12);
   }
  }
  // Molded dash brow, windscreen demister, trim, column and pedals.
  for(int k=0;k<25;k++){
   float x=-.83f+k*.069f;
   float crown=1.003f+.074f*(1-sq(x/.91f));
   beam({x,crown,.694},{x,crown-.043f,.982},.044,LEATHER,-1,10);
   box({x,crown+.004f,.943},{.038,.006,.054},BLACK);
  }
  beam({-.84f,.861,.678},{.84f,.861,.678},.012,STEEL,-1,8);
  for(float x:{.315f,.49f}){
   box({x,.253,.673},{.078,.086,.035},RUBBER);
   for(int k=0;k<4;k++)box({x,.223f+.018f*k,.652},{.066,.004,.011},STEEL);
  }
  for(float j:{-1.f,1.f}){
   V q={j*.815f,.691,.351};
   ring(q,Y,Z,.103,.008,STEEL,32);
   for(int k=-5;k<=5;k++){
    float y=k*.015f;
    float z=sqrtf(.0092f-y*y);
    beam(q+Y*y-Z*z-X*(j*.009f),q+Y*y+Z*z-X*(j*.009f),.004,RUBBER,-1,4);
   }
   beam({j*.795f,.863,-.85},{j*.795f,.863,.511},.019,LEATHER);
  }
  // Upper dash seam and climate panel recessed below the screen.
  for(int k=0;k<45;k++){
   float x=-.802f+k*.036f;
   float y=.981f+.048f*(1-sq(x/.9f));
   beam({x,y,.648},{x+.02f,y,.648},.0024,CREAM,-1,4);
  }
  box({0,.797,.675},{.30,.076,.035},BLACK);
  for(float x:{-.117f,.117f}){
   beam({x,.797,.656},{x,.797,.635},.032,STEEL,-1,20);
   beam({x,.797,.635},{x,.797,.632},.025,RUBBER,-1,20);
   box({x,.812,.630},{.003,.014,.004},WHITE);
  }
  for(int k=-3;k<=3;k++)box({k*.023f,.797,.650},{.016,.009,.005},k==0?STOP:SKY);
  // angled infotainment display and control strip
  if(mode==3){
   V p={.095,.886,.574},u=unit(X*.47f+Z*.88f),normal=unit(Z*.47f-X*.88f);
   auto screen=[&](float x,float y,float w,float h,float z,int m){
    V c=p+u*(x*.72f)+Y*(y*.72f)+normal*z;w*=.72f;h*=.72f;
    face(c-u*w-Y*h,c+u*w-Y*h,c+u*w+Y*h,c-u*w+Y*h,m);
   };
   screen(0,0,.162,.194,0,CHROME);screen(0,0,.158,.191,.002,BLACK);
   screen(0,.025,.145,.15,.004,MONITOR);
   for(int l=0;l<6;l++){
    float y=.139f-.044f*l;
    screen(-.108,y,.012,.01,.007,l%2?SKY:CREAM);
    screen(-.031,y,.036f+.024f*rnd(l),.002,.007,WHITE);
    screen(.096,y,.019,.003,.007,SKY);
   }
   for(int l=-2;l<=2;l++)screen(l*.052f,-.156,.016,.008,.006,l==0?STOP:STEEL);
  }
  V p={.429,mode==2?.939f:.902f,.282};
  for(int i=0;i<56;i++){
   float a=pi*i/28;
   V u=unit(X-Z*.22f);V seat=p+(u*cosf(a)+Y*sinf(a))*.207f-Z*.023f;
   beam(seat,seat+(Y*cosf(a)-u*sinf(a))*.009f,.0018,CREAM,-1,4);
  }
  for(float i:{-.12f,.12f}){
   V d={.43f+i,1.013,.655};ring(d,X,Y,.084,.007,CHROME);
   beam(d,d+V{.035f,.058f,-.01f},.004,TAILLAMP);
  }
  box({0,1.017,.724},{.274,.119,.014},GLASS);
  for(int k=0;k<5;k++)box({-.032f,1.052f-.018f*k,.71f},{.155f-.017f*k,.004,.01},SKY);
  beam(p,p+Z*.39,.054,LEATHER);
  for(int k=0;k<18;k++){
   float angle=k*.201f;V q={.34f+.073f*cosf(angle),1+.073f*sinf(angle),.65};
   beam(q,q+Y*.005,.003,35);
  }
  beam(p+Z*.057,p+Z*.085,.078,CHROME,.076,24);
  ring(p,unit(X-Z*.22f),Y,.205,.021,LEATHER,60);ring(p-Z*.015,unit(X-Z*.22f),Y,.205,.003,STEEL);
  for(float j:{-1.f,1.f})beam(p,p+unit(X-Z*.22f)*(j*.19f),.037,LEATHER,.023);
  beam(p,p-Y*.205,.032,LEATHER);
  if(mode==2){
    beam(p,p+V{0,.074,-.317},.047,40,.0008,36);
    beam(p,p-Z*.034,.061,STEEL,.061,24);
    beam(p-Z*.034,p-Z*.042,.06,CHROME,.059,24);
    V glint=p+V{.027,.063,-.241};
    beam(glint-Y*.022f,glint+Y*.022f,.0021,35);
    beam(glint-Z*.026f,glint+Z*.026f,.0018,35);
    egg(glint,{.005,.005,.005},35,10);
    beam(p+V{.036,.035,-.04},p+V{0,.07,-.299},.003,35,.0005,6);
   }
  person({.441,mode==3?.378f:.401f,-.241},(mode==2?.604f:.605f),mode==2||t<279?1.049f:-1.10f,mode==2?0:2,t);
 }

#include "world.inc"
#include "draw.inc"
