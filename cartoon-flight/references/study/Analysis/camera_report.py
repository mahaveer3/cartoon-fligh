from rates import *
from PIL import Image,ImageDraw,ImageFont
def font(px):return ImageFont.truetype('C:/Windows/Fonts/segoeuib.ttf',px)
def series(a,k):
 return [(i,*calc(a[i:i+k])) for i in range(len(a)-k+1) if np.isfinite(a[i:i+k]).all()]
rows=[];traces=[];total=valid=0
page=Image.new('RGB',(1280,1240),'#11171e');d=ImageDraw.Draw(page)
def label(x,y,s,c='#f8f5e9',size=19):d.text((x,y),s,font=font(size),fill=c)
label(25,14,'Apparent movement   /   10 long takes',size=29)
label(25,62,'Center speed   0–600 px/s','#8cebc5')
label(389,62,'Scale rate   −3 to +3 doublings/s','#ffbb62')
label(868,62,'1 s grid   /   gaps = weak tracks','#b6c6db')
for j,r in enumerate(runs):
 n,start,end=r; a=read(r);key=name(*r); six=np.array(series(a,6));one=np.array(series(a,30))
 total+=len(a);ok=np.isfinite(a[:,0]).sum();valid+=ok
 med,fast=np.percentile(six[:,1],[50,90]);up=one[one[:,4].argmax()];dn=one[one[:,4].argmin()]
 title=inventory[n-1]['Title']
 def burst(k):
  f=int(k[0]+start);return f'{2**k[4]:.2f}× at {f/30:.2f}'
 rows.append(f'| [{n:02} · {title}](Analysis/camera/{key}.jpg) | {start/30:.2f}–{(end-1)/30:.2f} | {ok/len(a):.0%} | {med:.0f} | {fast:.0f} | {burst(up)} | {burst(dn)} |')
 y=112+j*111
 label(20,y+8,f'{n:02}  F{start}');label(20,y+38,f'{len(a)/30:.1f} s','#b6c6db',16)
 for sec in range(0,len(a)//30+1):d.line((155+sec*58,y,155+sec*58,y+86),fill='#364556')
 d.line((155,y+43,155+len(a)/30*58,y+43),fill='#65717b')
 last=None
 for i,v,x,dy,z,rot in six:
  f=int(start+i);traces.append([n,start,f,f+6,round(v,2),round(x,2),round(dy,2),round(2**(z*.2),5),round(z,4),round(rot,2)])
  px=155+(i+3)/30*58; p=y+86-86*min(1,v/600); q=y+43-43*np.clip(z/3,-1,1)
  if last and last[0]==i-1:
   d.line((last[1],last[2],px,p),fill='#8cebc5',width=2);d.line((last[1],last[3],px,q),fill='#ffbb62',width=2)
  last=(i,px,p,q)
page.save(D/'curves.png')
with open(D/'motion.csv','w',newline='') as f:
 w=csv.writer(f);w.writerow(['video','run_start_frame','from_frame','to_frame','speed_px_s','right_px_s','down_px_s','scale_factor_0.2s','log2_scale_per_s','clockwise_deg_s']);w.writerows(traces)
print(total,valid);print('\n'.join(rows))
(D/'rows.txt').write_text('\n'.join(rows),encoding='utf8')
for n,f,step,nums in [(16,295,10,7),(26,252,6,7),(22,1495,9,5),(20,1171,10,9),(19,1441,15,6)]:
 r=next(r for r in runs if r[0]==n);a=read(r);q=a[f-r[1]:f-r[1]+step*nums]
 print(n,'speed,scale',[(round(calc(b)[0]),round(2**b[:,2].sum(),3)) if np.isfinite(b).all() else '-' for b in np.split(q,nums)])
