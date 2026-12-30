void Movie::overlay(unsigned char* rgb,int w,int h)const{
 float t=frameNo/30.f;
 for(int i=0;i<w*h*3;i+=3)std::swap(rgb[i],rgb[i+2]);
 {
 Bitmap image(w,h,w*3,PixelFormat24bppRGB,rgb);
 Graphics g(&image);g.ScaleTransform(w/540.f,h/960.f);g.SetSmoothingMode(SmoothingModeAntiAlias);
 Ink a{g};
 for(int i=0;i<29;i++){
 float x=fmodf(rnd(i)*1050+500-t*(4+12*rnd(i+3)),1050)-200,y=90+244*rnd(i+50);
 a.oval(W,x,y-358*ease(t,21.85,23.4),20+rnd(i+11)*85,2+12*rnd(135+i),80);}
 for(int i=0;i<540;i++){
 float y=rnd(i+900),x=fmodf(900*rnd(i+17)+2500-t*(8+y*67),720)-90;
 a.line(i%3?W:0x094369,1+y*2,x,383+580*y-329*(1-y)*ease(t,21.85,23.4),x+5+54*y*rnd(i),383+580*y-329*(1-y)*ease(t,21.85,23.4),i%3?65:110);}
 if(t>=8&&t<11){
 float k=(t-8)/3,front=435+160*k*k;
 auto cockpit=a.push(270,480,1+.11f*k,-1.6f*sin(k*4));g.TranslateTransform(-270,-480);
 float b=(front-379)*1.65f;
 a.poly(G,{{270-b,front},{270+b,front},{950,900},{-410,900}});
 for(int j=-1;j<=1;j++){
 float shift=fmodf(5*t,1.f);
 for(int i=0;i<15;i++){
 float u=i+shift,y=front+u*u*3,x=270+j*(y-379)*1.3f;
 if(j)a.line(Y,5,x,y,x+j*(u+3),y+(u+3)*.77f);
 else a.box(W,x-u,y,2*u,u*3);}}
 a.oval(B,264,1010,530,420);a.oval(K,264,1040,510,430);
 for(int j:{-1,1}){a.line(B,35,270+j*192,628,270+j*300,147);a.oval(G,270+j*165,770,77,77);a.oval(B,270+j*165,770,67,67);
 for(int l=0;l<20;l++)a.oval(W,270+j*165+54*cos(l*.314f),770+54*sin(l*.314f),2,2);
 a.line(R,5,270+j*165,770,270+j*165+22+8*k,732);}
 a.box(0x1d5052,187,722,166,130);a.line(0x74ffd9,2,202,783,337,783);a.text(L" + ",270,375,36,0xb0ffff);
 a.pop(cockpit);
 }else if(t>=11&&t<15){
 float p=ease(t,12.28,12.94),q=ease(t,11,14.9);
 auto s=a.push(270,465,1+.26f*q,-5+3*q);g.TranslateTransform(-270,-465);
 a.poly(B,{{-90,75},{75,110},{260,680},{540,820},{620,1060},{-100,1060}});
 a.box(G,-50,420,750,660);a.box(B,-50,480,750,176);
 for(int i=0;i<17;i++)a.line(W,3,85+i*23,525,85+i*23,525+(i%4?12:23));
 a.line(K,45,90,588,459,588);a.line(0x57728b,3,90,600,459,600);
 for(int i=0;i<5;i++){a.box(B,90+i*78,738,63,55);a.oval(i%3?Y:R,121+i*78,765,12,12);}
 float x=135+244*p;
 a.line(K,39,x,585,x+38,415);a.line(L,20,x,585,x+38,415);
 a.line(B,91,x-21,399,x+82,399);a.line(R,55,x-20,396,x+78,396);
 a.line(0x43685e,104,-40,201,24,314);a.line(K,24,15,314,x+12,389);a.oval(K,x+22,389,40,41);
 a.line(W,5,x-16,327,x+66,327);a.poly(W,{{x+61,316},{x+87,327},{x+61,338}});
 a.pop(s);a.box(R,36,106,122,38);a.text(L"REPLAY",97,125,23,W);
 }else{
 float track=ease(t,.64,3.05),wide=ease(t,15,18.4),lift=ease(t,19.94,22.4),back=ease(t,21.85,24.15);
 float z=t<8?1.63f+.66f*track:1.13f-.68f*wide-.108f*lift+3.04f*back;
 float cx=t<8?-125-262*track:219-251*wide+36*lift+154*back;
 float cy=t<8?-54+17*track:-58-104*wide-31*lift-49*back;
 float drop=41*(1-ease(t,0,.48))+325*lift;
 float rot=-9*ease(t,20.05,21.9)*(1-back);
 auto scene=a.push(270-cx*z,454-(cy-drop)*z,z);
 float edge=240+(20.85f-t)*158;
 if(t<8)edge=240+(20.85f-t-4)*158;
 if(t<22.83f){
 a.box(0x21374b,edge-4200,69,4200,177);a.box(0x35536b,edge-4200,143,4200,72);
 a.box(0x627389,edge-4200,-69,4200,150);a.box(W,edge-4200,-68,4200,7);a.box(Y,edge-4200,55,4200,8);
 for(int i=0;i<84;i++){
 float x=edge-i*50;
 a.line(0x45576d,1,x,-58,x-15,53);a.oval(K,x-26,113,10,10);
 if(i%3==1)a.box(W,x,-28,82,9);
 if(i%2==1)a.box(0xdef4fa,x,88,11,8);}
 a.box(W,edge-20,-66,17,145);
 a.oval(B,0,5,336,19,135*(1-lift));
 if(t<8){
 int j=0;
 for(float when:{4.38f,5.55f,6.85f}){
 float x=-402+235*(when-t);
 a.line(K,10,x+12,-68,x-18,78);a.line(0xffd589,4,x+12,-68,x-18,78);
 a.oval(B,x-18,78,12,6);j++;
 if(x<0){std::wstring num=std::to_wstring(j);a.text(num.c_str(),x-19,100,17,W);}
 }}
 }
 if(t>=22.83f){
 auto ship=a.push(cx+(22-129*ease(t,22.83,24.15))/z,cy-drop+(90-336*ease(t,22.83,24.15))/z,(.21f+.036f*back)/z,-6);
 a.oval(W,-10,84,487,25,161);a.poly(B,{{-436,-45},{431,-45},{338,85},{-352,85}});
 a.poly(G,{{-424,-32},{412,-32},{353,23},{-381,35}});
 a.box(R,-347,65,686,17);a.box(L,-466,-63,924,22);
 a.poly(G,{{-455,-63},{-366,-111},{364,-111},{458,-63}});
 for(int i=-4;i<=4;i++){a.box(W,i*85,-87,39,7);a.oval(K,i*80,-15,9,9);}
 a.box(B,-120,-204,154,118);a.box(G,-145,-209,215,66);
 a.box(0x8cd9ed,-142,-203,198,21);a.line(K,10,-49,-190,-49,-307);a.line(K,10,-82,-272,-12,-272);a.oval(L,-49,-308,24,12);
 a.pop(ship);
 }
 jet(a,t,drop,rot);
 if(t<2.35f)for(int i=0;i<45;i++){float age=t-.46f-.41f*rnd(i);if(age>0&&age<1.35f)a.oval(W,-124-age*(160+140*rnd(i+21)),-12-age*75*rnd(i+7),9+age*55,7+age*27,126*(1-age/1.35f));}
 if(t>7.14f&&t<8)for(int i=0;i<24;i++){float x=fmodf(t*530+200*rnd(i),116);a.line(Y,2,-406-x,-x*rnd(i+5)*.5f,-426-x,-(x+20)*rnd(i+5)*.5f);}
 a.pop(scene);
 }
 struct Cue{float until;const wchar_t* text;};
 for(auto cue:std::initializer_list<Cue>{{.87,L"His fighter jet"},{2.96,L"is running out of runway."},{3.58,L"The hook skips"},{5,L"over the first cable."},{6,L"Then the second."},{7.7,L"Then the last one."},{8,L""},{9.35,L"And straight ahead?"},{11,L"Nothing but ocean."},{11.88,L"Somehow,"},{12.68,L"he’s had the throttles"},{13.21,L"pushed forward"},{13.74,L"since the wheels"},{15,L"touched down."},{16.16,L"You see,"},{16.94,L"if the hook misses"},{18.66,L"every cable,"},{19,L""},{20.10,L"he needs enough power"},{22,L"to take off again."},{23.36,L"He just missed"},{23.86,L"a boat"},{26.04,L"he was already on."},{27,L""}})if(t<cue.until){if(*cue.text)a.text(cue.text,270,680,32,W,K,7);break;}
 }
 for(int i=0;i<w*h*3;i+=3)std::swap(rgb[i],rgb[i+2]);
}
int main(int argc,char** argv){
 GdiplusStartupInput input;ULONG_PTR token;GdiplusStartup(&token,&input,nullptr);
 _setmode(_fileno(stdout),_O_BINARY);
 Movie film;
 for(int i=0;i<(argc==1?810:argc-1);i++){
 int f=argc==1?i:atoi(argv[i+1]);film.frameNo=f;
 frame(film,film.camera(f/809.f),Movie::width,Movie::height,1);
 if(f%90==0)fprintf(stderr,"Frame %d\n",f);}
 GdiplusShutdown(token);
}



