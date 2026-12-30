from scan import *
def find(n):
 a=np.load(D/f'{n:02}.npy')
 x=a[:,np.r_[3:61,75:93],2:52].astype('f')
 x=x.reshape(len(x),19,4,10,5,3).mean((2,4)).reshape(len(x),-1)
 d=np.abs(np.diff(x,axis=0)).mean(1)
 out=[]
 for k in range(3,len(d)-3):
  near=np.r_[d[max(0,k-6):k],d[k+1:k+7]]
  if d[k]>10 and d[k]>np.median(near)*2.1+3 and d[k]>=max(d[k-2:k+3]) and d[k]>1.28*max(d[k-1],d[k+1]):
   out.append((k,k+1,'C',round(float(d[k]))))
 scores=[]
 for l in [6,8,10,12,14,16,20]:
  start=x[:-l];end=x[l:]
  gap=end-start
  err=sum(abs(x[h:h+len(start)]-start-gap*(h/l)) for h in [l//4,l//2,3*l//4])/3
  fit=np.maximum(0,abs(gap)-err*5-9).mean(1)
  quality=fit/(abs(gap).mean(1)+1)
  score=fit**.4*quality**.6
  for i in np.where((fit>4)&(quality>.14))[0]:
   scores.append((float(score[i]),int(i),int(i+l)))
 for s,i,j in sorted(scores,reverse=True):
  if any(abs(i+j-u-v)<max(22,j-i+v-u) for u,v,*_ in out):continue
  out.append((i,j,'F',round(s,2)))
 return sorted(out)
def preview(lo,hi):
 items=[]
 for n in range(lo,hi+1):
  a=np.load(D/f'{n:02}.npy')
  cuts=find(n)
  print(n,len(cuts))
  (D/f'{n:02}.json').write_text(json.dumps(cuts))
  for k,(i,j,t,s) in enumerate(cuts):
   tile=np.zeros((91,139,3),np.uint8)
   for z,b in enumerate([max(0,i-2),(i+j)//2,min(len(a)-1,j+2)]):
    tile[:75,z*46:z*46+44]=cv2.resize(a[b],(44,75))
   cv2.putText(tile,f'{n}.{k} {t}{i} {s}',(0,87),0,.34,(50,255,255) if t=='F' else (255,255,255),1,cv2.LINE_AA)
   items.append(tile)
 while len(items)%9:items.append(np.zeros_like(items[0]))
 cv2.imwrite(str(D/f'p{lo}.jpg'),np.vstack([np.hstack(items[i:i+9]) for i in range(0,len(items),9)]))
if __name__=='__main__':
 for i in range(1,30,5):preview(i,min(i+4,29))
