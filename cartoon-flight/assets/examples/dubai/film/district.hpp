// Distance filtering prevents subpixel windows from sparkling during the orbit.
inline V district(V p,V n,int m,V d,float t,float dist){
 float warm=sat(dot(n,sun)),side=sat(-n.x),top=sat(n.y);
 float az=fabsf(n.x)>.72f?p.z:p.x;
 float fade=smooth((dist-1050)/2400);
 V c{252,231,192};
 if(m>=Window1&&m<=Window4){
  V glass=m==Window1?V{28,82,126}:m==Window2?V{84,143,167}:m==Window3?V{85,81,114}:V{49,108,141};
  float u=(p.x*.86f+p.z*.64f)/7,v=p.y/5;
  float vertical=fabsf(remainderf(u,1)),floor=fabsf(remainderf(v,1));
  float key=rnd(int(floorf(v))*4187+int(floorf(u))*307);
  float light=powf(sat(1-abs(dot(d,n))),4);
  c=glass*(.52f+.63f*side+.22f*warm)+V{18,28,42}*(p.y*.002f);
  c=c+V{97,51,12}*warm+V{25,44,59}*light;
  if(vertical<.075f||floor<.066f)c=mix(c,{213,187,149},.38f-.21f*fade);
  if(key>.832f&&floor>.1f&&vertical>.09f)c=mix(c,{255,192,97},.71f-.53f*fade);
  if(fabsf(remainderf(az,30))<1.9f)c=mix(c,{219,184,131},.24f);
  c=c*(.74f+.26f*smooth(p.y/96));
  if(top>.6f)c={183,161,136};
 }else if(m==Stucco||m==Apricot){
  float u=fabsf(remainderf(az,5.5f)),v=fabsf(remainderf(p.y-1,4.65f));
  c=(m==Stucco?V{244,214,170}:V{223,159,103})*(.49f+.48f*warm+.36f*top);
  if(top<.1f&&u<1.72f&&v<1.42f)c=mix(c,{25,64,86},.73f);
  if(v<.29f&&top<.2f)c=c*1.13f;
  c=c*(.8f+.2f*smooth(p.y/14));
 }else if(m==BeachGlass){
  float band=fabsf(remainderf(az,4));
  c=mix({11,61,98},{64,172,186},sat(.27f+.65f*side+.25f*sinf(.036f*p.z)));
  c=c+V{66,40,32}*warm;
  if(band<.17f)c=c*.56f;
 }else if(m==Beach){
  float s=noise(.031f*p.x,.022f*p.z);
  c=mix({198,123,75},{255,219,156},smooth(p.y*2+.07f*s))*(.91f+.12f*s);
  float a=sin(18*p.y+t*2.8f+3*s);
  if(p.y<.24f)c=mix(c,{251,249,225},smooth((a-.25f)*1.55f));
 }else if(m==Trim||m==Hull||m==Sails)c=mix({168,198,218},{255,248,222},sat(.45f+top*.58f+warm));
 else if(m==Dune)c={193,145,107};
 else if(m==Flora)c={40,116,74};
 else if(m==Grass)c=mix({23,73,62},{104,147,79},noise(p.x*.13f,p.z*.088f));
 else if(m==Walk)c={216,165,132};
 else if(m==Road)c={61,67,85};
 else if(m==Coral)c={243,87,49};
 else if(m==Marina)c={207,178,151};
 else if(m==Timber)c={164,99,61};
 else if(m==Turq||m==PoolBlue)c={13,192,195};
 else if(m==Chrome)c=mix({92,111,136},{250,218,174},warm);
 else if(m==Crown)c={37,53,80};
 else if(m==Asphalt)c={74,93,90};
 float haze=1-expf(-.000168f*std::max(0.f,dist-390));
 V mist=mix({156,178,204},{255,194,151},.16f+.42f*sat(p.y/421));
 return mix(c,mist,haze);
}
