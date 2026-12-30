#include "settings.hpp"
#include "installed.hpp"
using Sky=Installed;
#include "dynamics.hpp"
#include "acting.hpp"
#include "path.hpp"
#include "polished.hpp"
#include <atomic>
int main(int argc,char**argv){
 if(!std::ifstream(dataDir+"cloudbank.bin",std::ios::binary).read((char*)bank.data(),bank.size())||!loadEarth())return 2;
 integrate();realtime=physicalTrack;
 std::vector<int> queue;
 if(argc>1)for(int i=1;i<argc;i++){int n=atoi(argv[i]);if(n<0||n>=frameCount)return 3;queue.push_back(n);}
 else for(int i=0;i<frameCount;i++)queue.push_back(i);
 std::atomic<int> next{0};std::vector<std::thread> workers;
 for(int j=0;j<4;j++)workers.emplace_back([&](){
 Sky jet;auto rigid=jet.faces;int base=rigid.size();
 for(;;){
 int q=next++;if(q>=queue.size())break;
 int i=queue[q];Look l(0);
 auto glance=[&](int start,float v){float head=smooth((i-start-3)/11.f);l.gaze+=v*(.43f*smooth((i-start+1)/3.f)-.34f*head);l.yaw+=v*.64f*head;};
 #include "performance.inc"
 if(orbitEffects){
 auto ramp=[&](int a,int n){return smooth(float(i-a+1)/n);};
 l.drop=ramp(225,3)-ramp(241,3);
 l.nod=ramp(229,8)-ramp(245,9);
 l.brow=ramp(94,5)-ramp(119,6);
 }
 flight=states[i];jet.faces=rigid;
 for(auto &q:jet.faces)if(q.mat==4){
 auto bend=[](V& p){float r=sat((fabsf(p.z)-21)/55.4f);p.y+=flight.flex.x*r*r;};
 bend(q.a);bend(q.b);bend(q.c);}
 jet.add(Aviator(l));frame(jet,sceneWidth,i);
 }
 });
 for(auto& w:workers)w.join();
}
