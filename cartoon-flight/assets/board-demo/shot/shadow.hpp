struct Shadow{
 static constexpr int w=1024;V center,sun=unit({.49,.88,-.765}),right=unit(cross(sun,Y)),up=cross(right,sun);float scale;
 std::vector<float> z;
 Shadow(V c,float span):center(c),scale(w/span),z(w*w,-1e6f){}
 V at(V p)const{p=p-center;return {512+dot(p,right)*scale,512+dot(p,up)*scale,dot(p,sun)};}
 void bake(const Mesh& world){
  for(auto &tr:world.faces){
   V p=at(tr.a),b=at(tr.b),c=at(tr.c),u=b-p,v=c-p;
   float det=u.x*v.y-v.x*u.y;if(fabsf(det)<.0001f)continue;
   int left=std::max(0,(int)std::min({p.x,b.x,c.x})),right=std::min(w-1,(int)std::max({p.x,b.x,c.x}));
   if(right<left)continue;
   for(int y=std::max(0,(int)std::min({p.y,b.y,c.y}));y<=std::min(w-1,(int)std::max({p.y,b.y,c.y}));y++)for(int x=left;x<=right;x++){
    float r=((x-p.x)*v.y-(y-p.y)*v.x)/det,h=((y-p.y)*u.x-(x-p.x)*u.y)/det;
    if(r<0||h<0||r+h>1)continue;
    z[y*w+x]=std::max(z[y*w+x],p.z+r*u.z+h*v.z);
   }
  }
 }
 float cover(V p)const{
  V a=at(p);if(a.x<1||a.y<1||a.x>w-3||a.y>w-3)return 0;
  int i=a.x,j=a.y,k=j*w+i;float x=a.x-i,y=a.y-j,h=a.z+2.1f/scale;
  return (1-y)*((1-x)*(z[k]>h)+x*(z[k+1]>h))+y*((1-x)*(z[k+w]>h)+x*(z[k+w+1]>h));
 }
};
