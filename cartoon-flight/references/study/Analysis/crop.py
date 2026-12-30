from people import *
# proxy overview units
boxes={0:(64,100,180,211),1:(107,120,190,280),2:(70,82,164,174),3:(58,125,153,281),4:(60,120,146,201),5:(29,118,170,250),7:(10,78,196,254),9:(65,98,155,310),10:(51,78,160,291),15:(18,108,102,322),17:(0,70,198,326),18:(22,108,164,240)}
for j,(x,y,r,b) in boxes.items():
 n,i=samples[j];im=get(n,i);s=im.shape[1]/198
 a=im[round(y*s):round(b*s),round(x*s):round(r*s)]
 cv2.imwrite(str(P/f'{j}.png'),a);save(j,a)
 print(j,a.shape)
