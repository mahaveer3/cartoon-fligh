#include "ink.inc"
unsigned char grainMap[65536];
City base;thread_local finish::Probe probe;
thread_local V origin;
V localRay(V p,V r){
 V offset=p-origin;
 float dist=std::max(fabsf(offset.x),fabsf(offset.z));
 float w=1-e(dist,3,11);
 return unit(r+offset*(w/(r.y<-.18f?5.6f:13.6f)));
}
V sky(V d){
 float u=3*d.x/(fabsf(d.y)+.31f),v=3*d.z/(fabsf(d.y)+.31f);
 float f=noise(u,v)*.56+.29*noise(2*u,2*v)+.15*noise(5*u,5*v);
 return mix(mix({245,225,199},{75,115,197},e(d.y,-.09,.48)),{255,248,233},e(f,.34,.85)*.59);
}
V color(City &w,V p,V n,V d,int m,float z,float sh){
 if(dot(n,d)>0)n=n*(-1);
 V c;
 if(m>=2000){
   auto b=w.bodies[m-2000];m=b.paint;
   float co=cosf(b.yaw),si=sinf(b.yaw);V u=p-b.pos;if(n.y<-.42f&&u.y>1.32f)return V{55,45,44}*(.85f+.19f*noise(p.x*210,p.z*220));
   float x=u.x*co-u.z*si,zlocal=u.z*co+u.x*si;
   if(fabsf(n.y)<.63f&&u.y<1.03f&&fabsf(x)>.77f){
     V roll=unit(V{co,0,-si}*(x>0?1.f:-1.f)+Y*((u.y-.55f)*.53f+.06f*sinf(14*u.y))+V{si,0,co}*(zlocal*.095f));
     if(dot(roll,n)>.76f)n=unit(mix(n,roll,.79f));
   }
   if(n.y>.63f&&u.y>.69f){
    V crown=unit(Y+V{co,0,-si}*(x*(.105f+.41f*powf(fabsf(x),6)))+V{si,0,co}*(zlocal*.082f));
    n=unit(mix(n,crown,.81f));
   }
  }
  if(m>=100){
  Label l=w.labels[m-100];V q=p-l.p;
  int x=std::clamp(int(512*(.5f+dot(q,l.u)/l.w)),0,511),y=std::clamp(int(512*(.5f-dot(q,l.v)/l.h)),0,511);
  auto a=art+3*((l.id*512+y)*512+x);
  return V{float(a[0]),float(a[1]),float(a[2])}*(1-.16f*sh);
 }
 if(m==38||m==39)return (m==39?V{26,27,41}:V{69,67,78})*(.95f+.093f*noise(p.x*18,p.z*16));
 if(m==40){
  V r=d-n*(2*dot(d,n));V c=probe.sample(r,sky(r));
  float y=dot(n,{.31,.86,.23});
  float l=dot(r,unit({.49f,.88f,-.765f}));
  return mix(c,V{16,29,52}+V{185,202,227}*sq(.5f+.5f*sinf(11*y)),.72f)+V{240,234,217}*(powf(sat(l),35)+powf(sat(1-fabs(r.y-.21f)),13));
 }
 c=pal[m];
 if(m==INK||m==35)return c;if(m==HAIR)return V{94,69,46};
 if(m==FACE){
   float key=sat(dot(n,{-.48,.79,.35}));
   return mix(c,{168,179,212},.16f*sh+.23f*(1-key)+.15f*sq(1+dot(n,d)));
  }
 if(m==BRICK||m==APRICOT||m==CREAM||m==AQUA||m==TOWER){
  float x=fabsf(n.x)>.5f?p.z:p.x;
  float pitch=m==TOWER?1.48f:m==CREAM?2.95f:m==BRICK?2.27f:m==AQUA?2.84f:2.54f;
  float a=frac(x/pitch),b=frac(p.y/(m==TOWER?2.2f:3.19f));
  float row=floorf(p.y*7.7f),tile=frac(2.91f*x+.5f*row);
  if(m==BRICK||m==APRICOT)c=c*(.9f+.15f*rnd(int(row)*377+int(floorf(x*2.91f+.5f*row))))+V{14,15,19}*((tile<.043f||frac(p.y*7.7f)<.09f)?1.f:0.f);
  if(m==CREAM)c=c*(frac(x*.67f)<.014f||frac(p.y*1.25f)<.022f?.77f:1.f);
  if(m==TOWER)c=c*.83f;
  float margin=m==TOWER?.025f:m==AQUA?.17f:m==BRICK?.218f:.246f;
  if(b<.048)c=c*.85f;
  float top=(m==APRICOT||m==CREAM)?.88f-1.37f*sq(a-.5f):.847f;
  if(a>margin&&a<1-margin&&b>.166&&b<top){
   c=V{43,62,77}+V{92,112,133}*(.28f+.27f*sinf(x*.4)+.22f*sinf(p.y*.5f)+.19f*rnd(int(floorf(x/2.54f))+int(p.y/3.19f)));
   float side=fabsf(n.x)>.5f?d.z:d.x;
   float room=frac(a+.21f*side),level=frac(b+.39f*d.y);
   c=c*(room<.22||room>.79||level>.72?.66f:1.18f);
   if(frac(room*4)<.052f&&m==TOWER)c=c*.57f;
   if(rnd(int(floorf(x/2.54))+int(p.y/3.19)*37)>.81f&&b>.48)c=mix(c,{250,195,109},.42f);
   c=mix(c,sky(d),.11f+.15f*sq(1+dot(d,n)));
   if(b<.213||b>top-.035f||a<margin+.029||a>.97f-margin||fabs(b-.52f)<.014)c=pal[CURB];
   if(b<.24&&b>.215)c=pal[STEEL];
   if(m!=TOWER&&b>.26&&b<top-.053f&&a>margin+.047&&a<.95-margin){
    float blinds=rnd(int(floorf(x/pitch))*733+int(p.y/3.19f));
    if(blinds>.55&&b>.97f-blinds*.54f)c=mix(c,V{212,197,167},frac(b*31)<.16?.22f:.51f);
    if(m==AQUA&&fabsf(a-.5f)<.012f)c=pal[CREAM];
   }
  }else if(m!=TOWER)c=c*(.95f+.07f*noise(x*5,p.y*9));
 }
 if(m==ROAD||m==LOT||m==CURB){
  c=c*(.98f+.077f*noise(p.x*2,p.z*2)+.08f*noise(39*p.x,39*p.z)*(1-e(z,8,19)));
  if(m==CURB&&n.y>.5f&&(frac(p.x*.52f)<.014||frac(p.z*.52f)<.014))c=c*.63;
 }
 if(m==ROAD&&p.x<-12&&p.z>22&&p.z<43){
   float lane=frac((p.z-.5f)*.275f);
   c=c*(1-.086f*e(fabsf(lane-.5f),.17,.39)) + V{7,4,1}*noise(p.x*.22f,p.z*3.2f);
  }
  if(m==STRIP&&n.x>.45&&p.x<-70)c=frac(p.z*1.81f-p.y*1.61f)<.55?pal[STOP]:pal[WHITE];
 V sun=unit({.49,.88,-.765});float s=std::max(0.f,dot(n,sun)),gloss=1+dot(d,n);
 if(m==STEEL||m==CHROME||m==GLASS||m==RUBBER||m==LEATHER||m==RED||m==CYAN||m==BLUE||m==GREEN||m==SKY||m==YELLOW){
   V r=d-n*(2*dot(n,d));
   finish::Surface mat=m==STEEL?finish::Surface{.38f,.73f,.78f}:m==CHROME?finish::Surface{.18f,.94f,1.05f}:m==GLASS?finish::Surface{.14f,.46f,.84f}:m==RUBBER||m==LEATHER?finish::Surface{.65f,0,.37f}:finish::Surface{.235f,.28f,.84f};
   if(m==LEATHER){
    V local=p;
    if(!w.bodies.empty()){
     auto b=w.bodies[0];V q=p-b.pos;
     local={q.x*cosf(b.yaw)-q.z*sinf(b.yaw),q.y,q.x*sinf(b.yaw)+q.z*cosf(b.yaw)};
    }
    int tx=int((local.x+.42f*local.z)*935)&255;
    int ty=int((local.y+local.z)*935)&255;
    float grain=grainMap[ty*256+tx]/255.f;
    mat.rough=.43f+.23f*grain;c=V{79,65,60}*(.58f+.84f*grain);
    if(sq(frac((p.x+p.z)*89)-.5f)+sq(frac(p.y*91)-.5f)<.04f)c=c*.53f;
   }
   V env=probe.sample(localRay(p,r),sky(r),mat.rough);
   V coat=finish::brdf(c,n,d*(-1),sun,env,mat,sh);
   if(m==CHROME)coat=mix(coat,V{225,232,244},.12f+.12f*sq(gloss));
   if(m==GLASS)coat=mix(coat,env,.154f);
   float highlight=powf(sat(dot(r,sun)),144);
   float line=powf(sat(1-abs(r.y-.19f)),40);
   if(m==CHROME||m==RED||m==CYAN||m==GLASS||m==STEEL)
    coat=coat+V{255,242,215}*((.55f*highlight+.21f*line)*(1-sh*.62f));
   if(m==CYAN||m==RED)coat=coat*1.04f+V{30,33,46}*sq(gloss);
   if(m==RED)coat=V{coat.x*.91f,coat.y*.37f,coat.z*.51f}+V{144,160,173}*highlight;
   if(m==CYAN)coat=coat*.81f;
   if(m==RED||m==CYAN||m==BLUE||m==GREEN||m==YELLOW){
    float rim=finish::fifth(sat(gloss));
    coat=mix(coat*.92f,env,.104f+.36f*rim+.089f*sat(n.y))+
       V{255,241,201}*((.58f*powf(sat(dot(r,sun)),42)+.092f*powf(sat(1-fabsf(r.y-.07f)),35))*(1-sh));
   }
   if(m==CHROME||m==STEEL)coat=mix(coat,env,m==CHROME?.29f:.13f)+V{245,231,207}*((1-sh)*(.82f*highlight+.18f*line));
   return mix(coat,{196,200,218},.58f*e(z,16,137));
  }
  float light=(.948f+.375f*s)*(1-.49f*sh);if(m==ROAD||m==LOT)light*=1.085f;if(m==HAIR)light=1.21f;
 if(m==VEST||m==CAP||m==SHIRT||m==STOP)light=.96f-.22f*sh;
 c=c*light+V{3,6,13}*(1-s)+V{2,3,12}*sh;
 if(m==GLASS||m==CHROME||m==LEATHER||m==RUBBER||(m>=RED&&m<=SKY)){
  V r=d-n*(2*dot(n,d));float k=powf(sat(dot(r,sun)),52);
  float refl=m==CHROME?.62f:m==GLASS?.225f:m==LEATHER||m==RUBBER?.032f:.081f;
  c=mix(c,sky(r),refl*(.45f+gloss))+V{255,246,218}*(k*(m==GLASS?.074f:.65f))+V{37,48,68}*sq(gloss);
 }
 if(m==VEST||m==SHIRT||m==CAP)c=c*1.14f;if(m==TAILLAMP)c=pal[m];
 return mix(c,{214,204,192},.57f*e(z,16,149));
}
std::vector<unsigned char> draw(int f,int width){
 bool in=f>=279;if(f>=300)f=279;
 float track=f;
 if(f>=175&&f<=271){
   float knots[]={175,188,194,201,210,219,225,233,240,245,250,255,260,265,271};
   float times[]={175,192,192.22,199.2,208.88,218.1,224.2,231.9,239.9,245.8,250.8,254.95,259.2,265.3,271.6};
   for(int i=1;i<15;i++)if(f<=knots[i]){track=times[i-1]+(times[i]-times[i-1])*(f-knots[i-1])/(knots[i]-knots[i-1]);break;}
 }
 if(f>=272&&f<=277)track+=.6f*(1-e(f,271,277));Key key=camera(track);
 if(track>2 && track<275){
   float spread=1.34f+1.68f*e(track,78,190);
   auto l=camera(track-spread),r=camera(track+spread);
   key.aim=mix(key.aim,(l.aim+r.aim)*.5f,.57f);
   key.eye=mix(key.eye,(l.eye+r.eye)*.5f,.57f);
 }
 key.fov-=3.2f*e(f,228,249)*(1-e(f,259,273));key.fov=2*atanf(1.20f*tanf(key.fov*pi/360))*180/pi;City w=base;
 if(!in){
  if(f<81){float off=(-27+32*std::min(f/72.f,1.f))*(1-e(f,72,81));key.eye.z+=off;key.aim.z+=off;}
  w.moving(f,0);
 }else{
  w.car({0,0,0},0,RED,3,f);
  w.person({2.63,.09,.293},.79,-1.57,1,f);
  w.building(12,-1,7,22,7,APRICOT);
 }
 V focus=key.aim;
  if(in)focus={0,1.48,0};
  else focus.y=1.5f;
  if(f<72)focus={0,1.38f,-27+32.f*f/72};
  if(f>228&&!in)focus={-66.528f-7.52f*e(f,242,268),1.33,29.94};
  origin=focus;Mesh surroundings=base;
  for(size_t i=base.faces.size();i<w.faces.size();i++){
   auto tr=w.faces[i];V delta=tr.a-focus;delta.y=0;
   if(dot(delta,delta)<7.55f||tr.mat==36||tr.mat==37)continue;
   if(tr.mat>=2000)tr.mat=w.bodies[tr.mat-2000].paint;
   surroundings.faces.push_back(tr);
  }
  probe.capture(focus,surroundings,[](int mat,V p,V d){
    if(mat<0)return sky(d);
    if(mat>=36)return V{83,87,98};
    if(mat==TOWER||mat==APRICOT||mat==BRICK||mat==CREAM||mat==AQUA){
     float h=frac(p.y*.34f),u=frac((p.z+p.x)*.43f);
     if(h>.18&&h<.87&&u>.17&&u<.88){
      if(fabsf(u-.5f)<.024f)return V{193,198,194};
      return mix(V{35,55,81},V{111,157,193},sat(p.y*.045f));
    }
    return pal[mat]*(.76f+.24f*sat(d.y));
    }
    return pal[mat]*.86f;
  });
  City glass;
 {
  auto it=std::remove_if(w.faces.begin(),w.faces.end(),[&](Tri a){if(a.mat!=36&&a.mat!=37)return false;glass.faces.push_back(a);return true;});
  w.faces.erase(it,w.faces.end());
 }
 Pass* windows=!glass.faces.empty()?new Pass(key,width,glass,false):nullptr;
 Shadow close(key.aim,f<67||in?5:f>209?14:41),far(key.aim,110);
 City casters;
 for(auto a:w.actors){
  V p=a.p;float r=a.size;
  casters.egg(p,{r*.93f,r*.98f,r*.81f},BLACK,20);
  casters.egg(p-Y*(1.58f*r),{r*.63f,r*.97f,r*.61f},BLACK,16);
  if(a.kind==1)for(float j:{-1.f,1.f}){
   V q=p+Z*(j*.31f*r);casters.beam(q-Y*(2.05f*r),q-Y*(3.39f*r),.049f*r,BLACK);
   casters.beam(p+Z*(j*.56f*r)-Y*r,p+Z*(j*.91f*r)-Y*(1.94f*r),.061f*r,BLACK);
  }
 }
 close.bake(w);far.bake(w);close.bake(casters);far.bake(casters);Pass view(key,width,w,false);
 Cel cel(view.W,view.H);
 for(auto a:w.actors){
    cel.lightSide=dot(view.R,close.sun);
    const auto& map=a.kind==1?far:close;
    cel.envShade=.25f*(map.cover(a.p+Y*(a.size*1.21f))+map.cover(a.p+X*a.size*1.1f+Y*a.size)+map.cover(a.p-X*a.size*1.1f+Y*a.size));
    if(a.kind!=1)cel.envShade=std::max(.16f,cel.envShade);
    if(a.kind!=1){
      cel.envShade=.18f+.31f*cel.envShade;
      cel.lightSide=a.kind==0?.72f:-.64f;
    }
    cel.draw(view,a.p,a.kind,a.size,f,in);
 }
 std::vector<V> ns;for(auto &tr:w.faces){V n=cross(tr.b-tr.a,tr.c-tr.a);ns.push_back(dot(n,n)>1.e-13f?unit(n):Y);}
 std::vector<unsigned char> out(view.W*view.H*3);
 for(int k=0;k<view.W*view.H;k++){
  V d=view.ray(k),c;auto h=view.z[k];
  if(!h.iz)c=sky(unit(d));
  else{
   V p=view.eye+d*(1/h.iz);V q=close.at(p);
   if(ns[h.id].y>.97f||ns[h.id].y<-.97f)p.y+=.0007f;float sh=q.x>3&&q.x<1020&&q.y>3&&q.y<1020?close.cover(p):far.cover(p);
   int material=w.faces[h.id].mat;
   if(sh>.005f&&sh<.995f){
    auto &map=q.x>3&&q.x<1020&&q.y>3&&q.y<1020?close:far;
    V a=map.right*(1/map.scale),b=map.up*(1/map.scale);
    a=a*1.09f;b=b*1.09f;sh=.24f*sh+.19f*(map.cover(p+a)+map.cover(p-a)+map.cover(p+b)+map.cover(p-b));
   }
   float ao=finish::occlusion(view,k,h.iz);
   V normal=ns[h.id];if(dot(normal,d)>0)normal=normal*(-1);
   c=color(w,p,ns[h.id],unit(d),material,1/h.iz,sh)*(1-.44f*ao);
   if(sh>.13f&&material!=ROAD&&material!=CURB){
    V bounce=probe.sample(localRay(p,unit(normal+Y*.57f)),{114,135,171},.68f);
    c=c+finish::mul(bounce,V{.094f,.104f,.121f})*(sh*(1-.66f*ao));
   }
   if(material==LEATHER||material==RUBBER){
     for(auto actor:w.actors)if(actor.kind!=1){
      V q=p-actor.p;
      float contact=sq(q.x/.26f)+sq((q.y+.57f)/.19f)+sq(q.z/.31f);
      c=c*(1-.68f*expf(-contact));
     }
   }
   if(material==ROAD||material==CURB)c=c*(1-.34f*sh)+V{1,5,15}*sh;
   if(material==CURB&&f>=170&&p.y<.18f&&fabsf(p.x+74)<1.1f){
     float foot=31.56f-.085f*e(f,260,274);
     float s=sq((p.x+74)*6.55f)+sq((fabsf(p.z-foot)-.114f)*9.5f);
     c=c*(1-.59f*expf(-s)-.16f*expf(-.23f*s));
   }
   if(material==ROAD&&p.x<-39&&p.x>-87&&p.z>22&&p.z<43){
    float facade=30.5f+1.45f*sinf(p.x*.31f)+.63f*cosf(p.x*.46f);
    c=mix(c,c*.56f+V{2,6,21},smooth((facade-p.z)*2.35f));
   }
  }
  if(cel.pix[k]>=0&&cel.iz[k]>h.iz*(f>=202&&f<=278?.979f:1.f)){
    int rgb=cel.pix[k];c={float(rgb>>16),float((rgb>>8)&255),float(rgb&255)};
    h.iz=cel.iz[k];
  }
  if(windows&&windows->z[k].iz>h.iz){
   auto face=glass.faces[windows->z[k].id];V n=unit(cross(face.b-face.a,face.c-face.a)),v=unit(d);
   V p=view.eye+d*(1/windows->z[k].iz);V r=v-n*(2*dot(n,v));V env=probe.sample(localRay(p,r),sky(r));
   float a=face.mat==37?.57f:.22f;
   if((f>23&&f<66)||in)a*=.225f;
   float sunDot=sat(dot(r,unit({.49,.88,-.765})));
   float facing=sat(fabsf(dot(v,n)));
   float reflection=a*.46f+.64f*finish::fifth(1-facing);
   if(face.mat==37)reflection+=.09f;
   c=finish::mul(c,V{.94f,.974f,.99f})*(.935f+.065f*facing);
   c=mix(c,V{23,46,78}*.52f+env*.78f,reflection)+V{198,192,181}*powf(sunDot,204)*((in||(f>23&&f<66))?.34f:.93f);
   
  }
  if(cel.pix[k]<0){
   float h=sat((std::max({c.x,c.y,c.z})-202.f)/94.f);
   c=mix(c,V{222,217,206}+(c-V{222,217,206})*.53f,h*.69f);
  }
  float x=(k%view.W)/float(view.W)-.5f,y=(k/view.W)/float(view.H)-.5f;
  c=c*(1.055f-.228f*(x*x+y*y))+V{1,1,1}*((rnd(k)-.5f)*4);
  out[k*3]=std::clamp(c.x,0.f,255.f);out[k*3+1]=std::clamp(c.y,0.f,255.f);out[k*3+2]=std::clamp(c.z,0.f,255.f);
 }
 delete windows;return out;
}
int main(int argc,char**argv){
 if(argc==2&&std::string(argv[1])=="--contacts"){
  City probeCity;probeCity.checking=true;float gap=1e6f;int count=0;
  for(int frame=121*4;frame<279*4;frame++){
   float t=frame*.25f;
   auto& b=probeCity.boxes;b.clear();probeCity.moving(t,0);
   if(b.size()!=6){fprintf(stderr,"Expected six checkpoint cars at %.2f. Update the test for the new shot.\n",t);return 4;}
   for(int i=0;i<b.size();i++)for(int j=0;j<i;j++){
    float dx=fabsf(b[i].x-b[j].x)-b[i].rx-b[j].rx;
    float dz=fabsf(b[i].z-b[j].z)-b[i].rz-b[j].rz;
    if(dx<=0&&dz<=0){fprintf(stderr,"Overlap at %.2f between cars %d and %d\n",t,j,i);return 5;}
    gap=std::min(gap,hypotf(std::max(0.f,dx),std::max(0.f,dz)));count++;
   }
  }
  printf("%d checkpoint pair checks. Minimum envelope gap %.3f m\n",count,gap);return 0;
 }
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 if(!std::ifstream("art.rgb",std::ios::binary).read((char*)art,sizeof art))return 2;
 for(int i=0;i<512*512;i++)noiseTile[i]=rnd(i);
 if(!std::ifstream("grain.raw",std::ios::binary).read((char*)grainMap,65536))return 4;
 base.build();
 int width=atoi(argv[1]);
 for(int j=2;j<argc;j+=4){
  std::thread workers[4];std::vector<unsigned char> pix[4];
  int n=std::min(4,argc-j);
  for(int i=0;i<n;i++)workers[i]=std::thread([&,i](){pix[i]=draw(atoi(argv[i+j]),width);});
  for(int i=0;i<n;i++){workers[i].join();fwrite(pix[i].data(),1,pix[i].size(),stdout);}
 }
}


