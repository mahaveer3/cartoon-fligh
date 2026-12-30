"""Visible movement, not camera speed in metres. Exclude the subtitle area."""
import cv2,sys,numpy as np
from PIL import Image,ImageDraw,ImageFont
from art import font
def sample(path):
 cap=cv2.VideoCapture(path);cap.set(1,189);out=[]
 for i in range(189,272):
  ok,frame=cap.read();assert ok
  x=cv2.cvtColor(cv2.resize(frame,(144,256),interpolation=cv2.INTER_AREA),cv2.COLOR_BGR2LAB)[:,:,0]
  if i>189:
   mag=np.linalg.norm(cv2.calcOpticalFlowFarneback(old,x,None,.5,3,19,3,5,1.2,0),axis=2)
   out.append(np.median(mag[10:155,7:-7]))
  old=x
 cap.release();return out
a=np.array([sample(f) for f in [sys.argv[1],sys.argv[2],sys.argv[3] if len(sys.argv)>3 else 'Traffic.mp4']]).T
np.savetxt('Checkpoint motion.csv',np.c_[np.arange(190,272),a],header='frame,original,take7,take8',comments='',delimiter=',',fmt='%.4f')
im=Image.new('RGB',(1500,935),'#101a29');d=ImageDraw.Draw(im)
def title(x,y,msg,size=23,c='#e7edf4'):
 d.text((x,y),msg,font=ImageFont.truetype(font,size),fill=c)
title(65,42,'Checkpoint  /  Apparent speed',40)
title(66,104,'Median optical flow in pixels per frame at 144 × 256. Upper scene only, excluding captions.',21,'#a7bad1')
colors=['#f7f6e8','#e89a6c','#44dfc0']
for j,s in enumerate(['Reference','Previous','Current']):title(842+195*j,172,s,24,colors[j])
b=np.stack([np.mean(a[max(0,i-2):i+3],axis=0) for i in range(len(a))])
scale=int(np.ceil(np.max(b)))
for j in range(scale+1):
 y=554-314*j/scale;d.line((108,y,1420,y),'#324054',2);title(60,y-15,str(j),20)
for i in range(0,81,10):
 x=108+i*16;title(x-17,566,str(i+190),19,'#a7bad1')
for j in range(3):d.line([(108+i*16,554-314*y/scale) for i,y in enumerate(b[:,j])],colors[j],5)
for i,(s,l,r) in enumerate([('Descent',195,212),('Checkpoint',212,250),('Near pause',225,235),('Car approach',250,271)]):
 y=636+i*54;title(69,y,s);title(416,y,f'Frames {l}–{r-1}',21,'#a7bad1')
 values=a[l-190:r-190].mean(0);print(s,values)
 for j,v in enumerate(values):title(842+j*195,y,f'{v:.2f}',24,colors[j])
title(68,871,'Graph uses a five-frame moving average. Table uses raw values. Moving objects and perspective also affect the result.',17,'#a7bad1')
im.save('Checkpoint motion.png')

