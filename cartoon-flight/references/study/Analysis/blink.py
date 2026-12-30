from people import *
def strip(n,start,x,y,w,h,frames=60,step=1):
 cap=cv2.VideoCapture('Small copies/'+M[n-1]['id']+'.mp4');cap.set(1,start);tiles=[]
 for i in range(start,start+frames*step):
  ok,a=cap.read()
  if (i-start)%step:continue
  b=cv2.resize(a[y:y+h,x:x+w],(124,60));cv2.putText(b,str(i),(0,12),0,.38,(0,190,255),1);tiles.append(b)
 save('b'+str(start),np.vstack([np.hstack(tiles[k:k+10]) for k in range(0,frames,10)]))
if __name__=='__main__':
 strip(12,600,153,180,110,83)
 strip(22,570,55,215,234,118)
 strip(12,268,160,218,125,96)
 strip(12,1880,83,266,190,114,70)
 strip(21,540,48,160,225,130,100)
