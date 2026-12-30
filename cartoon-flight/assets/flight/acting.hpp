#pragma once
struct Look {
 float drop=0,nod=0,shut=0,brow=0,gaze=0,yaw=0;
 Look(int frame){
 auto shift=[&](int start,float change){
 float eye=smooth((frame-start+1)/3.f),head=smooth((frame-start-3)/10.f);
 gaze+=change*(.49f*eye-.39f*head);yaw+=change*.48f*head;
 };
 shift(43,1);shift(67,-1);shift(148,1);shift(176,-1);
 }
};
struct Aviator: Crew{
 Aviator(Look l,bool revised=true,bool cutaway=false):Crew(l.shut,l.gaze,revised?.182f:.12f){
 int first=0;
 for(auto q:parts)if(q.second=="Head")first=q.first;
 faces.resize(parts.back().first);parts.pop_back();
 if(revised){
 // Widen the lower face and its existing outline together under the helmet.
 for(int k=0;k<parts.size();k++){
 bool cheek=parts[k].second=="Head",mouth=parts[k].second=="Mouth";
 bool eye=parts[k].second.find("_Eye")!=std::string::npos,brow=parts[k].second.find("_Brow")!=std::string::npos;
 if(!cheek&&!mouth&&!eye&&!brow)continue;
 for(int j=parts[k].first;j<(k+1<parts.size()?parts[k+1].first:int(faces.size()));j++){
 auto tweak=[&](V& p){
 if(eye){p.y-=.21f*l.drop-.085f*l.brow;return;}
 if(brow){p.y+=.31f*l.brow-.15f*l.drop+.21f*(fabsf(p.z)-.8f)*(l.drop-l.brow);return;}
 if(mouth){p.z*=1.68f;p.x-=.035f;return;}
 float y=p.y-14;
 float w=smooth((-y-.06f)/1.27f)*smooth((y+2.58f)/.99f);
 p.z*=1+.087f*w;
 p.x-=.13f*w*smooth((fabsf(p.z)-.72f)/.96f)*smooth(108-p.x);
 };
 auto &q=faces[j];tweak(q.a);tweak(q.b);tweak(q.c);
 }
 }
 }
 int gear=faces.size();
 part("Helmet");
 ball(web,{0,.2,-.33},{3.27,3.04,2.18});
 ball(ivory,{0,.29,-.44},{3.21,3.04,2.09});
 ball(web,{0,1.93,1.24},{2.73,1.18,1.39});
 ball(ivory,{0,2.08,1.23},{2.71,1.12,1.41});
 rod(blue,{-.68,2.34,2.59},{.68,2.34,2.59},.09);
 ball(gold,{0,2.31,2.65},{.23,.22,.08});
 for(float s:{-1.f,1.f}){
 ball(web,{3*s,0,0},{.46,1.22,1.1});
 ball(steel,{3.18f*s,0,0},{.4,.89,.9});
 ball(blue,{3.39f*s,0,0},{.24,.58,.61});
 }
 part("Clear_visor");
 auto lens=[](int i,int j){
 float a=(i-32)*.042f,y=-.48f+2.04f*j/24.f;
 return V{3.13f*sinf(a),y,3.28f*cosf(a)-.15f*y*y};
 };
 for(int i=0;i<64;i++){
 for(int j=0;j<24;j++){
 mat=24;quad(lens(i,j),lens(i+1,j),lens(i+1,j+1),lens(i,j+1));
 }
 for(int j:{0,24})rod(web,lens(i,j),lens(i+1,j),j?.109f:.044f);
 }
 for(int i:{0,64})rod(web,lens(i,0),lens(i,24),.09);
 for(int i:{12,14,49})rod(ivory,lens(i,13),lens(i+3,22),i==12?.056f:.025f);
 if(!cutaway){part("Oxygen_mask");
 for(float s:{-1.f,1.f}){
 rod(web,{s*.7f,-1.24,2.72},{s*1.95f,-.8,2.39},.15);rod(web,{s*1.95f,-.8,2.39},{s*2.93f,-.46,1.4},.15);
 rod(web,{s*.56f,-1.76,2.47},{s*1.64f,-1.57,2.15},.13);rod(web,{s*1.64f,-1.57,2.15},{s*2.5f,-1.52,1.46},.13);
 }
 ball(black,{0,-1.36,2.54},{1.18,1.01,.74});
 ball(cushion,{0,-1.34,2.67},{1.11,.94,.76});
 ball(steel,{0,-1.39,3.29},{.72,.68,.31});
 ball(web,{0,-1.39,3.43},{.6,.56,.25});
 for(int j=-2;j<=2;j++)rod(steel,{-.34f,-1.39f+j*.126f,3.66f},{.34f,-1.39f+j*.126f,3.66f},.025);
 }
 float a=l.yaw,c=cosf(a),s=sinf(a);
 auto rot=[&](V p){float tilt=revised?flight.neck.x-.177f*l.nod+.056f*l.brow:0;
 float z=p.z*cosf(tilt)-(p.y+2.55f)*sinf(tilt),y=p.z*sinf(tilt)+(p.y+2.55f)*cosf(tilt)-2.55f;
 return V{108-z*c+p.x*s,14+y,p.x*c+z*s};};
 for(int i=first;i<faces.size();i++){
 auto pose=[&](V p){if(i<gear)p={p.z,p.y-14,108-p.x};return rot(p);};
 auto &q=faces[i];q.a=pose(q.a);q.b=pose(q.b);q.c=pose(q.c);
 }
 if(cutaway)return;
 part("Hose");
 auto hose=[&](float t){return mix(rot({0,-1.89,3.1}),{106,7.55,-1.61},t)+V{-1.38f+flight.hose.x,-.46f,-.65f}*sinf(3.14159f*t);};
 for(int i=0;i<40;i++){
 V p=hose(i/40.f),q=hose((i+1)/40.f);
 rod(i%2?web:blue,p,q,i%2?.25f:.275f);ball(web,p,{.24,.24,.24});
 }
 }
};

