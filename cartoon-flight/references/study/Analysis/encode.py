from pathlib import Path
import subprocess as sp, json,re,os,time
from fractions import Fraction
os.chdir(Path(__file__).resolve().parent.parent)
ids=re.findall(r'shorts/([\w-]{11})',Path('links.txt').read_text())
Path('Small copies').mkdir(exist_ok=True)
for n,id in enumerate(ids,1):
 p=next(Path('references').glob(id+'.*'))
 out=Path('Small copies')/(id+'.mp4')
 meta=Path('Analysis/review')/(id+'.json')
 if meta.exists() and out.exists():continue
 start=time.time()
 v=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_streams','-show_packets','-show_entries','packet=pts_time,duration_time:stream=width,height,r_frame_rate,avg_frame_rate,nb_frames,codec_name','-of','json',str(p)]))
 t=sorted(float(x['pts_time']) for x in v['packets'])
 data=v['streams'][0]
 data.update(id=id,n=n,file=p.name,size=p.stat().st_size,t=t)
 # Every decoded image goes to the proxy. Count decoded frames via the FFmpeg progress log.
 r=sp.run(['ffmpeg','-nostdin','-loglevel','error','-xerror','-y','-threads','4','-i',str(p),'-map','0:v:0','-map','0:a:0','-vf','scale=360:640:flags=area,setsar=1','-c:v','libx264','-threads','4','-preset','veryfast','-crf','24','-pix_fmt','yuv420p','-fps_mode','passthrough','-c:a','aac','-b:a','80k','-movflags','+faststart','-progress','pipe:1',str(out)],stdout=sp.PIPE,text=True)
 if r.returncode:print('FAILED',id,flush=True);continue
 frames=int(re.findall(r'frame=(\d+)',r.stdout)[-1])
 data.update(count=frames,proxy=out.stat().st_size)
 meta.write_text(json.dumps(data))
 print(n,id,frames,len(t),round(t[-1],4),round(time.time()-start,1),flush=True)
