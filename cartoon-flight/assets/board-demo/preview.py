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
 f=[0,18,42,60,71,91,110,134,156,185,211,230,253,266,280,299]
 pics=[cv2.resize(pic[:,:,::-1],(288,512),interpolation=cv2.INTER_AREA) for pic in frames(576,f)]
 cv2.imwrite("proof.jpg",np.vstack([np.hstack(pics[i:i+4]) for i in range(0,16,4)]))

