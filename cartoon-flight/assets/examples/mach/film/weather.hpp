std::vector<unsigned char> bank(4096*2048*4);
inline float field(float u,float v,int ch){
 int x=int(floorf(u)),y=int(floorf(v));u-=x;v-=y;
 auto at=[&](int x,int y){return bank[4*((x&4095)+4096*(y&2047))+ch];};
 return ((at(x,y)*(1-u)+at(x+1,y)*u)*(1-v)+(at(x,y+1)*(1-u)+at(x+1,y+1)*u)*v)/255.f;
}
inline V cloudsOver(V c,float px,float py,float x,float y,float east,float south,float down,float B,float H){
 auto range=[&](float height){float h=H-height;return h*(2*B-h)/(B*down+sqrtf(std::max(0.f,B*B*down*down-h*(2*B-h))));};
 float a=range(3),b=range(11);
 float u0=px*1.28f,v0=py*1.74f;
 float shade=field(x*1.28f+42,y*1.74f-3,2);
 c=mix(c,V{18,43,92},.45f*shade);
 float f=0,lum=0;
 for(int i=0;i<12&&f<.995f;i++){
 float z=(11.5f-i)/12.f,r=a+(b-a)*z;
 float u=u0+east*r*3.57f,v=v0+south*r*3.57f;
 float mass=field(u,v,0)-.085f;
 if(mass<z-.09f)continue;
 float occlusion=field(u,v,1);
 float w=(1-f)*smooth((mass-z+.09f)*5)*.92f;
 lum+=w*sat(.04f+.42f*occlusion+.46f*mass+.08f*z);
 f+=w;
 }
 V scatter=V{91,126,174}*f+V{181,147,98}*lum;
 c=c*(1-f)+scatter;
 float high=range(14);
 float thin=field(1700+u0+east*high*3.57f,v0+south*high*3.57f,3);
 return mix(c,{243,248,255},thin*.21f);
}

