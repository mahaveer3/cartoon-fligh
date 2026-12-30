LightMap shadow;
const V sun=unit({-.79f,.223f,.61f});
inline V sky(V d,float t){
 float h=sat(d.y),mu=sat(dot(d,sun));
 float glow=powf(mu,6);
 V mist=mix({255,198,143},{255,160,85},glow);
 V c=mix(mist,{81,178,219},1-expf(-4.2f*h));
 c=mix(c,{11,75,166},smooth((h-.11f)*1.72f));
 c=mix(c,V{255,192,130},glow*.46f);
 if(h>.02f){
  float r=1/(h+.035f),x=3*d.x*r+t*.043f,z=5*d.z*r;
  float m=.47f*noise(x,z)+.26f*noise(x*2.17f,z*2.17f)+.16f*noise(x*4.9f,z*4.9f)+.078f*noise(x*11,z*11)+.042f*noise(x*23,z*23);
  float alpha=smooth((m-.512f)*4)*smooth((h-.02f)*9);
  c=mix(c,mix({235,191,183},{255,249,223},smooth((m-.56f)*6)),alpha*.88f);
 }
 return c+V{90,66,39}*powf(mu,32)+V{160,126,75}*powf(mu,530)+V{200,212,226}*smooth((mu-.99966f)*14000);
}
#include "district.hpp"
inline V shade(V p,V n,int m,V d,float t,float dist){
 if(dot(n,d)>0)n=n*(-1);
 if(m>=Beach)return district(p,n,m,d,t,dist);
 float a=sat(dot(n,sun)),sunlit=shadow.light(p+n*.17f);
 float diffuse=sqrtf(a)*sunlit;
 float edge=1-sat(-dot(n,d));edge*=edge*edge;
 V c=V{163,196,225}+V{30,28,18}*n.y+V{112,71,26}*diffuse+V{45,41,30}*edge;
 if(m==BlueGlass||m==City||m==City2){
  V v=d-n*(2*dot(n,d));
  float x=(fabsf(n.x)>.85f?p.z:p.x+.43f*fabsf(p.z));
  float window=floorf(x/2.45f),fl=floorf(p.y/3.8f);
  float r=rnd(int(window)*273+int(fl)*527);
  float slope=sat(.44f+v.y+.16f*sinf(v.z*12));
  V glass=mix({7,29,65},{29,117,172},slope);
  float line=fabsf(remainderf(x,2.45f));
  glass=glass*(.83f+.25f*r)+V{63,135,152}*sq(sat(1-fabsf(v.y-.08f)*4));
  c=mix(glass,{239,180,104},r>.963f?.73f:0);
  if(v.y>.14f)c=mix(c,sky(v,t),.27f);
  if(line<.06f||fabsf(remainderf(p.y,3.8f))<.07f)c=c*.57f+V{18,20,31};
  float louvres=smooth(.21f-fabsf(remainderf(p.y,.56f)))*.42f;
  c=c*(.79f+.21f*sunlit-louvres);
  c=c+V{65,68,73}*edge+V{255,179,87}*powf(sat(dot(v,sun)),50);
  if(m!=BlueGlass)c=mix(c,m==City?V{81,123,155}:V{244,204,159},.66f);
 }else if(m==Fabric){
  float q=(p.y-9)/15;q-=floorf(q);
  float amount=.5f+.5f*cosf(pi*q);
  float seam=smooth(std::min(q,1-q)*17);
  float sides=smooth(fabsf(p.z)/(29.1f+.125f*p.y-.0011f*p.y*p.y));
  c=mix({255,244,206},{209,205,209},amount*.76f+sides*.21f)+V{12,13,11}*sunlit;
  c=mix({123,142,166},c,.52f+.48f*seam);
  c=c*(1-.19f*sides-.18f*(1-sunlit)*smooth((p.y-177)*.034f))+V{24,12,0}*smooth(1-fabsf(p.z)*.038f);
 }else if(m==Pad){
  float x=p.x-44,z=p.z,r=sqrtf(x*x+z*z);
  c=V{22,109,112}*(.9f+.17f*noise(x*3,z*3));
  if(fabsf(remainderf(x,2.0f))<.022f||fabsf(remainderf(z,2.f))<.022f)c=c*.78f;
  if(r>11.65f&&r<12.72f&&cosf(36*atan2f(x,z))>.72f)c={228,241,230};
  if(fabsf(r-9.6f)<.29f||r>13.5f)c={255,208,52};
  if((fabsf(x)<4.9f&&fabsf(fabsf(z)-2.65f)<.7f)||(fabsf(x)<.7f&&fabsf(z)<2.65f))c={255,251,233};
  c=c*(.8f+.27f*sunlit);
 }else if(m==Gold)c={244,179,72};
 else if(m==Wave)c={170,226,222};
 else if(m==Pearl)c=c*.95f+V{11,5,0};
 else if(m==Steel)c=c*.7f;
 else if(m==Sand)c=V{218,169,122}+V{37,47,46}*diffuse;
 else if(m==Leaf||m==LeafLit)c=(m==Leaf?V{9,80,66}:V{44,119,75})+V{67,58,9}*diffuse;
 else if(m==Trunk)c={111,78,70};
 else if(m==Stone)c=V{78,96,117}*(.74f+.55f*noise(p.x*1.3f,p.z*1.3f+p.y));
 else if(m==Roof)c={156,166,166};
 else if(m==Aqua)c={41,174,191};
 else if(m==Pool)c={36,206,209};
 else if(m==Red)c={255,74,37};
 else if(m==Tarmac)c={69,85,103};
 else if(m==Light)c={255,249,167};
 else if(m==Boat)c={250,253,255};
 float fog=1-expf(-.00029f*std::max(0.f,dist-150));
 return mix(c,mix({176,206,229},{255,211,174},powf(sat(dot(sun,d)),6)),fog);
}
