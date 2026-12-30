import subprocess as sp, numpy as np, cv2,sys
from pathlib import Path
def compile():
 sp.run(['g++','shot/main.cpp','-o','traffic.exe','-Iengine','-Ishot','-std=c++20','-O3','-ffast-math','-pthread'],check=True)
def frames(w,f):
 p=sp.Popen([str(Path('traffic.exe').resolve()),str(w),*map(str,f)],stdout=sp.PIPE)
 for i in f:
  data=p.stdout.read(w*(w*16//9)*3)
  yield np.frombuffer(data,np.uint8).reshape((-1,w,3))
 assert p.wait()==0
if __name__=='__main__':
 from art import atlas
 atlas()
 compile()
 from post import crop
 f=[0,23,42,65,96,103,138,172,200,225,245,255,270,283,295,299]
 if Path('Timeline.json').exists():
  import json
  plan=json.loads(Path('Timeline.json').read_text(encoding='utf-8-sig'))
  if plan['frames']==300 and plan['fps']==30:
   f=sorted(set(f+[beat['review_frame'] for beat in plan['shots']]))
   f.extend([f[-1]]*(-len(f)%4))
 pics=[cv2.resize(crop(pic,i)[:,:,::-1],(288,512),interpolation=cv2.INTER_AREA) for i,pic in zip(f,frames(576,f))]
 cv2.imwrite("proof.jpg",np.vstack([np.hstack(pics[i:i+4]) for i in range(0,len(f),4)]))

