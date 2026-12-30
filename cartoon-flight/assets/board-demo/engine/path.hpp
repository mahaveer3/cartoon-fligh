// Seconds, camera position, point of interest, horizontal field of view, roll
struct Key{float time;V eye,aim;float fov,bank;};
Key path[]={
#include "keys.inc"
};
Key camera(float t){
 int i=0;while(path[i+1].time<t)i++;
 Key a=path[std::max(i-1,0)],b=path[i],c=path[i+1],d=path[std::min(i+2,int(std::size(path))-1)];
 float dt=c.time-b.time,u=(t-b.time)/dt;
 auto eval=[&](auto f){
 float p=f(a),q=f(b),r=f(c),s=f(d);
 auto slope=[](float l,float r){return l*r<=0?0.f:2*l*r/(l+r);};
 float m=(r-q)/dt,l=i?slope((q-p)/(b.time-a.time),m):m,h=d.time>c.time?slope(m,(s-r)/(d.time-c.time)):m;
 return q+(r-q)*smooth(u)+dt*u*(1-u)*(l*(1-u)-h*u);
 };
 #define P(k) eval([](Key v){return v.k;})
 return {t,{P(eye.x),P(eye.y),P(eye.z)},{P(aim.x),P(aim.y),P(aim.z)},P(fov),P(bank)};
 #undef P
}
