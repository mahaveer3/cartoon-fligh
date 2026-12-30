// Aircraft-local coordinates in drawing units. Decal artwork from decals.py.
std::vector<unsigned char> ink=std::vector<unsigned char>(12000000);
V paint(V p,int m,V c)const override{
 float x=p.x,y=p.y,z=fabsf(p.z),h=fabsf(y);
 V steel{164,169,171},dark{13,18,25},gold{242,179,68};
 auto line=[](float a,float step){return fabsf(remainderf(a,step));};
 auto joint=[&](float a,float b){
 if(fabsf(a)<.12f)return dark;
 if(fabsf(fabsf(a)-.48f)<.09f && line(b,1.13f)<.1f)return steel*.72f;
 return fabsf(a-.18f)<.09f?c*1.42f:c;
 };
 if(m>=8)return c;
 if(m==6){
 float u=(x-362)/24,v=h/9;
 if(v>1.18f && v<2.7f && u>-.68f && u<.2f)return joint(std::min({u+.68f,.2f-u,v-1.18f,2.7f-v})*16,h);
 if(h>25 && h<26)return dark;
 if(h>15 && h<28 && line(x-349,17)<.38f)return c*1.6f;
 return c*(.8f+.22f*sinf(atan2f(y,p.z)*48));
 }
 if(m==4||m==5){
 float lead=m==4?222+(z-21)*40/55.4f:322+(z-19)*44/42.75f;
 if(x-lead<.6f)return steel*.68f;
 if(m==4 && z<56 && x>283)return joint(std::min(x-283,56-z),z)*.78f;
 if(m==4 && z<56 && fabsf(x-282)<.45f && line(z,9)<1.3f)return steel;
 if(m==5 && fabsf(x-366)<.16f)return dark;
 if(m==4 && z>74)return joint(z-74,x);
 return joint(line(z-26,17),x);
 }
 if(m==3){
 float edge=std::min({x-94,113-x,y-11.6f,16.5f-y,(x-94)*.54f+12-y,z-.65f});
 if(edge>-.5f){
 if(edge<0)return dark;
 if(edge<.35f)return steel;
 float t=sat((y-12)/5);
 return mix({29,45,64},{191,172,128},t)+V{37,42,50}*sat(1-fabsf(x+y*.7f-116)*.42f);
 }
 if(fabsf(x-128)<.32f||fabsf(y-10.4f)<.15f)return dark;
 return c;
 }
 if(m==7 && h<31 && (fabsf(h-14)<.2f||fabsf(x-358)<.18f))return dark;
 if(m==7 && h>40)return joint(h-40,x);
 if((m==7&&y>15)||(m==0&&x>50&&x<129)||(m==2&&x>190&&x<247)){
 float u=x;
 if(p.z<0){
 if(m==7)u=705-x;
 else if(m==2)u=437-x;
 else if(x>115)u=243-x;
 else if(x>100 && y<3)u=216-x;
 else if(x>95 && y>=3)u=209-x;
 else if(x>87 && x<94)u=181.5f-x;
 else if(x<65)u=114-x;
 }
 int k=3*(int(500-10*y)*4000+int(u*10));
 if(k>=0&&k+2<int(ink.size())&&(ink[k]||ink[k+1]||ink[k+2]))return {float(ink[k]),float(ink[k+1]),float(ink[k+2])};
 }
 if(m==7)return joint(line(x-358,26),y);
 if(x<37)return x<2||line(x,11)<.4f?steel:dark;
 if(x<50 && x>43 && fabsf(y)<.9f && line(x-45,2.4f)<.7f)return dark;
 if(x>369 && m==0)return joint(line(x-373,8),y)*1.32f;
 float a=atan2f(y,z)*14;
 for(float station:{37.f,52.f,66.f,80.f,95.f,114.f,128.f,131.f,153.f,183.f,213.f,252.f,285.f,319.f,352.f,369.f})
 if(fabsf(x-station)<.7f)return joint(x-station,m==2?y:a);
 if(m==2 && fabsf(y)<.13f)return dark;
 if(m==2 && y<0 && h<4 && x>142 && x<175){
 float r=hypotf(line(x-148,12),y+2);
 if(r<1.35f)return r>1.15f?dark:c*1.24f;
 }
 if(m==0 && line(a,11)<.08f)return c*.61f;
 return c*(1+.035f*sinf(x*3.2f+a*21));
}


