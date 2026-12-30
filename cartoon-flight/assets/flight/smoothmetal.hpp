#include <unordered_map>
// Interpolate normals over curved surfaces while retaining hard breaks at panel edges.
struct Surface{
 struct Patch{V a,b,c;bool curved=false;};
 std::vector<Patch> patches;
 const std::vector<Tri>& faces;
 static unsigned long long key(V p){
 auto q=[](float x){return (unsigned long long)llround((x+100)*1000);};
 return (q(p.x)<<40)|(q(p.y)<<20)|q(p.z);
 }
 static bool roundPart(int m){return m==0||m==2||m==3||m==23||m==24;}
 Surface(const std::vector<Tri>& triangles):faces(triangles){
 std::unordered_map<unsigned long long,std::vector<V>> at;
 patches.resize(faces.size());
 for(auto& t:faces)if(roundPart(t.mat)){
 V n=cross(t.b-t.a,t.c-t.a);if(dot(n,n)<1e-11f)continue;
 for(auto p:{t.a,t.b,t.c})at[key(p)].push_back(unit(n));
 }
 for(size_t j=0;j<faces.size();j++){
 auto& t=faces[j];if(!roundPart(t.mat))continue;
 V n=cross(t.b-t.a,t.c-t.a);if(dot(n,n)<1e-11f)continue;
 n=unit(n);
 auto avg=[&](V p){
 V sum{};for(auto v:at[key(p)]){float a=dot(n,v);if(fabsf(a)>.86f)sum=sum+v*(a<0?-1.f:1.f);}
 return unit(sum);
 };
 patches[j]={avg(t.a),avg(t.b),avg(t.c),true};
 }
 }
 V normal(int j,V p,V n,V d)const{
 const auto& l=patches[j];if(!l.curved)return n;
 auto& t=faces[j];V a=t.b-t.a,b=t.c-t.a,r=p-t.a;
 V m=cross(a,b);
 float inv=1.f/dot(m,m),x=dot(cross(r,b),m)*inv,y=dot(cross(a,r),m)*inv;
 V s=unit(l.a*(1-x-y)+l.b*x+l.c*y);
 if(dot(n,s)<0)s=s*(-1);
 return dot(s,d)<0?s:n;
 }
};
