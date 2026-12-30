import cv2,numpy as np,os,csv
from pathlib import Path
os.chdir(Path(__file__).resolve().parent.parent)
cv2.setNumThreads(1)
cv2.setRNGSeed(7)
D=Path('Analysis/camera');D.mkdir(exist_ok=True)
inventory=list(csv.DictReader(open('Video inventory.csv',encoding='utf-8-sig')))
runs=[(3,1283,1846),(19,986,1533),(9,435,863),(6,1173,1592),(6,589,969),(16,0,367),(26,0,354),(22,1495,1815),(24,210,525),(20,961,1272)]
def name(n,i,j):return f'{n:02}_{i}'
def flow(a,b):
 mask=np.full(a.shape,255,np.uint8);mask[409:493]=0;mask[:9]=0;mask[-9:]=0
 p=cv2.goodFeaturesToTrack(a,340,.008,10,mask=mask,blockSize=5)
 if p is None or len(p)<10:return [0]*8
 kw=dict(winSize=(21,21),maxLevel=3,criteria=(3,16,.025))
 q,st,e=cv2.calcOpticalFlowPyrLK(a,b,p,None,**kw)
 back,st2,_=cv2.calcOpticalFlowPyrLK(b,a,q,None,**kw)
 ok=(st*st2*(e<24)*(np.linalg.norm(p-back,axis=2)<1.3)).ravel()>0
 p=p[ok,0]-[180.,320.];q=q[ok,0]-[180.,320.]
 if len(p)<9:return [0]*8
 mat,inl=cv2.estimateAffinePartial2D(p,q,method=cv2.RANSAC,ransacReprojThreshold=2.1,maxIters=350,refineIters=8)
 if mat is None:return [0]*8
 r=p[inl.ravel()>0];cells=len(set(tuple(k) for k in np.floor((r+[180,320])/[90,128])))
 return [*mat[:,2],np.hypot(*mat[:,0]),np.degrees(np.arctan2(mat[1,0],mat[0,0])),len(r),len(p),cells,cv2.contourArea(cv2.convexHull(r.astype('f')))/(360*640)]
def track(n,i,j):
 key=name(n,i,j)
 c=cv2.VideoCapture('Small copies/'+inventory[n-1]['Video ID']+'.mp4');c.set(1,i)
 out=[];tiles=[]
 for f in range(i,j):
  ok,x=c.read();assert ok
  if f in np.linspace(i,j-1,16).round().astype(int):
   pic=cv2.resize(x,(92,164));cv2.putText(pic,str(f),(3,159),0,.45,(0,250,255),1,cv2.LINE_AA);tiles.append(pic)
  y=cv2.cvtColor(x,cv2.COLOR_BGR2GRAY)
  if f>i:out.append([f-1,*flow(last,y)])
  last=y
 c.release()
 cv2.imwrite(str(D/(key+'.jpg')),np.hstack(tiles))
 np.savetxt(D/(key+'.csv'),out,delimiter=',',header='start_frame,dx_px,dy_px,scale,rotation_deg,inliers,tracks,cells,coverage',comments='',fmt='%.8g')
 print(key,flush=True)
if __name__=='__main__':
 for r in runs:track(*r)

