#include "weather.hpp"
// NASA GIBS Blue Marble July 2004. Geographic tiles 81..92, 17..24 at level 7.
std::vector<unsigned char> globe(6144*4096*3);
bool loadEarth(){
 return std::ifstream(dataDir+"terrain.rgb",std::ios::binary).read((char*)globe.data(),globe.size()) ? true : false;
}
inline V terrain(float x,float y){
 x=std::clamp(x,0.f,6142.f);y=std::clamp(y,0.f,4094.f);
 int j=(int(y)*6144+int(x))*3;
 auto p=[](int i){return V{float(globe[i]),float(globe[i+1]),float(globe[i+2])};};
 float f=x-int(x);
 return mix(mix(p(j),p(j+3),f),mix(p(j+18432),p(j+18435),f),y-int(y));
}
V atmosphere(V d,float t){
 // The ground track advances along the nose direction (-X).
 float roll=realtime?flight.roll.x:.16f*sinf(t*1.3f)-.07f;
 if(realtime){float a=flight.pitch.x;d={d.x*cosf(a)+d.y*sinf(a),d.y*cosf(a)-d.x*sinf(a),d.z};}
 float down=-d.y*cosf(roll)+d.z*sinf(roll);
 float side=d.z*cosf(roll)+d.y*sinf(roll);
 float R=6371,H=realtime?flight.h*.001:67,B=R+H,K=H*(R+B),horizon=realtime?sqrtf(K)/B:.1439f;
 V haze{158,211,255};
 if(down<horizon){
 float v=horizon-down;
 return mix(mix({4,13,39},{21,83,163},sat(1-v*3.7f)),haze,expf(-v*22))+V{69,58,29}*expf(-v*98);
 }
 float dist=K/(B*down+sqrtf(std::max(0.f,B*B*down*down-K)));
 float east=-.927f*d.x+.375f*side,south=-.375f*d.x-.927f*side;
 float px=540+ground(t),py=1350+.2985f*ground(t);
 if(realtime){px=2740+flight.x*.002586f;py=2030+flight.x*.000769f;}
 float x=px+east*dist*2.79f,y=py+south*dist*2.05f;
 V c=(terrain(x-1.8f,y-.54f)+terrain(x,y)+terrain(x+1.8f,y+.54f))*(1/3.f);
 c=V{c.x*1.46f+4,c.y*1.53f+16,c.z*1.35f+27};
 float edge=std::min({x,6143-x,y,4095-y});
 float fade=std::max(1-sat(edge/380),smooth((dist-135)/620));
 c=cloudsOver(c,px,py,x,y,east,south,down,B,H);
  float hazeAmount=sat(.025f+dist*.00068f+fade*.66f);
 return mix(c,haze,hazeAmount)+V{69,58,29}*expf(-(down-horizon)*115);
}
