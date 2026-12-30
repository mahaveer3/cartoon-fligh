"""Framing, grade and velocity-aligned shutter integration. Input is a clean render."""
import cv2,numpy as np,subprocess as sp
from pathlib import Path
cv2.setNumThreads(3)
anchors=np.array([[0,1.146,.523,.512],[13,1.116,.517,.5],[24,1.10,.496,.504],[32,1.178,.515,.505],[61,1.176,.517,.502],[71,1.075,.486,.488],[83,1.097,.512,.481],[111,1.093,.512,.481],[137,1.022,.5,.5],[151,1.031,.505,.501],[174,1.105,.52,.497],[190,1.127,.519,.505],[207,1.093,.502,.499],[224,1.064,.505,.498],[241,1.074,.502,.502],[251,1.098,.51,.493],[265,1.152,.515,.505],[271,1.107,.511,.508],[279,1.231,.496,.501],[299,1.235,.496,.5]])
def framing(i):
 a=np.clip(np.arange(i-4,i+5),0,299)
 return [np.average(np.interp(a,anchors[:,0],anchors[:,j]),weights=[1,2,4,7,9,7,4,2,1]) for j in (1,2,3)]
def crop(im,i):
 s,x,y=framing(i);h,w=im.shape[:2]
 a=int(w*(x-.5/s));b=int(h*(y-.5/s))
 return im[b:b+round(h/s),a:a+round(w/s)]
def measure(source):
 ca,cb=cv2.VideoCapture(source),cv2.VideoCapture("wide.mp4")
 grid=[]
 for i in range(300):
  target=ca.read()[1];take=crop(cb.read()[1],i)
  def lab(x):
   return cv2.cvtColor(cv2.resize(x,(144,256),interpolation=cv2.INTER_AREA),cv2.COLOR_BGR2LAB).astype(np.float32)
  a=lab(target);b=lab(take)
  a[174:187]=b[174:187]
  grid.append(cv2.resize(a-b,(4,6),interpolation=cv2.INTER_AREA))
 grid=np.clip(grid,[-54,-16,-16],[54,16,16])
 np.save('grade.npy',np.array([np.mean(grid[max(i-4,0):i+5],axis=0) for i in range(300)],np.float32))
def finish():
 cap=cv2.VideoCapture("wide.mp4")
 grid=np.load('grade.npy') if Path('grade.npy').exists() else None
 p=sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s','1080x1920','-r','30','-i','-','-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-c:v','libx264','-crf','12','-preset','veryfast','clean.mp4'],stdin=sp.PIPE)
 yy,xx=np.mgrid[:1920,:1080].astype(np.float32)
 prev=None
 for i in range(300):
  ok,img=cap.read();assert ok
  img=crop(img,i)
  if grid is not None:
   h,w=img.shape[:2]
   delta=cv2.resize(grid[i]*np.array([.72,.68,.68],np.float32),(w,h),interpolation=cv2.INTER_CUBIC)
   img=cv2.cvtColor(cv2.add(cv2.cvtColor(img,cv2.COLOR_BGR2LAB),delta,dtype=cv2.CV_8U),cv2.COLOR_LAB2BGR)
  img=cv2.resize(img,(1080,1920),interpolation=cv2.INTER_CUBIC)
  gray=cv2.cvtColor(cv2.resize(img,(270,480),interpolation=cv2.INTER_AREA),cv2.COLOR_BGR2GRAY)
  if prev is not None and not (270<=i<=280):
   motion=cv2.calcOpticalFlowFarneback(gray,prev,None,.5,4,17,3,5,1.1,0)
   motion=cv2.resize(np.clip(motion,-14,14),(1080,1920))
   dx,dy=cv2.split(motion*(.10 if 25<=i<65 or i>218 else .25))
   blur=img.astype(np.float32)*2
   for factor in [-2,-1,1,2]:
    blur+=cv2.remap(img,xx+dx*factor,yy+dy*factor,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
   img=(blur/6).astype(np.uint8)
  # Small halation only around the hottest optics
  hot=cv2.threshold(cv2.cvtColor(img,cv2.COLOR_BGR2GRAY),232,255,cv2.THRESH_TOZERO)[1]
  hot=cv2.GaussianBlur(cv2.resize(hot,(270,480),interpolation=cv2.INTER_AREA),(13,13),2.65)
  glow=cv2.cvtColor(cv2.resize(hot,(1080,1920)),cv2.COLOR_GRAY2BGR)
  img=cv2.addWeighted(img,1,glow,.054,0)
  prev=gray
  p.stdin.write(img)
 p.stdin.close();assert p.wait()==0
if __name__=='__main__':
 import sys
 if len(sys.argv)>1:measure(sys.argv[1])
 finish()

