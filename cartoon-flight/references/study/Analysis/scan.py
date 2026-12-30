from pathlib import Path
import os,cv2,numpy as np,json
os.chdir(Path(__file__).resolve().parent.parent)
cv2.setNumThreads(1)
R=Path('Analysis/review')
M=sorted([json.loads(p.read_text()) for p in R.glob('*.json')],key=lambda m:m['n'])
D=Path('Analysis/shots');D.mkdir(exist_ok=True)
if __name__=='__main__':
 for m in M:
  p=D/('%02d.npy'%m['n'])
  if p.exists():continue
  c=cv2.VideoCapture('Small copies/'+m['id']+'.mp4')
  a=[]
  while True:
   ok,x=c.read()
   if not ok:break
   a.append(cv2.resize(x,(54,96),interpolation=cv2.INTER_AREA))
  c.release()
  assert len(a)==m['count']
  np.save(p,np.array(a));print(m['n'],flush=True)
