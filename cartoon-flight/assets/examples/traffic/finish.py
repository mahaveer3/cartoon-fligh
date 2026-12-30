from art import Image,ImageDraw,ImageFont,font
import subprocess as sp, json,cv2,numpy as np
from pathlib import Path
words=['']
starts=[0,300]
timeline=Path('Timeline.json')
if timeline.exists():
    plan=json.loads(timeline.read_text(encoding='utf-8-sig'))
    if plan['frames']!=300 or plan['fps']!=30:
        raise SystemExit('Adapt the 300-frame traffic renderer and export checks to the requested duration first.')
    words=[beat.get('caption','') for beat in plan['shots']]
    starts=[beat['start_frame'] for beat in plan['shots']]+[plan['frames']]
if not Path('voice.m4a').exists():
 sp.run(['ffmpeg','-v','error','-f','lavfi','-i','anullsrc=r=48000:cl=stereo','-t','10','-c:a','aac','voice.m4a'],check=True)
def text(s):
 im=Image.new("RGBA",(1080,172));d=ImageDraw.Draw(im)
 size=71
 ff=ImageFont.truetype(font,size)
 while size>24 and ff.getlength(s)>1010:
  size-=1
  ff=ImageFont.truetype(font,size)
 if ff.getlength(s)>1010:
  raise ValueError('Shorten caption to fit the frame: '+s)
 for x,y,w in [(544,91,10),(540,86,8)]:d.text((x,y),s,anchor='mm',fill='white',stroke_width=w,stroke_fill='black',font=ff)
 return im.tobytes()
name="Traffic.mp4"
p=sp.Popen(['ffmpeg','-loglevel','error','-y','-i','clean.mp4','-f','rawvideo','-pix_fmt','rgba','-s','1080x172','-r','30','-i','-','-i','voice.m4a','-filter_complex','[0:v][1:v]overlay=0:1260:shortest=1,format=yuv420p[v]','-map','[v]','-map','2:a:0','-c:v','libx264','-crf','15','-preset','fast','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-c:a','copy','-movflags','+faststart',name],stdin=sp.PIPE)
for s,b,end in zip(words,starts,starts[1:]):
 raw=text(s)
 for i in range(b,end):p.stdin.write(raw)
p.stdin.close()
assert p.wait()==0
info=json.loads(sp.check_output(['ffprobe','-v','error','-count_frames','-show_entries','stream=codec_name,codec_type,width,height,nb_read_frames,duration,avg_frame_rate','-of','json',name]))['streams']
print(info)
v,a=info
assert (v['width'],v['height'],v['nb_read_frames'],v['avg_frame_rate'])==(1080,1920,'300','30/1')
assert a['codec_type']=='audio' and abs(float(a['duration'])-10)<.04 and float(v['duration'])==10
sp.run(['python','background_review.py',name,'Background.jpg','--frames','0','40','73','101','139','181','212','242','267','299'],check=True)
img=cv2.imread('Background.jpg')
cv2.imwrite('edges.jpg',cv2.resize(img,None,fx=.38,fy=.38,interpolation=cv2.INTER_AREA))
vid=cv2.VideoCapture(name)
pics=[]
for i in range(300):
 ok,img=vid.read();assert ok
 if i%6==0:pics.append(cv2.resize(img,(117,208),interpolation=cv2.INTER_AREA))
cv2.imwrite('motion.jpg',np.vstack([np.hstack(pics[i:i+10]) for i in range(0,50,10)]))

