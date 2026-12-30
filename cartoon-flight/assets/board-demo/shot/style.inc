 bool cop=kind==1,girl=kind==2,bus=kind==3,driver=!cop&&!girl&&!bus;
 float jump=e(t,66,80)*(1-e(t,99,110)),land=e(t,89,103),shock=bus?e(t,208,215):cop?e(t,236,247):e(t,64,71);
 float gaze=driver?e(t,15,21):bus?e(t,145,167)*(1-shock):girl?-land:0;
 float hit=e(t,247,253);
 cabin=!cop;head=false;lean=girl?-.346f*land:driver?.298f*land:0;
 float width=cop?71:bus?76:girl?56:64;
 float hem=cop?265:girl?262:248;
 for(float j:{-1.f,1.f}){
  float pose=cop?hit:girl?jump:0;
  P foot={j*(cop?35.f+62*pose:65.f+19*pose),cop?467-94*pose:337-46*land+40*pose};
  P knee={j*(cop?30+34*hit:64.f+30*pose),cop?353-43*hit:291-28*land};
  pen({j*29,hem-10},knee,8);pen(knee,foot,7);
  pen(foot,foot+P{j*19,3-10*pose},9);
 }
 if(girl){
  arc({54,-32},{146,-80},{88,101},{115,123-58*jump+12*sinf(t*.35f)},37,ink);
  arc({54,-32},{146,-80},{88,101},{115,123-58*jump+12*sinf(t*.35f)},26,0x734131);
 }
 auto body=curve({-width*.66f,75},{-width,119},{-width-6,hem-6},{-width*.66f,hem});
 auto right=curve({width*.66f,hem},{width+6,hem-6},{width,119},{width*.66f,75});
 body.insert(body.end(),right.begin(),right.end());
 shape(body,cop?0xc9df29:bus?0x22478b:girl?0xd92d57:0x467996,6);
 bool rear=t>=138&&t<180&&(driver||girl);
 if(cop){
 for(float y:{179.f,209.f})shape({{-65,y},{65,y},{64,y+13},{-65,y+13}},0xfaf6d3,2);
 pen({0,110},{0,258},3);
 for(float j:{-1.f,1.f})pen({j*43,96},{j*42,174},8,white);
 shape({{-31,89},{31,89},{0,145}},0x273754,3);
 pen({-56,241},{56,241},13,ink);
 shape({{-11,233},{11,233},{11,248},{-11,248}},0xe4b054,3);
 }else if(girl){
 for(int i=0;i<4;i++)pen({-48.f,195.f+i*9},{48.f,195.f+i*9},3,0xf99589);
 pen({-46,243},{46,243},9,0x641d40);
 if(!rear){
 shape({{-40,92},{17,87},{40,107},{1,145}},0xffbc57,4);
 pen({1,146},{1,237},3,0xffcc9a);
 for(float j:{-1.f,1.f})pen({j*22,171},{j*42,158},4,0x7b1734);
 }
 }else if(!rear){
 for(float j:{-1.f,1.f}){
 shape({{j*47,93},{0,99},{j*25,142}},0xf9ecdf,3);
 if(bus)pen({j*45,101},{j*62,118},7,0xfbd169);
 else pen({j*40,144},{j*45,225},3,0x7ca9bb);
 }
 shape({{-11,99},{11,99},{6,116},{13,193},{0,207},{-12,192},{-5,115}},bus?navy:0xc42e28,3);
 if(bus){shape({{-58,139},{-21,139},{-21,153},{-58,153}},0xf0da9d,3);dot(42,144,11,13,ink);dot(42,144,8,10,0xffb94a);}
 else pen({-52,112},{44,218},13,navy);
 }

 for(float j:{-1.f,1.f}){
 float up=cop?(j<0?1:hit):girl?jump*(j<0?1-e(t,92,98):1):bus?shock*.38f:shock*.37f;
 P hand={j*(girl?103+24*up:68+59*up),(girl?197:167)-228*up};
 arc({j*52,114},{j*89,123},{j*106,172-97*up},hand,8);
 dot(hand.x,hand.y,8,8,ink);
 }
 head=true;tilt=driver?-.17f*land+.13f*e(t,20,37):girl?.19f*land-.33f*jump:bus?.22f*gaze:hit*.24f;
 dot(0,0,100,100,ink);dot(1,0,93,93,soft);dot(4,-5,88,88,white);
 if(driver){
 auto q=curve({-90,-28},{-68,-136},{65,-131},{94,-27});
 q.insert(q.end(),{{80,-5},{56,-39},{29,-44},{6,-62},{-26,-38},{-71,-38},{-86,-5}});shape(q,0x604232,6);
 arc({-68,-52},{-37,-62},{-17,-71},{-5,-81},4);
 arc({3,-81},{35,-70},{47,-54},{70,-59},3,0xb77e4b);
 }else if(girl){
 auto q=curve({-103,-10},{-111,-151},{99,-147},{104,-18});
 q.insert(q.end(),{{84,-13},{62,-46},{-59,-46},{-83,2},{-88,26},{-104,23}});shape(q,0xfa496a,6);
 arc({-66,-72},{-32,-108},{15,-99},{38,-88},7,white);
 dot(-89,3,14,15,ink);dot(-89,3,8,8,0xf6c141);
 for(float j:{-1.f,1.f})dot(j*54,19,12,6,0xffb8ad);
 }else{
 shape({{-81,-38},{-109,-88},{-59,-107},{58,-107},{105,-86},{78,-39}},cop?white:0x284577,6);
 arc({-78,-48},{-38,-38},{47,-38},{85,-49},14);
 dot(0,-63,14,15,ink);dot(0,-63,10,11,0xffce42);
 if(bus){arc({-28,26},{-14,15},{12,15},{28,26},10);}
 }
 if((driver||girl)&&t>=138&&t<180){
 dot(0,0,99,99,ink);dot(0,0,93,93,driver?0x5c3f30:0xf74668);
 if(driver){
 arc({-75,-28},{-41,-69},{9,-45},{41,-72},5,0x986245);
 arc({-54,58},{-38,78},{-4,78},{14,64},6,0x382536);
 }else{
 arc({-68,-41},{-34,-94},{30,-88},{70,-44},7,white);
 arc({-91,18},{-44,49},{44,49},{91,18},9,ink);
 dot(0,48,23,16,ink);
 }return;
 }
 float blink=sat(fabsf(t-(girl?110:driver?42:bus?189:258))/1.7f);
 for(float j:{-1.f,1.f}){
 float x=18*gaze+j*26;
 if((bus||cop||girl)&&shock<.4f){
  pen({x-13,-18-j*3},{x+13,-18+j*3},5);
  if(blink>.2f){dot(x+gaze*5,-2,7,11*blink,ink);dot(x+gaze*5+2,-5,2,2,white);}
  else pen({x-8,1},{x+8,1},4);continue;
 }
 arc({x-15,-23-10*shock},{x-8,-34-7*shock},{x+7,-34-7*shock},{x+16,-25-9*shock},5);
 if(blink<.15){pen({x-12,0},{x+12,0},4);continue;}
 dot(x,0,13+6*shock,(15+6*shock)*blink,ink);
 dot(x,0,9+6*shock,(11+6*shock)*blink,white);
 dot(x+6*gaze,-3*jump,5,7*blink,ink);
 if(girl)pen({x+j*12,-8},{x+j*19,-14},3);
 }
 if(bus&&shock<.45f)pen({-10,42},{10,42},4);else if(shock>.45f&&(!girl||!land)){dot(0,bus?42:34,13,14,ink);dot(0,bus?48:40,8,4,0xf68672);}
 else arc({-13,29},{-5,41},{6,41},{16,28},4);
 }
};

