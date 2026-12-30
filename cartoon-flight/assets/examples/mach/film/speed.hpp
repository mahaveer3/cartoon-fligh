// Camera and ground move on the same 30 fps clock as the impact stems.
struct Lens {
 Key key;
 V fwd,right,up;
 float focal,beat,cabin;
 Lens(float frame,int width){
  float t=std::clamp(frame/30.f,0.f,10.f);
  key=camera(t);
  auto bump=[&](float c,float w){float x=(t-c)/w;return expf(-x*x);};
  float near1=bump(3.58f,.51f),near2=bump(7.88f,.46f);
  cabin=smooth((t-2.55f)*3.1f)*smooth((4.52f-t)*3.1f)+smooth((t-7.03f)*3.3f)*smooth((8.72f-t)*3.3f);
  key.fov+=13*bump(1.55f,.60f)-8*(near1+near2)-5*bump(9.72f,.52f);
  key.bank+=-6*bump(1.6f,.83f)+6*bump(4.85f,.56f)-6*bump(6.72f,.56f)+9*bump(9.77f,.72f);
  key.aim.y-=.21f*near1+.43f*near2;
  float dx=0,dy=0,zoom=1,roll=0;
  beat=0;
  for(int j=0;j<3;j++){
   float a=frame-hits[j],d=std::max(0.f,a);
   float kick=(a<0?smooth(1+a/2.45f):expf(-d/4.3f));
   float recoil=kick*cosf(.94f*d);
   float strength=j==0?1.f:j==1?.62f:1.34f;
   beat+=strength*kick;
   zoom+=strength*(.24f*kick+.045f*recoil-.08f*expf(-powf((a+4.0f)/2.25f,2)));
   dy+=strength*(.028f*recoil-.009f*kick*sinf(1.7f*d));
   dx+=(j==2?-1:1)*strength*.015f*kick*cosf(1.51f*d);
   roll+=(j==2?-1:1)*strength*2.2f*recoil;
  }
  float s=(.72f+.52f*t/10+.22f*smooth((t-6.6f)*8))*(1-.77f*cabin);
  // Low-frequency airframe buffet and faster, smaller mechanical motion.
  dx+=s*(.0036f*sinf(frame*1.29f)+.0024f*sinf(frame*.61f+.9f)+.0012f*sinf(frame*2.57f));
  dy+=s*(.0052f*sinf(frame*1.75f)+.0039f*sinf(frame*.78f)+.0028f*sinf(frame*2.62f+1.7f));
  key.bank+=roll+s*(.45f*sinf(frame*.82f)+.21f*sinf(frame*1.66f)) - flight.roll.x*57.296f;
  focal=width*.5f*zoom/tanf(key.fov*.008726646f);
  fwd=unit(key.aim-key.eye);right=unit(cross(fwd,{0,1,0}));up=cross(right,fwd);
  float a=key.bank*.0174533f;
  right=right*cosf(a)+up*sinf(a);up=cross(right,fwd);
  fwd=unit(fwd+(right*dx+up*dy)*(width/focal));right=unit(cross(fwd,up));up=cross(right,fwd);
 }
};
// Accelerated cinematic track. Speed increases on each cue, with a passing surge.
inline float ground(float t){
 float d=t*251;
 for(int j=0;j<3;j++){
  float q=std::max(0.f,t-hits[j]/30.f);
  d+=q*(j==0?87:j==1?98:190)+(j==2?139:88)*(1-expf(-q*5.7f));
 }
 return d;
}
