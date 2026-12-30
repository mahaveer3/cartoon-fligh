from pathlib import Path
import os,subprocess as sp,numpy as np,cv2 as cv
os.chdir(Path(__file__).resolve().parent)
cv.setNumThreads(2)
W,H=2560,1440
sp.run(['g++','-O3','-ffast-math','-pthread','-std=c++20','-Iengine','-Ifilm','film/dubai.cpp','-o','study/dubai.exe'],check=True)
with sp.Popen(['study/dubai.exe',str(W)],stdout=sp.PIPE) as src,sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-r','30','-i','pipe:0','-threads','3','-c:v','libx264','-preset','veryfast','-crf','14','-pix_fmt','yuv420p','-movflags','+faststart','study/picture.mp4'],stdin=sp.PIPE) as dst:
 for i in range(300):
  frame=src.stdout.read(W*H*3)
  assert len(frame)==W*H*3
  img=np.frombuffer(frame,np.uint8).reshape(H,W,3)
  img=cv.resize(img,(1920,1080),interpolation=cv.INTER_AREA)
  tiny=cv.resize(img,(480,270),interpolation=cv.INTER_AREA)
  glow=cv.GaussianBlur(cv.subtract(tiny,(184,184,184,0)),(25,25),6)
  glow=cv.resize(glow,(1920,1080))
  img=cv.addWeighted(img,1.018,glow,.21,-4)
  dst.stdin.write(img.tobytes())
  if i in [24,90,159,210,295]:cv.imwrite('study/check-%d.jpg'%i,img[:,:,::-1],[1,96])
 dst.stdin.close()
 assert src.wait()==0 and dst.wait()==0

