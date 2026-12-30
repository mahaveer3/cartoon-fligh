#pragma once
// Requires the perspective pass. Units are metres, seconds and radians.
namespace finish{
struct Surface{float rough,metal,coat;};
inline float fifth(float a){float b=a*a;return b*b*a;}
inline V mul(V a,V b){return {a.x*b.x,a.y*b.y,a.z*b.z};}
inline V lin(V a){return mul(a,a)*(1.f/65025);}
inline V encode(V a){return V{sqrtf(sat(a.x)),sqrtf(sat(a.y)),sqrtf(sat(a.z))}*255;}
inline V brdf(V base,V n,V toEye,V light,V env,Surface mat,float shadow){
 float nv=std::max(.001f,dot(n,toEye)),nl=sat(dot(n,light));
 V halfV=unit(toEye+light+Y*.0001f);
 float nh=sat(dot(n,halfV)),vh=sat(dot(toEye,halfV)),a=sq(mat.rough),a2=a*a;
 float D=a2/(pi*sq(nh*nh*(a2-1)+1));
 float k=sq(mat.rough+1)*.125f;
 float vis=.25f/((nv*(1-k)+k)*(nl*(1-k)+k));
 V one{1,1,1},f0=mix(one*.041f,lin(base),mat.metal);
 V spec=(f0+(one-f0)*fifth(1-vh))*(vis*D*nl*(1-shadow)*1.65f);
 V fres=f0+(one-f0)*fifth(1-nv);
 V albedo=lin(base);
 V diffuse=mul(albedo,V{.35,.41,.55}*(.79f+.21f*n.y)+V{1.03,.956,.86}*(nl*(1-shadow)))*(1-.87f*mat.metal);
 return encode(diffuse+mul(spec,{1,.95,.82})+mul(lin(env),fres)*(mat.coat*(1-.55f*mat.rough)));
}
// A local environment probe samples actual projected geometry in four directions.
struct Probe{
 static constexpr int S=198,H=352;
 std::vector<V> tex;
 template<class Shader>void capture(V p,const Mesh &scene,Shader shade){
  tex.resize(S*H*4);
  for(int i=0;i<4;i++){
   V dir=i==0?Z:i==1?X:i==2?Z*(-1):X*(-1);
   Pass v({0,p,p+dir,90,0},S,scene,false);
   for(int j=0;j<S*H;j++){
    auto h=v.z[j];V d=v.ray(j);
    tex[i*S*H+j]=shade(h.iz?scene.faces[h.id].mat:-1,p+d*(h.iz?1/h.iz:0),unit(d));
   }
  }
 }
 V sample(V d,V sky,float blur=0)const{
  bool x=fabsf(d.x)>fabsf(d.z);int k=x?(d.x>0?1:3):(d.z>0?0:2);
  float w=x?fabsf(d.x):fabsf(d.z);if(d.y<-.83f)return V{74,70,75};if(w<.52f||tex.empty())return sky;
  float r=(k==0?-d.x:k==1?d.z:k==2?d.x:-d.z)/w;
  float u=std::clamp((r+1)*S*.5f,0.f,float(S-1.01f)),v=std::clamp(H*.5f-d.y/w*S*.5f,0.f,float(H-1.01f));
  int i=k*S*H+int(v)*S+int(u);u-=int(u);v-=int(v);
  V sharp=mix(mix(tex[i],tex[i+1],u),mix(tex[i+S],tex[i+S+1],u),v);
  if(blur>.01f){
   int x=(i%S),y=(i/S)%H, radius=std::max(1,int(blur*14));
   int row=i-x;
   V soft=(tex[row+std::max(0,x-radius)]+tex[row+std::min(S-1,x+radius)]
     +tex[i-S*std::min(y,radius)]+tex[i+S*std::min(H-1-y,radius)])*.25f;
   sharp=mix(sharp,soft,sat(blur*1.25f));
  }
  return mix(sky,sharp,smooth((w-.52f)*9));
 }
};
// Short-range screen-space ambient occlusion, paired samples cancel flat slopes.
inline float occlusion(const Pass &v,int i,float iz){
 int r=std::clamp(int(iz*v.f*.095f),2,16);
 int x=i%v.W;if(x<r||x+r>=v.W||i<v.W*r||i>=v.W*(v.H-r))return 0;
 float amount=0;
 for(int offset:{r,r*v.W,(r/2)*(v.W+1),(r/2)*(v.W-1)}){
  float a=v.z[i+offset].iz/iz,b=v.z[i-offset].iz/iz;
  if(a>.79f&&a<1.35f&&b>.79f&&b<1.35f)amount+=sat((a+b-2.002f)*32.f);
 }
 return amount*.25f;
}
inline float bounce(float age,float speed,float gravity=9.81f,float restitution=.39f){
 if(age<=0)return 0;
 for(int j=0;j<5;j++){
  float flight=2*speed/gravity;
  if(age<flight)return age*(speed-.5f*gravity*age);
  age-=flight;speed*=restitution;
 }
 return 0;
}
inline float response(float age,float frequency,float damping){
 if(age<=0)return 0;return expf(-damping*age)*sinf(age*frequency);
}
inline float wheelAngle(float travel,float radius){return travel/radius;}
}

