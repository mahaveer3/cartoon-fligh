from motion import *
def read(r):
 a=np.loadtxt(D/(name(*r)+'.csv'),delimiter=',',skiprows=1)
 f,x,y,s,ang,c,k,g,h=a.T
 good=(c>=16)&(c>=.45*k)&(g>=6)&(h>.12)&(s>.80)&(s<1.2)
 z=np.log2(s.clip(.01));a=np.c_[x,y,z,ang];a[~good]=np.nan
 return a
def calc(a):
 v=np.nanmean(a,axis=0)*30
 return np.r_[np.linalg.norm(v[:2]),v]
if __name__=='__main__':
 import sys
 for r in runs:
  if not (D/(name(*r)+'.csv')).exists() or (len(sys.argv)>1 and str(r[0]) not in sys.argv):continue
  a=read(r)
  print(name(*r),len(a),round(np.isfinite(a[:,0]).mean(),2))
  for i in range(0,len(a),15):
   b=a[i:i+15];ok=np.isfinite(b[:,0]).sum()
   if ok:print('%d %d %d %d %.2f %d'%(i+r[1],ok,*calc(b)[1:]))
   else:print(i+r[1],'-')
