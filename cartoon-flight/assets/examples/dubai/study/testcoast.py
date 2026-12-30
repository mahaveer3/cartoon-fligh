from pathlib import Path
import subprocess as sp,cv2,numpy as np
sp.run(['g++','-O3','-ffast-math','-pthread','-std=c++20','-Iengine','-Ifilm','film/dubai.cpp','-o','study/dubai.exe'],check=True)
frames=[299,255,237,223,0,9,27,55]
sp.run(['study/dubai.exe','1600',*map(str,frames)],check=True)
imgs=[]
for frame in frames:
 a=cv2.imread(f'study/f{frame}.ppm')
 h,w=a.shape[:2]
 cv2.imwrite(f'study/shore{frame}.jpg',a,[1,96])
 imgs.append(cv2.resize(a,(640,360),interpolation=cv2.INTER_AREA))
cv2.imwrite('study/coast.jpg',np.vstack([np.hstack(imgs[j:j+2]) for j in range(0,len(imgs),2)]),[1,96])
