inline V water(V p,V d,float t,const Pass& reflection,int x,int y,float dist){
 float a=noise(.32f*p.x+.24f*t,.76f*p.z-.9f*t);
 float b=noise(.92f*p.x+.4f*t,2.64f*p.z+1.9f*t);
 float swell=sinf(p.z*.64f+p.x*.19f-1.7f*t);
 float ripple=.6f*a+.4f*b-.5f;
 float deep=noise(.011f*p.x,.015f*p.z)*.55f+noise(.024f*p.x,.014f*p.z)*.45f;
 float radius=sqrtf(sq(p.x/104)+sq(p.z/91));
 float shallows=sat((2-radius)*1.2f)+sat((p.x-228)*.01f);
 V c=mix({5,75,128},{15,186,188},sat(deep*.77f+shallows*.6f+.24f*ripple));
 float fresnel=powf(1+d.y,3);
 float boatr=fabsf((p.x-136)*.5547f-(p.z-260)*.83205f);
 float trail=(p.x-136)*.83205f+(p.z-260)*.5547f+14.423f*t;
 float wake=smooth((trail+5)/6)*smooth((110-trail)/98)*sat((3.4f+trail*.27f-boatr)*1.47f)*(.32f+.66f*a+smooth(1-fabsf(boatr-2-trail*.255f)*.6f));
 V v={d.x,-d.y,d.z};
 V env=mix({112,186,224},{251,205,168},powf(sat(dot(v,sun)),5));
 c=mix(c,env,fresnel*.71f);
 float fade=1-smooth((dist-350)*.00026f);
 int sx=std::clamp(int(x+reflection.W*(.008f*ripple+.0021f*swell)),0,reflection.W-1);
 int sy=std::clamp(int(y+reflection.W*(.032f*ripple+.0055f*swell)*fade),0,reflection.H-1);
 auto hit=reflection.z[sy*reflection.W+sx];
 if(hit.iz>0&&1/hit.iz>=dist*.88f&&dist<3400){
  c=mix(c,((hit.id/80)%9<3?V{159,194,207}:V{35,91,137})+V{60,56,50}*ripple,sat(.52f+fresnel*.37f)*fade);
 }
 float cast=shadow.light(p);
 c=c*(.68f+.32f*cast)+V{28,35,31}*(ripple*fade);
 float glare=sat(dot(v,sun));
 float spec=sat(glare+.034f*ripple+.003f*swell);
 c=c+(V{98,69,38}*powf(glare,27)+V{255,213,143}*(powf(spec,460)*(.38f+a)))*cast;
 float foam=smooth((1.078f+.048f*ripple-radius)*20);
 float crest=smooth((a+.48f*b-1.23f)*6)*fade;
 c=mix(c,{225,254,250},sat(wake+crest*.44f+foam*.83f));
 float haze=1-expf(-std::max(0.f,dist-750.f)*.00032f);
 return mix(c,env,haze*.90f);
}
