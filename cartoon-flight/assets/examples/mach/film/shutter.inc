// Motion vectors are evaluated from the previous shutter position. Mask
// samples at the silhouette to keep clouds from bleeding across the airframe.
 Lens prev(idx-1.f,W);
 float delta=(ground(t)-ground(t-1.f/30))/2.59f;
 float roll=.16f*sinf(t*1.3f)-.07f,cr=cosf(roll),sr=sinf(roll);
 float maxSky=W*(.063f+.039f*lens.beat);
 for(int k=0;k<N;k++){
  int x=k%W,y=k/W;
  float iz=std::max({depth[0][k].inv,depth[1][k].inv,depth[2][k].inv});
  bool solid=iz>0;
  V v=F+R*((x-W*.5f)/f)+U*((H*.5f-y)/f);
  if(solid)v=v+(cam.eye-prev.key.eye)*iz;
  else {
   // A screen ray intersects the moving cloud deck below the horizon.
   float down=-v.y*cr+v.z*sr;
   float fade=smooth((down-.138f)*7.f);
   v.x-=delta*down*fade/59;
  }
  float pf=prev.focal/std::max(.24f,dot(v,prev.fwd));
  float vx=W*.5f+dot(v,prev.right)*pf-x,vy=H*.5f-dot(v,prev.up)*pf-y;
  float length=sqrtf(vx*vx+vy*vy+.001f);
  bool pilot=solid && depth[0][k].inv && jet.faces[depth[0][k].id].mat>=11;
  float cap=solid?(pilot?.0024f:.007f+.007f*lens.beat)*W:maxSky;
  float shutter=solid?(pilot?.115f:.24f+.13f*lens.beat):.76f+.22f*lens.beat;
  float extent=std::min(cap,length*shutter);
  V c=color[k];
  if(extent>1.4f){
   int n=std::min(21,2+int(extent*.72f));
   float inv=extent/(length*n),total=solid?(pilot?float(n)*.9f:n*.34f):1;
   c=c*total;
   for(int h=0;h<n;h++){
    float u=(h-.39f*n)*inv;
    int i=int(x+vx*u+.5f),j=int(y+vy*u+.5f);
    if(i<0||j<0||i>=W||j>=H)continue;
    int q=j*W+i;
    if(solid != (depth[0][q].inv>0||depth[1][q].inv>0||depth[2][q].inv>0))continue;
    c=c+color[q];total++;
   }
   c=c*(1/total);
  }
  float glow=lens.beat*.068f;
  c=c*(1+glow)+V{5,8,13}*glow;
  rgb[3*k]=std::clamp(c.x,0.f,255.f);rgb[3*k+1]=std::clamp(c.y,0.f,255.f);rgb[3*k+2]=std::clamp(c.z,0.f,255.f);
 }
