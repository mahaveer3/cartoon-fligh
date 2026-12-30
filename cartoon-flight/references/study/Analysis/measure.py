from people import *
import csv
for j,n,i,x,y,r,b in [(30,17,970,60,220,185,565),(31,21,597,120,75,357,344)]:
 a=get(n,i);s=a.shape[1]//360;im=a[y*s:b*s,x*s:r*s];cv2.imwrite(str(P/f'{j}.png'),im);save(j,im)
def blink(n,start,x,y,w,h):
 c=cv2.VideoCapture(str(next(Path('references').glob(M[n-1]['id']+'.*'))));c.set(1,start)
 seq=[]
 for i in range(start,start+5):
  a=c.read()[1];s=a.shape[1]//360
  b=cv2.resize(a[y*s:(y+h)*s,x*s:(x+w)*s],(208,104),interpolation=cv2.INTER_AREA)
  b=cv2.copyMakeBorder(b,0,27,0,3,cv2.BORDER_CONSTANT,value=(27,22,17))
  cv2.putText(b,f'{n:02}   F{i}',(5,124),0,.55,(163,247,208),1,cv2.LINE_AA);seq.append(b)
 return np.hstack(seq)
save('blinks',np.vstack([blink(*k) for k in [(12,286,155,264,124,62),(12,310,159,252,126,63),(12,316,155,252,126,63),(12,637,165,201,88,44),(12,652,166,185,88,44),(12,1915,104,272,152,76),(21,599,162,176,156,78),(21,600,163,176,156,78),(21,635,150,176,156,78)]]))

