struct Camera{
 V eye,F,R,U;
 int W,H;
 float f;
 Camera(Key key,int w):eye(key.eye),W(w),H(w*16/9){
  F=unit(key.aim-eye);R=unit(cross(F,Y));U=cross(R,F);
  float a=key.bank*pi/180;R=R*cosf(a)+U*sinf(a);U=cross(R,F);
  f=.5f*W/tanf(key.fov*pi/360);
 }
 V ray(int k)const{return F+R*((k%W-W*.5f)/f)+U*((H*.5f-k/W)/f);}
 V view(V p)const{p=p-eye;return {dot(p,R),dot(p,U),dot(p,F)};}
 V proj(V a)const{return {W*.5f+a.x*f/a.z,H*.5f-a.y*f/a.z,1/a.z};}
};
struct HitFace {float iz=0;int id=0;};
struct Pass:Camera{
 std::vector<HitFace> z;
 Pass(Key cam,int w,const Mesh& world,bool mirror):Camera(cam,w),z(W*H){
  for(int i=0;i<(int)world.faces.size();i++){
   auto tr=world.faces[i];V a[]={tr.a,tr.b,tr.c};
   if(mirror&&std::max({tr.a.y,tr.b.y,tr.c.y})<.05f)continue;
   V pts[5];int count=0;
   for(auto& p:a){if(mirror)p.y=-p.y;p=view(p);}
   for(int j=0;j<3;j++){
    V p=a[j],q=a[(j+1)%3];
    if(p.z>.055f)pts[count++]=p;
    if((p.z>.055f)!=(q.z>.055f))pts[count++]=mix(p,q,(.055f-p.z)/(q.z-p.z));
   }
   for(int j=2;j<count;j++){
    V p=proj(pts[0]),b=proj(pts[j-1]),c=proj(pts[j]),u=b-p,v=c-p;
    float det=u.x*v.y-v.x*u.y;if(fabsf(det)<.0001f)continue;
    int left=std::max(0,(int)std::min({p.x,b.x,c.x})),right=std::min(W-1,(int)std::max({p.x,b.x,c.x}));
    int top=std::max(0,(int)std::min({p.y,b.y,c.y})),bottom=std::min(H-1,(int)std::max({p.y,b.y,c.y}));
    if(right<left)continue;
    for(int y=top;y<=bottom;y++)for(int x=left;x<=right;x++){
     float r=((x-p.x)*v.y-(y-p.y)*v.x)/det,h=((y-p.y)*u.x-(x-p.x)*u.y)/det;
     if(r<-.00001f||h<-.00001f||r+h>1.00001f)continue;
     auto &hit=z[y*W+x];float iz=p.z+r*u.z+h*v.z;
     if(iz>hit.iz)hit={iz,i};
    }
   }
  }
 }
};
struct LightMap {
 V dir,right,up;
 static constexpr int w=2048;
 std::vector<float> depth;
 V project(V p)const{p=p-Y*125;return {1024+dot(p,right)*4,1024+dot(p,up)*4,dot(p,dir)};}
 void bake(const Mesh& world,V sun){
  dir=sun;right=unit(cross(dir,Y));up=cross(right,dir);
  depth.resize(w*w,-1e6f);
  for(auto tr:world.faces){
   V p=project(tr.a),b=project(tr.b),c=project(tr.c),u=b-p,v=c-p;
   float det=u.x*v.y-v.x*u.y;if(fabsf(det)<1.e-5f)continue;
   int left=std::max(0,(int)std::min({p.x,b.x,c.x})),right=std::min(w-1,(int)std::max({p.x,b.x,c.x}));
   for(int y=std::max(0,(int)std::min({p.y,b.y,c.y}));y<=std::min(w-1,(int)std::max({p.y,b.y,c.y}));y++)for(int x=left;x<=right;x++){
    float r=((x-p.x)*v.y-(y-p.y)*v.x)/det,h=((y-p.y)*u.x-(x-p.x)*u.y)/det;
    if(r<0||h<0||r+h>1)continue;
    depth[y*w+x]=std::max(depth[y*w+x],p.z+r*u.z+h*v.z);
   }
  }
 }
 float light(V p)const{
  V q=project(p);
  if(q.x<1||q.y<1||q.x>w-3||q.y>w-3)return 1;
  int ix=int(q.x),iy=int(q.y);float x=q.x-ix,y=q.y-iy,z=q.z+.52f;
  int k=iy*w+ix;
  return (1-y)*((1-x)*(depth[k]<z)+x*(depth[k+1]<z))+y*((1-x)*(depth[k+w]<z)+x*(depth[k+w+1]<z));
 }
};
float noiseTile[512*512];
inline float noise(float x,float y){
 int a=int(floorf(x)),b=int(floorf(y));x-=a;y-=b;
 auto f=[](int a,int b){return noiseTile[(a&511)+((b&511)<<9)];};
 return (1-y)*((1-x)*f(a,b)+x*f(a+1,b))+y*((1-x)*f(a,b+1)+x*f(a+1,b+1));
}


