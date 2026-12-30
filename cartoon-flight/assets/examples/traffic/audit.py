import cv2,numpy as np,csv,sys
from pathlib import Path
def capture(p):return cv2.VideoCapture(str(p))
def read(c):
 ok,a=c.read();assert ok
 return cv2.resize(a,(144,256),interpolation=cv2.INTER_AREA)
def measure(src,movie,output):
 a,b=capture(src),capture(movie)
 rows=[];prev=None
 for i in range(300):
  x,y=read(a),read(b)
  xx,yy=[cv2.cvtColor(im,cv2.COLOR_BGR2LAB).astype(float) for im in (x,y)]
  d=abs(xx-yy)
  if prev is None:motion=[0,0]
  else:motion=[np.median(np.linalg.norm(cv2.calcOpticalFlowFarneback(p,im,None,.5,3,19,3,5,1.2,0),axis=2)) for p,im in zip(prev,[xx[:,:,0].astype('uint8'),yy[:,:,0].astype('uint8')])]
  prev=[xx[:,:,0].astype('uint8'),yy[:,:,0].astype('uint8')]
  rows.append([i,*d.mean(axis=(0,1)),*(yy-xx).mean(axis=(0,1)),*motion])
 np.savetxt(output,rows,delimiter=',',header='frame,L_abs,a_abs,b_abs,L_bias,a_bias,b_bias,reference_flow,render_flow',comments='',fmt='%.4f')
 for a,b in [(0,20),(28,63),(83,117),(155,194),(212,250),(280,300)]: print(a,b,np.round(np.mean(rows[a:b],axis=0)[1:],1))
if __name__=='__main__':measure(*sys.argv[1:])

