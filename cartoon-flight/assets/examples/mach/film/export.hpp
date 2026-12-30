void save(){
 struct Patch{Tri t;int w,h;float offset;};
 std::vector<Patch> patches;
 for(auto t:faces){
 auto len=[](V a){return sqrtf(dot(a,a));};
 for(int j=0;j<3;j++){
 if(len(t.b-t.a)>=std::max(len(t.c-t.a),len(t.c-t.b)))break;
 t={t.b,t.c,t.a,t.mat};
 }
 V u=t.b-t.a,v=t.c-t.a;
 float l=len(u),h=len(cross(u,v))/l;
 if(h<.00001f)continue;
 float scale=t.mat>=8?2:7;
 patches.push_back({t,int(ceilf(l*scale)),int(ceilf(h*scale)),dot(v,u)/(l*l)});
 }
 std::sort(patches.begin(),patches.end(),[](Patch a,Patch b){return a.h>b.h;});
 const int W=4096;int x=0,y=0,row=0,n=1;
 std::vector<unsigned char> rgb(W*W*3);
 std::ofstream f("X15.obj");f<<"mtllib X15.mtl\nusemtl Skin\n";
 for(auto q:patches){
 if(x+q.w+6>W){x=0;y+=row;row=0;}
 row=std::max(row,q.h+6);if(y+row>W)throw "atlas overflow";
 auto t=q.t;
 for(auto p:{t.a,t.b,t.c})f<<"v "<<p.x<<" "<<p.y<<" "<<p.z<<"\n";
 auto uv=[&](float i,float j){f<<"vt "<<(x+2.5+i)/W<<" "<<1-(y+2.5+j)/W<<"\n";};
 uv(0,0);uv(q.w,0);uv(q.offset*q.w,q.h);
 f<<"f";for(int j=0;j<3;j++,n++)f<<" "<<n<<"/"<<n;f<<"\n";
 for(int j=-2;j<=q.h+2;j++)for(int i=-2;i<=q.w+2;i++){
 float b=sat(float(j)/q.h),a=std::clamp(float(i)/q.w-b*q.offset,0.f,1-b);
 V c=paint(t.a+(t.b-t.a)*a+(t.c-t.a)*b,t.mat,colors[t.mat]);
 int k=((y+j+2)*W+x+i+2)*3;
 rgb[k]=c.x;rgb[k+1]=c.y;rgb[k+2]=c.z;
 }
 x+=q.w+6;
 }
 std::ofstream("X15.mtl")<<"newmtl Skin\nKd 1 1 1\nmap_Kd Skin.png\n";
 std::ofstream("atlas.rgb",std::ios::binary).write((char*)rgb.data(),rgb.size());
}
