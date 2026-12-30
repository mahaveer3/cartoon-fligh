// Orthographic light-space depth, in drawing units. Glass transmits sunlight.
struct SunMap{
 static constexpr int w=2700,h=1600;
 V sun,r,u;
 std::vector<float> depth;
 V project(V p)const{return {w*.5f+9*dot(p-V{193,0,0},r),h*.5f+9*dot(p,u),dot(p,sun)};}
 SunMap(const Sky& jet,V s):sun(s),r(unit(cross({0,0,1},s))),u(cross(s,r)),depth(w*h,-1e5f){
 for(auto& tri:jet.faces){
 if(tri.mat==23||tri.mat==24)continue;
 V a=project(tri.a),b=project(tri.b),c=project(tri.c),e=b-a,g=c-a;
 float det=e.x*g.y-g.x*e.y;if(fabsf(det)<1e-5f)continue;
 int x0=std::max(0,int(std::min({a.x,b.x,c.x}))),x1=std::min(w-1,int(std::max({a.x,b.x,c.x})));
 int y0=std::max(0,int(std::min({a.y,b.y,c.y}))),y1=std::min(h-1,int(std::max({a.y,b.y,c.y})));
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
 float x=((i-a.x)*g.y-(j-a.y)*g.x)/det,y=((j-a.y)*e.x-(i-a.x)*e.y)/det;
 if(x>=0&&y>=0&&x+y<=1)depth[j*w+i]=std::max(depth[j*w+i],a.z+x*e.z+y*g.z);
 }
 }
 }
 float lit(V p,V n)const{
 V q=project(p+n*.18f);int i=int(q.x),j=int(q.y);
 if(i<2||j<2||i>=w-3||j>=h-3)return 1;
 float fx=q.x-i,fy=q.y-j,s=0;
 for(int y=-1;y<=2;y++)for(int x=-1;x<=2;x++){
 float wt=(2-fabsf(x-fx))*(2-fabsf(y-fy));
 s+=wt*smooth((q.z+.22f-depth[(j+y)*w+i+x])*6);
 }
 return s/16;
 }
};
inline V filmGrade(V c){
 float y=dot(c,{.299,.587,.114});
 float mid=smooth((y-23)/99)*smooth((265-y)/112);
 float lift=smooth((y-42)/53);
 V a=mix(V{y,y,y},c,1.035f);
 return a+V{6,-1,2}*(1-lift)+V{21,14,7}*mid+V{7,3,-3}*lift;
}

