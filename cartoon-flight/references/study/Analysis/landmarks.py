from people import *
import csv
H=[(1,12,540,45,287,814),(3,12,780,63,270,800),(10,6,840,45,273,735),(15,25,1020,39,375,1118),(17,28,480,54,324,874),(30,17,970,23,217,655)]
E=[(0,12,300,65,573,253,294,380,291,47,45),(1,12,540,82,335,177,163,241,163,23,22),(2,12,645,45,445,202,243,306,241,36,36),(3,12,780,159,374,238,154,293,152,19,19),(7,22,600,36,645,268,297,426,313,55,55),(10,6,840,57,298,147,161,209,148,22,22),(31,21,597,49,670,286,438,448,428,56,56)]
for name,data,header in [('height',H,'crop,video,frame,crown,chin,foot,heads'),('eyes',E,'crop,video,frame,left_edge,right_edge,x1,y1,x2,y2,diameter1,diameter2,center_px,ratio,gap_px')]:
 tiles=[];vals=[]
 with open(P/(name+'.csv'),'w',newline='') as out:
  out.write(header+'\n')
  for row in data:
   j,n,i,*r=row;a=cv2.imread(str(P/f'{j}.png'));color=(0,230,255)
   if name=='height':
    top,chin,foot=r;v=(foot-top)/(chin-top);ext=[round(v,3)]
    for y in r:cv2.line(a,(0,y),(a.shape[1]-1,y),color,2)
    a=cv2.resize(a,(round(480*a.shape[1]/a.shape[0]),480),interpolation=cv2.INTER_AREA)
   else:
    l,u,x,y,z,b,d,e=r;dist=np.hypot(z-x,b-y);v=100*dist/(u-l);ext=[round(dist,1),round(v/100,4),round(dist-(d+e)/2,1)]
    for X in [l,u]:cv2.line(a,(X,y-32),(X,y+32),color,2)
    cv2.line(a,(x,y),(z,b),color,2)
    for X,Y in [(x,y),(z,b)]:cv2.circle(a,(X,Y),4,(0,30,255),-1)
    a=a[max(0,y-int(.22*(u-l))):y+int(.22*(u-l)),max(0,l-5):u+5]
    a=cv2.resize(a,(292,130))
   vals.append(v);csv.writer(out).writerow([*row,*ext])
   a=cv2.copyMakeBorder(a,0,30,0,4,cv2.BORDER_CONSTANT,value=(29,25,23));cv2.putText(a,f'{n:02} F{i}  {v:.2f}',(4,len(a)-9),0,.48,(160,245,208),1,cv2.LINE_AA);tiles.append(a)
 print(name,vals,np.median(vals))
 save(name,np.hstack(tiles) if name=='height' else np.vstack([np.hstack(tiles[:4]),np.hstack(tiles[4:]+[np.zeros_like(tiles[0])])]))
im=cv2.imread(str(P/'blinks.jpg'));save('timing',np.vstack([im[:7*131],im[8*131:]]))
