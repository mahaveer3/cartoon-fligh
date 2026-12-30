from people import *
import csv
rows=[]
for j,x,y,w,h in [(5,393,355,629,596),(4,250,227,298,287),(3,266,167,215,207)]:
 a=cv2.imread(str(P/f'{j}.png'));g=cv2.cvtColor(a,cv2.COLOR_BGR2GRAY);v=[]
 for deg in range(360):
  t=np.deg2rad(deg);r=np.arange(0,1.29,.001)
  xx=(x+np.sin(t)*r*w/2).round().astype(int);yy=(y-np.cos(t)*r*h/2).round().astype(int)
  dark=g[yy.clip(0,len(g)-1),xx.clip(0,g.shape[1]-1)]<112
  edges=np.where(np.diff(np.r_[False,dark,False].astype(int)))[0].reshape(-1,2)
  ok=[(u,b) for u,b in edges if 740<u<1090 and b<1150 and b-u>8]
  if ok:
   u,b=min(ok,key=lambda p:abs(p[1]-1000))
   val=(b-u)*np.hypot(np.sin(t)*w,np.cos(t)*h)/2000
   if val>.106*w:val=None
  else:val=None
  if val and deg%3==0:
   for k in [u,b]:cv2.circle(a,(xx[k],yy[k]),1,(0,255,180),-1)
  v.append(val or np.nan)
  rows.append((j,deg,round(val,2) if val else ''))
 print(j,'valid',np.isfinite(v).sum(), 'median',round(np.nanmedian(v),1),[round(float(np.nanmedian(np.roll(v,15).reshape(12,30)[i])),1) for i in range(12)])
 save('rim'+str(j),a)
with open(P/'rim.csv','w',newline='') as f:
 c=csv.writer(f);c.writerow(['Crop','Degrees_clockwise_from_top','Apparent_width_px']);c.writerows(rows)

