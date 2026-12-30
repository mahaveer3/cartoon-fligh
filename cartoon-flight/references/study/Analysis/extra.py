from scan import *
def initial(n):
 picks=Path('Analysis/selected.txt').read_text().splitlines()[n-1].split('|')
 cuts=json.loads((D/f'{n:02}.json').read_text())
 return [(*cuts[int(k)][:3],j) for j,part in enumerate(picks) for k in part.split()]
def more(n,a):
 x=a[:,np.r_[2:62,75:94],::2].astype('f')
 d=np.abs(np.diff(x,axis=0)).mean((1,2,3))
 hist=np.array([np.bincount((b[:,:,0]//48*36+b[:,:,1]//48*6+b[:,:,2]//48).astype(int).ravel(),minlength=216) for b in x])/x[0,:,:,0].size
 h=abs(hist[12:]-hist[:-12]).sum(1)*.5
 out=[]
 occupied=[(i+j)/2 for i,j,*_ in initial(n)]
 for k in range(2,len(d)-2):
  if min(abs(k-b) for b in occupied)<7:continue
  if d[k]>max(d[k-1],d[k+1])*1.5 and d[k]>max(7,1.7*np.median(d[k-2:k+3])) and abs(hist[k+1]-hist[k]).sum()>.21:
   out.append((k,k+1,'C'));occupied.append(k)
 for k in np.argsort(-h):
  if h[k]<.48:break
  if min(abs(k+6-b) for b in occupied)<17:continue
  out.append((int(k),int(k+12),'F'));occupied.append(k+6)
 return sorted(out)
if __name__=='__main__':
 items=[]
 for n in range(1,30):
  a=np.load(D/f'{n:02}.npy');out=more(n,a)
  (D/f'x{n}.json').write_text(json.dumps(out))
  for k,(i,j,t) in enumerate(out):
   tile=np.zeros((88,135,3),np.uint8)
   for z,b in enumerate([max(0,i-2),(i+j)//2,min(len(a)-1,j+2)]):tile[:75,z*45:z*45+44]=cv2.resize(a[b],(44,75))
   cv2.putText(tile,f'{n}.{k} {t}{i}',(0,86),0,.36,(80,245,255),1,cv2.LINE_AA);items.append(tile)
 print(len(items))
 while len(items)%10:items.append(np.zeros_like(items[0]))
 for i in range(0,len(items),170):cv2.imwrite(str(D/f'e{i}.jpg'),np.vstack([np.hstack(items[j:j+10]) for j in range(i,min(i+170,len(items)),10)]))
