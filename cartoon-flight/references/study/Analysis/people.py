from scan import *
P=Path('Analysis/people');P.mkdir(exist_ok=True)
def get(n,i,src=True):
 id=M[n-1]['id']
 file=next(Path('references').glob(id+'.*')) if src else Path('Small copies/'+id+'.mp4')
 c=cv2.VideoCapture(str(file));c.set(cv2.CAP_PROP_POS_FRAMES,i);a=c.read()[1];c.release();return a
def save(name,x):cv2.imwrite(str(P/(str(name)+'.jpg')),x,[1,97])
samples=[(12,300),(12,540),(12,645),(12,780),(12,1800),(12,1920),(21,1140),(22,600),(16,300),(16,1260),(6,840),(1,570),(2,420),(5,1200),(17,1320),(25,1020),(27,0),(28,480),(9,900),(14,1320)]
if __name__=='__main__':
 t=[]
 for j,(n,i) in enumerate(samples):
  a=get(n,i,False);cv2.putText(a,str(j),(5,50),0,1.4,(0,180,255),3);t.append(cv2.resize(a,(198,352)))
 save('all',np.vstack([np.hstack(t[i:i+5]) for i in range(0,20,5)]))
