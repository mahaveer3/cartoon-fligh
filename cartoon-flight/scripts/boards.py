"""Offline still review. Run with a project directory. No movie encoder."""
import argparse,hashlib,json,csv,shutil,math
from pathlib import Path
import numpy as np, cv2
lib=Path(__file__).resolve().parents[1]/'references/library'
def read(p):return json.loads(p.read_text(encoding='utf-8-sig'))
def stamp(p):
 h=hashlib.sha256()
 for f in [p/'Story.json',p/'FrameDirection.jsonl',p/'Compare.json',*sorted((p/'poses').glob('*.txt')),*sorted((p/'stills').glob('*.jpg')),*sorted((p/'shot').rglob('*')),*sorted((p/'engine').rglob('*')),*sorted((p/'Boards').glob('*.jpg')),p/'Boards/index.html']:
  if f.is_file():h.update(str(f.relative_to(p)).encode());h.update(f.read_bytes())
 return h.hexdigest()
def gate(p):
 if not p or not (p/'Boards/approved.txt').exists() or (p/'Boards/approved.txt').read_text()!=stamp(p):
  raise SystemExit('First present every frame and obtain approval for these boards. See references/boards.md.')
def stats(im):
 im=cv2.resize(im,(180,320),interpolation=cv2.INTER_AREA)[:235]
 g=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY)
 return [round(float(v),2) for v in (g.mean(),g.std(),cv2.cvtColor(im,cv2.COLOR_BGR2HSV)[:,:,1].mean(),cv2.Laplacian(g,cv2.CV_32F).var(),(cv2.Canny(g,55,135)>0).mean()*100,*im.mean(axis=(0,1))[::-1])]
def build(p):
 plan=read(p/'Story.json');cfg=read(p/'Compare.json');fps=plan['fps'];n=plan['frames']
 rows=[json.loads(x) for x in (p/'FrameDirection.jsonl').read_text(encoding='utf-8-sig').splitlines()]
 if len(rows)!=n:raise ValueError('Compile the plan first')
 catalog={x['no']:x for x in read(lib/'library.json')}
 path=p/'Boards';path.mkdir(exist_ok=True)
 (path/'approved.txt').unlink(missing_ok=True)
 labels='luma contrast saturation sharpness edges R G B'.split()
 data=[];cache={};sheet=[];poses=[];last=0;warnings=[]
 for i in range(n):
  pose=np.array([float(x) for x in (p/'poses'/f'{i}.txt').read_text().split()])
  if pose.shape!=(8,) or not np.isfinite(pose).all():raise ValueError('Camera pose '+str(i))
  poses.append(pose)
  # Check accumulated movement against the last significant pose, ignoring roll jitter.
  a=poses[last]
  if np.linalg.norm(a[:3]-pose[:3])>=cfg.get('translation',.15) or abs(a[6]-pose[6])>=2 or i in cfg['cuts']: last=i
  hold=(i-last)/fps
  if hold>=2 and (not warnings or i-warnings[-1]>=fps):warnings.append(i)
  if hold>3:raise ValueError(f'Camera fixed over three seconds at frame {i}. Travel or reframe.')
  seg,=[r for r in cfg['ranges'] if r[0]<=i<=r[1]]
  lo,hi,num,first,end,purpose=seg;ref=catalog[num]
  j=round(first+(end-first)*(i-lo)/max(1,hi-lo))
  if not 0<=j<ref['frames']:raise ValueError(seg)
  if num not in cache:
   cap=cv2.VideoCapture(str(lib/ref['file']));cache[num]=[]
   while True:
    ok,im=cap.read()
    if not ok:break
    cache[num].append(cv2.resize(im,(180,320),interpolation=3))
   cap.release()
  img=cv2.imread(str(p/'stills'/f'{i:06}.jpg'))
  if img is None or rows[i]['frame']!=i:raise ValueError(f'Missing frame {i}')
  other=cache[num][j]
  h=320;w=round(h*img.shape[1]/img.shape[0])
  panel=np.hstack([cv2.resize(img,(w,h),interpolation=3),np.full((h,6,3),24,np.uint8),other])
  panel=cv2.copyMakeBorder(panel,32,0,0,0,cv2.BORDER_CONSTANT,value=(39,31,22))
  cv2.putText(panel,f'{i:04}   {i/fps:.2f}s',(7,22),0,.55,(246,244,227),1,16)
  cv2.putText(panel,f'REF {num:02}   {j:03}',(w+14,22),0,.49,(138,218,239),1,16)
  sheet.append(panel)
  if i%25==24 or i==n-1:
   sheet.extend([np.zeros_like(panel)]*(25-len(sheet)))
   name=path/f'Sheet-{i//25+1:03}.jpg'
   if not cv2.imwrite(str(name),np.vstack([np.hstack(sheet[j:j+5]) for j in range(0,25,5)]),[1,94]):raise IOError(name)
   sheet=[]
  data.append([i,round(i/fps,3),num,j,purpose,round(hold,3),*pose,*stats(img),*stats(other)])
 with (path/'metrics.csv').open('w',newline='',encoding='utf-8') as f:
  q=csv.writer(f);q.writerow(['frame','seconds','reference','reference_frame','compare','hold_s','x','y','z','aimX','aimY','aimZ','fov','roll',*labels,*['ref_'+x for x in labels]]);q.writerows(data)
 source=Path(__file__).with_name('boards.html').read_text(encoding='utf-8-sig')
 payload=json.dumps(dict(topic=plan['topic'],data=data,refs=catalog,cast=cfg['cast'],shots=plan['shots']),ensure_ascii=True).replace('<',r'\u003c')
 (path/'index.html').write_text(source.replace('DATA_HERE',payload),encoding='utf8')
 (path/'review.sha256').write_text(stamp(p))
 print(n,'paired stills. Camera checks at 2s:',warnings,'Await user review.')
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('project',type=Path);ap.add_argument('--approve',metavar='REVIEW_DIGEST');ap.add_argument('--check',action='store_true');a=ap.parse_args();p=a.project.resolve()
 if a.check:gate(p)
 elif a.approve:
  if a.approve!=stamp(p) or a.approve!=(p/'Boards/review.sha256').read_text():raise SystemExit('Boards changed. Review again.')
  (p/'Boards/approved.txt').write_text(a.approve)
 else:build(p)

