#define ASSET_ONLY
#include "model.cpp"
#include "pilot.cpp"
struct Flight:Hornet{
 float t;
 bool glass(int m)const override{return m==1;}
 V glaze(V p,V c)const override{
 if(p.z<2.1f)return {159,218,238};
 float a=p.x+.42f*p.y;
 if(fabsf(a-97)<.54f||p.y<16.9)return {25,39,57};
 float q=sat(1-fabsf(a-102)/1.4f)+.55f*sat(1-fabsf(a-127)/2);
 return mix(mix(c,{91,180,225},.14f),{222,248,255},.48f*q);
 }
 V paint(V p,int m,V c)const override{
 if(m==16)return mix(colors[m],{91,154,183},sat((p.y-16)/16)*.74f);
 if(m>=3)return colors[m];
 return Hornet::paint(p,m,c);
 }
 bool scene(float x,float y,V& c)const override{
 float h=.145f+.012f*sinf(1.1f*t);
 c=mix({29,92,155},{231,243,251},sat(y/h));
 if(y>h){
 float v=y-h;
 c=mix({88,174,203},{8,61,110},sat(v*1.55f));
 float r=sinf(370*v+2*sinf(120*v))*sinf(33*x-9*t-30*v);
 if(r>.82)c=mix(c,{204,240,246},.45f*(r-.82f)/.18f);
 if(fmodf(x+10-t*(.3f+v)+floorf(66*v)*.73f,1)<.14f && fmodf(v*66,1)<.12f)c=c+V{24,28,28};
 }
 float k=1+.24f*t,u=(x-.56f-.055f*t)*k,v=(y-h-.044f)*k;
 if(v>-.076 && v<0 && u>.055 && u<.14)c={85,107,128};
 if(v>-.095 && v<-.06 && u>.073 && u<.124)c={54,74,94};
 if(v>-.134 && v<-.085 && fabsf(u-.094f)<.003)c={38,64,87};
 if(v>-.025 && v<.009 && fabsf(u)<.255)c={58,74,94};
 if(v>-.018 && v<-.014 && fabsf(u)<.253)c={247,190,68};
 if(v>=.009 && v<.064 && fabsf(u)<.233f-v*1.28f)c={32,53,77};
 if(v>=.064 && v<.07 && fabsf(u)<.19)c={202,238,250};
 return true;
 }
 Flight(int i){
 t=i/30.f;
 Face f;float gaze=smooth((i-76)/4.f),head=smooth((i-82)/9.f);
 float drop=smooth((i-47)/4.f)-1.15f*smooth((i-51)/7.f)+.15f*smooth((i-58)/6.f);
 f.look[0]=f.look[1]=-1+2*gaze;f.brow[0]=8*gaze;f.brow[1]=-7*gaze;
 f.mouth=drop*.9f;
 if(abs(i-68)<2)f.lid[0]=f.lid[1]=abs(i-68)*.35f;
 float wave=smooth((i-97)/11.f)-smooth((i-153)/10.f);
 Pilot p(f,20*head-10,true,wave,17*sinf((i-108)*.36f));
 for(int j=3;j<=12;j++)colors[j]=p.colors[j];
 colors[16]={28,46,65};
 for(auto a:p.faces){
 auto seat=[&](V b){return V{102+b.x*.034f,19.85f+b.y*.034f-drop*1.2f,b.z*.031f};};
 mat=a.mat==2?16:a.mat;tri(seat(a.a),seat(a.b),seat(a.c));
 }
 }
};
int main(int argc,char**argv){
 for(int i=0;i<180;i++){
 if(argc>1 && i!=0 && i!=55 && i!=120 && i!=179)continue;
 Flight a(i);float z=smooth(i/81.f);
 float kick=expf(-fabsf(i-50)*.15f)*sinf(i*1.7f);
 a.center={167-62*z,12+14*z+kick*.38f,0};
 char file[64];sprintf(file,"flight%03d.ppm",i);
 a.draw(file,{1,0,0},{0,1,0},380*powf(40.f/380,z),1280,720,true);
 }
}


