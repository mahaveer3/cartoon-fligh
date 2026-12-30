import sys,cv2,numpy as np,subprocess as sp
from PIL import Image,ImageDraw,ImageFont
from art import font
paths=[sys.argv[1],sys.argv[2],sys.argv[3] if len(sys.argv)>3 else 'Traffic.mp4']
caps=[cv2.VideoCapture(p) for p in paths]
proc=sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-r','30','-s','1215x774','-i','-','-i',paths[2],'-map','0:v','-map','1:a?','-vf','pad=1216:774,format=yuv420p','-c:v','libx264','-crf','17','-preset','veryfast','-c:a','copy','-movflags','+faststart','Frame comparison.mp4'],stdin=sp.PIPE)
stills=[]
for i in range(300):
 pics=[]
 for cap in caps:
  ok,img=cap.read();assert ok
  pics.append(cv2.resize(img,(405,720),interpolation=cv2.INTER_AREA))
 bar=Image.new('RGB',(1215,54),'#162134');d=ImageDraw.Draw(bar)
 for j,label in enumerate(['REFERENCE','PREVIOUS','CURRENT']):
  d.text((j*405+14,15),label,fill='white',font=ImageFont.truetype(font,22))
 d.text((1010,16),f'FRAME {i:03d} / 299',fill='#a7d4cd',font=ImageFont.truetype(font,18))
 tile=np.vstack([np.array(bar)[:,:,::-1],np.hstack(pics)])
 proc.stdin.write(tile)
 if i in [0,42,96,138,172,223,270,299]:stills.append(cv2.resize(tile,(549,350),interpolation=cv2.INTER_AREA))
proc.stdin.close();assert proc.wait()==0
cv2.imwrite('Comparison.jpg',np.vstack([np.hstack(stills[i:i+2]) for i in range(0,8,2)]))


