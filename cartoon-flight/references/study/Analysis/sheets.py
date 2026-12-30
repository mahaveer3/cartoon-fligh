from pathlib import Path
import os,json,time,cv2,numpy as np,av
from PIL import Image,ImageDraw,ImageFont
os.chdir(Path(__file__).resolve().parent.parent)
cv2.setNumThreads(1)
titles=Path('Analysis/titles.txt').read_text().splitlines()
def font(size,bold=False):return ImageFont.truetype('C:/Windows/Fonts/'+('segoeuib' if bold else 'segoeui')+'.ttf',size)
ink='#F4F4EC';lime='#C2F76C';bg='#101416';grey='#A6B5BC'
def run(m):
 id=m['id'];n=m['n'];t=np.array(m['t']); count=m['count']
 assert count==len(t)
 times=list(range(0,int(t[-1]+.016)+1,2)); idx={int(np.argmin(abs(t-s))):s for s in times}
 W=6*282+44;H=154+((len(idx)+5)//6)*516+58
 page=Image.new('RGB',(W,H),bg);d=ImageDraw.Draw(page)
 d.text((30,16),f'MOTION STUDIES    /    {n:02}    +    {id}',font=font(24,True),fill=lime)
 d.text((28,52),titles[n-1],font=font(50,True),fill=ink)
 d.text((W-30,26),f"{m['width']} × {m['height']}    /    30 fps    /    {count:,} frames",font=font(26),anchor='ra',fill=ink)
 d.text((30,H-53),f'SOURCE TIME     /     2 s intervals     /     {len(times)} stills',font=font(24,True),fill=grey)
 d.text((W-30,H-53),f'{n:02}   /   29',font=font(24,True),fill=lime,anchor='ra')
 preview=Image.new('RGB',(8*98,((len(times)+7)//8)*190),bg);pd=ImageDraw.Draw(preview)
 frames=[];j=0;pts=[]
 with av.open('Small copies/'+id+'.mp4') as c:
  c.streams.video[0].thread_type='AUTO'
  assert len(c.streams.audio)==1
  for i,f in enumerate(c.decode(video=0)):
   pts.append(f.time)
   a=f.to_ndarray(format='bgr24')
   frames.append(cv2.resize(a,(54,96),interpolation=cv2.INTER_AREA))
   if i not in idx:continue
   s=idx[i]; x=30+(j%6)*282;y=144+(j//6)*516
   im=Image.fromarray(a[:,:,::-1]);page.paste(im.resize((270,480),Image.Resampling.LANCZOS),(x,y))
   d.text((x,y+480),f'{s//60:02}:{s%60:02}',font=font(22,True),fill=ink)
   d.text((x+270,y+480),f'F {i:04}',font=font(20),fill=grey,anchor='ra')
   x=(j%8)*98;y=(j//8)*190;preview.paste(im.resize((96,171)),(x,y));pd.text((x,y+170),str(s),font=font(13,True),fill=lime)
   j+=1
 assert len(pts)==count and j==len(idx)
 page.save(f'Contact sheets/{id}.jpg',quality=93,subsampling=0)
 preview.save(f'Analysis/review/{n:02}.jpg',quality=86)
 a=np.array(frames);a=a[:,3:90,2:52]
 diff=np.mean(np.abs(np.diff(a.astype(np.int16),axis=0)),axis=(1,2,3))
 # Abrupt differences relative to the local level on both sides
 cuts=[]
 for i in range(6,len(diff)-6):
  local=diff[i-6:i+7]
  if diff[i]>22 and diff[i]==max(local) and diff[i]>3*np.median(local)+5:cuts.append(i+1)
 summary=dict(times=times,indices=list(idx),cuts=cuts,maxerr=float(max(abs(np.array(pts)-t))),median_diff=float(np.median(diff)),gaps=np.unique(np.round(np.diff(t)*1000,2)).tolist())
 Path(f'Analysis/review/{n:02}.stats').write_text(json.dumps(summary))
 print(n,id,j,len(cuts),round(summary['maxerr'],4),flush=True)
if __name__=='__main__':
 for i in range(300):
  for p in Path('Analysis/review').glob('*.json'):
   m=json.loads(p.read_text())
   if not Path("Analysis/review/%02d.stats"%m['n']).exists():run(m)
  if len(list(Path('Analysis/review').glob('*.stats')))==29:break
  time.sleep(2)
