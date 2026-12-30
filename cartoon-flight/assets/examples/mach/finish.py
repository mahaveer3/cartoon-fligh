"""Produce both the captioned film and an alternate without type."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
import os,json,sys,subprocess as sp,math,cv2 as cv,numpy as np
os.chdir(Path(__file__).resolve().parent)
cv.setNumThreads(2)
scene=json.loads(Path('scene.json').read_text())
W=scene['width']
H=W*9//16
cues=scene['cues']
fontfile=Path(os.environ.get('WINDIR','C:/Windows'))/'Fonts/ariblk.ttf'
if os.environ.get("CARTOON_FONT"):
 fontfile=Path(os.environ["CARTOON_FONT"])
if not fontfile.is_file():
 raise SystemExit("Set CARTOON_FONT to a local bold TrueType font. The reference used Arial Black.")
def makeTitle(number):
 font=ImageFont.truetype(str(fontfile),246)
 word='MACH '
 box=font.getbbox(word+number,anchor='ls')
 img=Image.new('RGBA',(box[2]-box[0]+84,box[3]-box[1]+120))
 d=ImageDraw.Draw(img)
 def label(x,y,text,tint):
  d.text((x,y),text,font=font,anchor='ls',stroke_width=21,stroke_fill=(13,17,26,255),fill=tint)
 x=42-box[0];y=42-box[1]
 label(x,y+15,word+number,(13,17,26))
 label(x,y,word,'white')
 label(x+font.getlength(word),y,number,'#ffcd43')
 return np.array(img.convert('RGBa'))[:,:,[2,1,0,3]].copy()
titles=[makeTitle(x) for _,x in cues]
def stamp(im,i):
 h,w=im.shape[:2]
 for j,(mark,_) in enumerate(cues):
  u=i-mark
  hold=[21,16,28][j]
  if not 0<=u<hold:continue
  z=1+.219*math.exp(-u*.51)*math.cos(u*.94)
  remaining=min(1,(hold-u)/4)
  size=(w/1600)*z*(.91+.09*remaining)/3
  title=cv.resize(titles[j],None,fx=size,fy=size,interpolation=cv.INTER_AREA)
  th,tw=title.shape[:2]
  x=(w-tw)//2
  y=round(h*(.843 if j!=1 else .896)-th/2-h*.009*math.exp(-.4*u))
  roi=im[y:y+th,x:x+tw]
  alpha=title[:,:,3:].astype('f')*(remaining/255)
  roi[:]=np.minimum(255,roi*(1-alpha)+title[:,:,:3]*remaining+.5).astype(np.uint8)
 return im
if __name__=='__main__':
 if len(sys.argv)>1:
  frames=[30,40,90,103,201,224]
  arr=[stamp(cv.imread(f'review/{i:03}.jpg'),i) for i in frames]
  cv.imwrite('type.jpg',np.vstack([np.hstack(arr[j:j+2]) for j in range(0,6,2)]))
  sys.exit()
 v='render/picture.mp4'
 cap=cv.VideoCapture(v)
 common=['-i','sound.wav','-map','0:v','-map','1:a','-c:a','aac','-b:a','256k','-movflags','+faststart']
 sp.run(['ffmpeg','-v','error','-y','-i',v,*common,'-c:v','copy','X15-Speed-Clean.mp4'],check=True)
 with sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s',f'{W}x{H}','-r','30','-i','pipe:0',*common,'-c:v','libx264','-crf','15','-preset','fast','-pix_fmt','yuv420p','X15-Speed.mp4'],stdin=sp.PIPE) as enc:
  for i in range(scene['frames']):
   ok,im=cap.read()
   assert ok and im.shape[:2]==(H,W)
   enc.stdin.write(stamp(im,i).tobytes())
   if i==40:cv.imwrite('preview.jpg',im,[1,95])
  enc.stdin.close()
  assert enc.wait()==0
 cap.release()
 from background_review import make_sheet
 make_sheet('X15-Speed.mp4','Background.jpg')
