#include "model.hpp"
#include "crew.hpp"
struct Installed:X15 {
 bool glass(int m)const override{return m==23;}
 V glaze(V p,V c)const override{return c*.88f+V{12,21,30};}
 bool open=false;
 V paint(V p,int m,V c)const override{
 if(m>=11)return c*.65f+colors[m]*.35f;
 if(m==3)return c;
 return X15::paint(p,m,c);
 }
 Installed(){
 colors[23]={109,161,190};
 auto orig=faces;faces.clear();
 for(auto t:orig){
 if(t.mat!=0&&t.mat!=3){faces.push_back(t);continue;}
 using Poly=std::vector<V>;
 Poly inside={t.a,t.b,t.c};
 auto emit=[&](const Poly& p,int m){for(int i=2;i<int(p.size());i++)faces.push_back({p[0],p[i-1],p[i],m});};
 auto cut=[&](V n,float k){
 Poly in,out;
 for(int j=0;j<int(inside.size());j++){
 V a=inside[j],b=inside[(j+1)%inside.size()];float u=dot(n,a)-k,v=dot(n,b)-k;
 (u>=0?in:out).push_back(a);
 if((u>=0)!=(v>=0)){V q=mix(a,b,u/(u-v));in.push_back(q);out.push_back(q);}
 }
 emit(out,t.mat);inside=in;
 };
 if(t.mat==0){cut({0,1,0},8);cut({1,0,0},95);cut({-1,0,0},-119);cut({0,0,1},-5.6);cut({0,0,-1},-5.6);}
 else{
 // Remove canopy underside, retain roof and split glazing at the center post.
 cut({1,0,0},94);cut({-1,0,0},-116);
 if((t.a.y+t.b.y+t.c.y)/3<10)continue;
 cut({0,1,0},11.6);cut({0,-1,0},-16.5);cut({.54,-1,0},37.5);
 cut({-1,0,0},-113);
 float d=(t.a.z+t.b.z+t.c.z)>0?1:-1;
 cut({0,0,d},.65);emit(inside,23);
 }
 }
 }
 void add(const Crew& c){for(int i=11;i<23;i++)colors[i]=c.colors[i];faces.insert(faces.end(),c.faces.begin(),c.faces.end());}
};
