 bool in=false;
 City w=base;
 float u=e(f,65,102),air=4*sat((f-67)/36.f)*(1-sat((f-67)/36.f));
 float hop=.129f*expf(-.16f*std::max(0,f-103))*sinf(std::max(0,f-103)*.5f);
 V car={-37-.18f*f,0,29.56};
 V bike=car+V{.76f*(1-e(f,0,63))+.0014f*sq(std::max(0,f-71)),.127f*e(f,59,68)*(1-e(f,68,78)),1.81f+.52f*e(f,82,139)};
 float brake=std::clamp((f-238)/28.f,0.f,1.f);
 V bus={-98+.18f*std::min(f,266)-2.52f*brake*brake,0,35.18};
 V man=car+V{.23,1.467f-.03f*u-hop*.43f,.424f-.252f*u};
 V girl=mix(bike+V{.045,1.574,0},car+V{-.079,1.635f-hop,.728},u)+Y*(1.49f*air);
 float hit=e(f,248,257),lift=std::max(0,f-248)/30.f;
 V cop={std::max(-53.36f,bus.x+.273f),1.54f+.54f*hit+.42f*sinf(pi*sat(lift/.59f)),35.11f+.59f*hit};
 w.box({-49.58,.031,31.38},{.49,.125,1.14},YELLOW);
 for(int j=-2;j<=2;j++)w.box({-49.58,.099,31.38f+j*.233f},{.49,.014,.081},BLACK);
 for(int j=0;j<15;j++)w.box({-53.34,.009,33.55f+j*.457f},{2.35,.015,.201},WHITE);
 if(f<200){
 w.car(car,-pi*.5,RED,3,0);w.actors.clear();
 if(f<138)w.bike(bike);w.actors.push_back({man,0,.294});w.actors.push_back({girl,2,.267});
 }
 w.bus(bus,f);
 w.actors.push_back({cop,1,.33});
 Key key={float(f),{}, {},38,0};
 if(f<138){
 float start=e(f,0,62),end=e(f,92,137);
 key.eye=car+V{-6.53f+2.08f*start+1.91f*end,2.94f-.94f*start+.52f*air-.28f*end,.15f+1.08f*start-1.12f*end};
 key.aim=car+V{0,1.132f+.28f*start+.68f*air+.066f*end,.856f-.418f*u};
 key.fov=36+7*start-10*end;
 key.bank=-2+4*air;
 }else if(f<180){
 float a=e(f,138,180);
 key.aim={-68,1,32.32};
 key.eye={-59.f-4*a,13.7f,32.55f+2*a};key.fov=51;
 }else if(f<219){
 float a=e(f,180,218);
 key.eye=bus+V{3.14f-1.57f*a,2.01,.066};
 key.aim=bus+V{-.34,2.069,-.475};
 key.fov=41;
 }else{
 float a=e(f,219,259),b=e(f,263,299);
 key.aim=mix(cop,bus+V{0,1.838,-.49},.36f+.31f*a);
 key.eye=key.aim+V{6.19f-2.31f*b,1.24f-1.35f*a,-4.85f+4.14f*a};
 key.fov=37;
 key.bank=5*sinf(lift*36)*expf(-lift*6);
 }
 {std::ofstream log("poses/"+std::to_string(f)+".txt");log<<key.eye.x<<" "<<key.eye.y<<" "<<key.eye.z<<" "<<key.aim.x<<" "<<key.aim.y<<" "<<key.aim.z<<" "<<key.fov<<" "<<key.bank;}
 V focus=key.aim;


