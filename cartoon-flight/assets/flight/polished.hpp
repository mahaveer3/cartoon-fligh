#include "smoothmetal.hpp"
#include "sunlight.hpp"
// Perspective rasterization with an opaque pass and two independent dielectric layers.
struct Buffer{float inv=0;int id=0;};
#include "weatherEarth.hpp"
void frame(Sky& jet,int width,int idx){
 Surface surf(jet.faces);
 const int W=width,H=W*9/16,N=W*H;
 float t=idx/30.f;
 auto cam=camera(t);cam.bank-=flight.roll.x*57.296f;
 if(!realtime){cam.bank+=.22f*sinf(idx*1.64f);cam.aim.y+=.0017f*sqrtf(dot(cam.eye-cam.aim,cam.eye-cam.aim))*sinf(idx*2.37f);}
 if(orbitEffects){
 auto bump=[&](float t0,float duration){float u=(t-t0)/duration;return expf(-u*u);};
 float close=bump(3.58f,.51f)+bump(7.88f,.46f);
 cam.fov+=15*bump(1.55f,.60f)-9*close-7*bump(9.72f,.52f);
 cam.bank+=-10*bump(1.6f,.83f)+8*bump(4.85f,.56f)-11*bump(6.72f,.56f)+12*bump(9.77f,.72f);
 cam.aim.y-=.21f*close+.22f*bump(7.88f,.38f);
 }
 V F=unit(cam.aim-cam.eye),R=unit(cross(F,{0,1,0})),U=cross(R,F);
 float a=cam.bank*.0174533f;R=R*cosf(a)+U*sinf(a);U=cross(R,F);
 float f=W*.5f/tanf(cam.fov*.008726646f);
 std::vector<Buffer> depth[3];for(auto& d:depth)d.resize(N);
 std::vector<V> normals(jet.faces.size());
 auto view=[&](V p){p=p-cam.eye;return V{dot(p,R),dot(p,U),dot(p,F)};};
 auto project=[&](V p){return V{W*.5f+p.x*f/p.z,H*.5f-p.y*f/p.z,1.f/p.z};};
 for(int id=0;id<jet.faces.size();id++){
 auto tri=jet.faces[id];auto& layer=depth[tri.mat==23?2:tri.mat==24?1:0];
 V pts[]={view(tri.a),view(tri.b),view(tri.c)},clip[5];int n=0;
 for(int i=0;i<3;i++){
 V p=pts[i],q=pts[(i+1)%3];
 if(p.z>=.25f)clip[n++]=p;
 if((p.z>=.25f)!=(q.z>=.25f))clip[n++]=mix(p,q,(.25f-p.z)/(q.z-p.z));
 }
 if(n<3)continue;
 V norm=cross(tri.b-tri.a,tri.c-tri.a);
 if(dot(norm,norm)<1.e-15f)continue;
 normals[id]=unit(norm)*(dot(norm,cam.eye-tri.a)>0?1.f:-1.f);
 for(int j=2;j<n;j++){
 V p=project(clip[0]),q=project(clip[j-1]),r=project(clip[j]),u=q-p,v=r-p;
 float det=u.x*v.y-u.y*v.x;if(fabsf(det)<.0001f)continue;
 int x0=std::max(0,int(std::min({p.x,q.x,r.x}))),x1=std::min(W-1,int(std::max({p.x,q.x,r.x})));
 int y0=std::max(0,int(std::min({p.y,q.y,r.y}))),y1=std::min(H-1,int(std::max({p.y,q.y,r.y})));
 if(x1<x0)continue;
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 float l=((x-p.x)*v.y-(y-p.y)*v.x)/det,h=((y-p.y)*u.x-(x-p.x)*u.y)/det;
 if(l<-.00001f||h<-.00001f||l+h>1.00001f)continue;
 float z=p.z+u.z*l+v.z*h;
 auto& b=layer[y*W+x];if(z>b.inv)b={z,id};
 }
 }
 }
 std::vector<V> color(N);
 auto ray=[&](int k){return unit(F*f+R*(k%W-W*.5f)+U*(H*.5f-k/W));};
 V sun=unit({-.79f,.57f,.39f});SunMap shadows(jet,sun);
 for(int k=0;k<N;k++){
 V d=ray(k);auto b=depth[0][k];
 if(!b.inv){color[k]=atmosphere(d,t);continue;}
 V p=cam.eye+d*(1/(dot(d,F)*b.inv)),n=normals[b.id];
 int m=jet.faces[b.id].mat;
 n=surf.normal(b.id,p,n,d);
  float bright=sat(dot(n,sun)),rim=1-sat(-dot(n,d));
 V base=jet.colors[m];V c=m==3?base:jet.paint(p,m,base);

 float light=bright>.01f?shadows.lit(p,n):0;
 float key=light*smooth((bright-.05f)*1.95f);
 if(m>=11){
 float h=key*.72f+bright*.28f;
 c=V{c.x*(.845f+.19f*h),c.y*(.86f+.148f*h),c.z*(.94f+.04f*h)}+V{4,2,5};
 if(m==14)c=c+V{9,8,3};
 c=c*(1-.14f*smooth((p.y-14.25f)*1.55f)) + V{17,12,6}*(bright*light);
 }else{
 float h=.60f*key+.40f*bright;
 float spec=powf(sat(dot(n,unit(sun-d))),30)*light;
 float edge=rim*rim*rim*(.5f+.7f*h);
 c=c*(.55f+.46f*h)+V{0,6,21}*(1-h)+V{10,18,33}*h+
   V{118,131,158}*edge+V{77,72,62}*spec;
 if(m<8){
 float facing=sat(-dot(n,d));
 float sheen=powf(1-facing,3);
 V reflection=d+n*(2*facing);
 float skyline=smooth(1-fabsf(reflection.y+.14f)*4);
 float lower=smooth(-reflection.y*2);
 float glint=powf(sat(dot(reflection,sun)),73)*light;
 c=c*.85f+V{37,60,88}*((skyline+.5f*lower)*(.27f+sheen*.72f))+V{133,113,87}*glint+V{22,17,8}*(light*bright);
 if(m==0||m==2)c=c+V{46,73,110}*(sat(-n.y)*.31f);
 }
 if(m==9 || (m==8 && p.x>387 && p.y*p.y+p.z*p.z<98)){
 float hot=sat(1-(p.y*p.y+p.z*p.z)*.012f);
 c=c+V{255,102,21}*(.81f+.06f*sinf(idx*1.7f))+V{175,191,159}*hot*hot;
 }
 }
 color[k]=c;
 }

 // Integrate the light of a narrow plume along the viewing ray behind the nozzle.
 if(t>.33f){
 for(int k=0;k<N;k++){
  V d=ray(k);float r2=d.y*d.y+d.z*d.z;
 float z=-(cam.eye.y*d.y+cam.eye.z*d.z)/std::max(r2,.001f);
 if(z<=0)continue;
 V p=cam.eye+d*z;float length=p.x-389;
 if(length<0||length>290)continue;
 if(depth[0][k].inv*z*dot(d,F)>1)continue;
 float spread=9+.04f*length;
 float a=(p.y*p.y+p.z*p.z)/(spread*spread);
 float falloff=expf(-length/87)*smooth(length/6)*smooth((t-.33f)*2);
 float pulse=.93f+.07f*sinf(length*.19f-idx*1.22f);
 color[k]=color[k]+(V{245,83,17}*expf(-a)+V{193,201,165}*expf(-a*3.6f)+V{40,56,80}*expf(-a*.21f))*falloff*pulse;
 }
 }
 for(int pass=1;pass<=2;pass++){
 auto src=color;
 for(int k=0;k<N;k++){
 auto g=depth[pass][k];if(g.inv<=depth[0][k].inv)continue;
 V n=normals[g.id],d=ray(k);
 n=surf.normal(g.id,cam.eye+d*(1/(dot(d,F)*g.inv)),n,d);float co=sat(-dot(d,n)),eta=1/1.5f,ct=sqrtf(1-eta*eta*(1-co*co));
 V internal=d*eta+n*(eta*co-ct);
 // Parallel exit interface returns the ray to its original direction after a lateral shift.
 V offset=(internal-d*dot(d,internal))*((pass==1?.026f:.085f)*f*g.inv/ct);
 int x=std::clamp(int(k%W+dot(offset,R)+.5f),0,W-1);
 int y=std::clamp(int(k/W-dot(offset,U)+.5f),0,H-1);
 int s=y*W+x;if(depth[0][s].inv>=g.inv)s=k;
 V reflect=d+n*(2*co);
 float fresnel=(pass==1?.115f:.092f)+.87f*powf(1-co,5);
 V glare=atmosphere(reflect,t)+V{600,527,368}*powf(sat(dot(reflect,sun)),120);
 float stripe=std::abs(reflect.y-.47f-.11f*reflect.z);
 glare=glare+V{132,168,188}*smooth(1-stripe/.105f);
 V transmitted=src[s]*.985f+V{1,2,4};
 float luminous=sat(dot(src[s],{.30,.59,.11})/135);
 float horizon=smooth(1-fabsf(reflect.y+.139f)/.053f);
 float sheen=smooth(1-fabsf(reflect.x*.67f+reflect.z*.72f+reflect.y*.18f-.25f)/.14f);
 float strength=(.18f+.82f*luminous);
 V shine=V{109,161,213}*((.15f*sheen+.26f*horizon)*strength);
 if(pass==1)shine=shine+V{48,95,155}*(.52f*sat(reflect.y+.36f)*strength);
 color[k]=mix(transmitted,glare,fresnel)+shine;
 }
 }
 if(t<1.32f){
 V q=V{390,0,0}-cam.eye;float scale=f/dot(q,F),x0=W*.5f+dot(q,R)*scale,y0=H*.5f-dot(q,U)*scale;
 for(int k=0;k<N;k++){float x=(k%W-x0)/(14*scale),y=(k/W-y0)/(14*scale);color[k]=color[k]+V{85,33,5}*(expf(-x*x-y*y)*smooth((1.32f-t)/.75f));}
 }
 std::vector<unsigned char> rgb(3*N);
 for(int k=0;k<N;k++){V c=color[k];
 if(depth[0][k].inv>0||depth[1][k].inv>0||depth[2][k].inv>0){
 c=filmGrade(c);float y=dot(c,{.299,.587,.114});c=mix({y,y,y},c,1.13f);
 }rgb[3*k]=std::clamp(c.x,0.f,255.f);rgb[3*k+1]=std::clamp(c.y,0.f,255.f);rgb[3*k+2]=std::clamp(c.z,0.f,255.f);}
 char name[50];sprintf(name,"polish%03d.ppm",idx);std::ofstream out(name,std::ios::binary);out<<"P6\n"<<W<<" "<<H<<"\n255\n";out.write((char*)rgb.data(),rgb.size());
}

