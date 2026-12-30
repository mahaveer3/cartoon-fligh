from extra import *
adds='1.2 1.3 1.4 1.5 1.7 1.8 1.10 1.11 2.0 2.1 2.2 2.4 2.6 3.0 3.3 4.0 4.1 5.1 7.0 7.2 8.0 8.2 8.3 9.1 10.0 11.2 11.3 11.5 12.3 12.4 12.5 12.6 13.0 13.2 13.3 13.4 13.8 13.9 13.11 14.0 14.1 14.2 14.4 14.9 14.10 15.0 15.3 15.4 15.5 15.6 15.7 15.8 16.2 16.3 16.5 17.0 17.3 18.0 18.1 18.2 19.3 20.0 21.3 21.4 22.1 22.2 22.3 22.4 23.0 23.1 23.2 24.0 24.1 24.2 24.3 24.4 24.5 24.6 24.7 24.9 24.11 24.13 25.0 25.1 25.2 25.3 25.4 26.0 26.2 26.4 28.0 28.1 28.2 28.3'.split()
def events(n):
 ext=json.loads((D/f'x{n}.json').read_text())
 return sorted(initial(n)+[(*e,2) for k,e in enumerate(ext) if f'{n}.{k}' in adds])
if __name__=='__main__':
 tiles=[]
 for n in range(1,30):
  a=np.load(D/f'{n:02}.npy')
  for k,(i,j,t,u) in enumerate(events(n)):
   if u==0:continue
   h=(i+j)//2
   tile=np.zeros((75,172,3),np.uint8)
   for z,b in enumerate([h-7,h-2,h,h+2,h+7]):
    tile[:60,z*34:z*34+34]=cv2.resize(a[min(len(a)-1,max(b,0))],(34,60))
   cv2.putText(tile,f'{n}.{k} {t}{h}',(0,72),0,.37,(100,255,255),1,cv2.LINE_AA);tiles.append(tile)
 while len(tiles)%8:tiles.append(np.zeros_like(tiles[0]))
 cv2.imwrite(str(D/'uncertain.jpg'),np.vstack([np.hstack(tiles[i:i+8]) for i in range(0,len(tiles),8)]))
