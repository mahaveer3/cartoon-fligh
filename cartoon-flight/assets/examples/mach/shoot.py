import sys, subprocess as sp, json, tempfile, shutil, os
from pathlib import Path
os.chdir(Path(__file__).resolve().parent)
kit=Path(__file__).resolve().parent
s=json.loads(Path('scene.json').read_text())
probe=len(sys.argv)>1
width=640 if probe else s['width']
folder=Path('review' if probe else 'render')
folder.mkdir(exist_ok=True)
folder=folder.resolve()
def fl(x): return str(float(x))+'f'
keys=[]
for k in s['camera']:
 t,x,y,z,a,b,c,angle,bank=map(fl,k)
 keys.append(f'{{{t},{{{x},{y},{z}}},{{{a},{b},{c}}},{angle},{bank}}},')
data=(kit/'assets/data').as_posix()+'/'
times=','.join(str(i) for i,_ in s['cues'])
for n,size in [('cloudbank.bin',33554432),('ink.rgb',12000000),('terrain.rgb',75497472)]:
 assert (Path(data)/n).stat().st_size==size
with tempfile.TemporaryDirectory(dir=folder) as work:
 d=Path(work).resolve()
 (d/'settings.hpp').write_text('#include <string>\nconst std::string dataDir="'+data+'";\nconstexpr int frameCount=300,sceneWidth='+str(width)+',hits[]={'+times+'};\nconstexpr bool physicalTrack=false,orbitEffects=true;\n')
 (d/'keys.inc').write_text('\n'.join(keys))
 (d/'performance.inc').write_text('\n'.join([f'glance({i},{fl(v)});' for i,v in s['glances']]+[f'l.shut=std::max(l.shut,1-.5f*abs(i-{i}));' for i in s['blinks']]))
 exe=d/'shoot.exe'
 sp.run(['g++','-std=c++20','-O3','-ffast-math','-pthread','-I','engine','-I',d,'film/film.cpp','-o',exe],check=True)
 if probe:
  frames=list(map(int,sys.argv[1:]))
  sp.run([exe,*map(str,frames)],cwd=d,check=True)
  import cv2
  for i in frames:cv2.imwrite(str(folder/f'{i:03}.jpg'),cv2.imread(str(d/f'polish{i:03}.ppm')),[1,94])
 else:
  with sp.Popen(['ffmpeg','-nostdin','-v','error','-f','image2pipe','-framerate','30','-vcodec','ppm','-i','pipe:0','-c:v','libx264','-threads','3','-crf','13','-preset','veryfast','-pix_fmt','yuv420p','-movflags','+faststart','-y',folder/'picture.mp4'],stdin=sp.PIPE) as enc:
   for i in range(0,300,12):
    frames=range(i,i+12)
    sp.run([exe,*map(str,frames)],cwd=d,check=True)
    for j in frames:
     p=d/f'polish{j:03}.ppm'
     with p.open('rb') as img:shutil.copyfileobj(img,enc.stdin)
     p.unlink()
    print(i+12,flush=True)
   enc.stdin.close()
   assert enc.wait()==0
  shutil.copy(d/'trajectory.csv','trajectory.csv')
