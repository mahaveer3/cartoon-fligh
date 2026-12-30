from pathlib import Path
import os,subprocess as sp,numpy as np,cv2 as cv,zipfile,json
os.chdir(Path(__file__).resolve().parent)
out='Burj Al Arab - Waterfront.mp4'
sp.run(['ffmpeg','-v','error','-y','-i','study/picture.mp4','-i','Gulf.wav','-map','0:v','-map','1:a','-c:v','copy','-c:a','aac','-b:a','224k','-movflags','+faststart',out],check=True)
data=json.loads(sp.check_output(['ffprobe','-v','error','-count_frames','-show_entries','stream=codec_name,avg_frame_rate,width,height,duration,nb_read_frames,sample_rate,channels','-of','json',out]))
print(data)
v,a=data['streams']
assert int(v['nb_read_frames'])==300 and v['avg_frame_rate']=='30/1' and (v['width'],v['height'])==(1920,1080) and a['channels']==2
assert all(abs(float(x['duration'])-10)<.01 for x in (v,a))
samples=[];motion=[]
cap=cv.VideoCapture(out)
for i in range(300):
 ok,pic=cap.read()
 assert ok
 small=cv.resize(pic,(352,198),interpolation=cv.INTER_AREA)
 if i>0:motion.append(float(cv.absdiff(small,last).mean()))
 last=small
 if i%15==0 or i==299:samples.append(small)
 if i==299:cv.imwrite('Preview.jpg',pic,[1,94])
assert min(motion)>.01
print('Mean frame difference range',min(motion),max(motion))
cap.release()
cv.imwrite('Frames.jpg',np.vstack([np.hstack(samples[i:i+3]) for i in range(0,21,3)]),[1,95])
from background_review import make_sheet
make_sheet(out,'Background.jpg')
with zipfile.ZipFile('Dubai waterfront source.zip','w',8) as z:
 for f in [*Path('engine').glob('*.hpp'),*Path('film').glob('*'),*map(Path,['render.py','sound.py','finish.py','study/test.py','study/testcoast.py','background_review.py','Scene.md','Gulf.wav'])]:
  z.write(f)
