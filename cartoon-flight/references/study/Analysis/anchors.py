from motion import *
for n,frames in [(22,[1495,1505,1515,1525,1535,1540]),(26,[252,258,264,270,276,282,288,294]),(16,[295,305,315,325,335,345,355,365])]:
 c=cv2.VideoCapture('Small copies/'+inventory[n-1]['Video ID']+'.mp4')
 c.set(1,frames[0]);tiles=[]
 for f in range(frames[0],frames[-1]+1):
  ok,x=c.read()
  if f in frames:
   a=x[140:480].copy()
   for k in range(0,360,20):cv2.putText(a,str(k),(k-6,334),0,.29,(10,255,255),1)
   cv2.putText(a,str(f),(3,19),0,.55,(0,255,255),1)
   tiles.append(a)
 cv2.imwrite(str(D/f'a{n}.jpg'),np.vstack([np.hstack(p) for p in np.array_split(tiles,2)]),[1,96])
 c.release()
