// Approximate longitudinal point mass and damped modes. SI units. Not flight telemetry.
struct Spring{
 float x=0,v=0;
 void step(float goal,float w,float damping,float dt){
 v+=dt*(w*w*(goal-x)-2*damping*w*v);x+=dt*v;
 }
};
struct State{
 double x=0,h=67000,v=1750,vy=44,m=10500;
 float q=0,gust=0,ax=0;
 Spring pitch,roll,neck,flex,hose;
 void step(float time){
 constexpr float dt=1.f/240,area=18.6f;
 float density=.000119f*expf((67000-h)/6600.f);
 gust=9*sinf(time*1.79f)+4*sinf(time*3.6f+.4f);
 float vertical=6*sinf(time*2.5f+.3f);
 float alpha=pitch.x-atan2f(vy-vertical,v-gust);
 q=.5f*density*((v-gust)*(v-gust)+(vy-vertical)*(vy-vertical));
 float thrust=138000*(1+.009f*sinf(47*time)+.004f*sinf(31*time));
 float lift=q*area*(.06f+2.1f*alpha),drag=q*area*(.155f+1.1f*alpha*alpha);
 float g=9.80665f*powf(6371000.f/(6371000.f+h),2);
 ax=(thrust*cosf(pitch.x)-drag)/m;
 float normal=(lift+thrust*sinf(pitch.x))/m;
 v+=ax*dt;vy+=(normal-g+v*v/(6371000+h))*dt;
 x+=v*dt;h+=vy*dt;m-=dt*51;
 // Attitude tracking and weak aerodynamic disturbance in thin air.
 pitch.step(atan2f(vy,v)+.019f-.0003f*alpha*q,3,.84f,dt);
 roll.step(.000003f*q*gust,3.1f,.73f,dt);
 neck.step(-.0027f*ax-.004f*normal-.012f*pitch.v,13,.67f,dt);
 flex.step(lift/14500.f,39,.52f,dt);
 hose.step(.0019f*ax-.03f*neck.v,10,.56f,dt);
 }
};
State states[frameCount];
thread_local State flight;
bool realtime=false;
void integrate(){
 State s;s.pitch.x=.044f;s.neck.x=-.036f;
 std::ofstream f("trajectory.csv");f<<"frame,distance_m,altitude_m,speed_m_s,dynamic_pressure_Pa,roll_rad,pitch_rad,neck_rad\n";
 for(int i=0;i<frameCount;i++){
 for(int j=0;j<(i?8:0);j++)s.step((8*(i-1)+j)/240.f);
 states[i]=s;
 f<<i<<","<<s.x<<","<<s.h<<","<<s.v<<","<<(i?s.q:.5*.000119*1750*1750)<<","<<s.roll.x<<","<<s.pitch.x<<","<<s.neck.x<<"\n";
 }
}
