import cv2 as cv,numpy as np,subprocess as sp
frames=[0,30,47,72,100,124,143,159,178,195,218,240,255,273,299]
sp.run(['g++','-O3','-ffast-math','-pthread','-std=c++20','-Iengine','-Ifilm','film/dubai.cpp','-o','study/dubai.exe'],check=True)
sp.run(['study/dubai.exe','800',*map(str,frames)],check=True)
a=[cv.resize(cv.imread('study/f%d.ppm'%i),(400,225),interpolation=cv.INTER_AREA) for i in frames]
cv.imwrite('study/check.jpg',np.vstack([np.hstack(a[i:i+3]) for i in range(0,len(a),3)]),[1,94])
