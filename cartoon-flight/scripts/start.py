"""Create and run an independent copy of an included example."""
from pathlib import Path
import argparse, hashlib, importlib.util, json, os, shutil, subprocess, sys
root = Path(__file__).resolve().parents[1]
options = sorted(p.name for p in (root/'assets/examples').iterdir() if p.is_dir())
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('scene',choices=options)
parser.add_argument('--mode',choices=['check','setup','preview','render'],default='preview')
parser.add_argument('--out',type=Path)
parser.add_argument('--plan',type=Path,help='Completed Story.json for a new editable project')
parser.add_argument('--review-project',type=Path)
args = parser.parse_args()
if args.mode=='render':
    from boards import gate
    gate(args.review_project)
source = root/'assets/examples'/args.scene
def fail(s):
    raise SystemExit(s)
manifest = json.loads((root/'checksums.json').read_text(encoding='utf-8-sig'))
for name, expected in manifest.items():
    p = root/name
    if not p.is_file():
        fail('Missing file: '+name)
    if hashlib.sha256(p.read_bytes()).hexdigest()!=expected:
        fail('Modified file: '+name+'. Restore the original package and edit a project copy.')
print('Verified',len(manifest),'files.',flush=True)
if args.mode!='setup':
    issues=['tool '+tool for tool in ['g++','ffmpeg','ffprobe'] if not shutil.which(tool)]
    modules=['numpy','cv2']+(['PIL'] if args.scene in ('mach','traffic') else [])
    issues.extend('module '+name for name in modules if not importlib.util.find_spec(name))
    if sys.version_info < (3,10):
        issues.append('Python 3.10 or later')
    if issues: fail('Missing requirements: '+', '.join(issues))
    encoders=subprocess.check_output(['ffmpeg','-hide_banner','-encoders'],text=True)
    if 'libx264 ' not in encoders or ' aac ' not in encoders:
        fail('FFmpeg must support libx264 and AAC.')
if args.mode=='check':
    print('Preflight passed. Run preview to verify the compiler and inspect framing.')
    sys.exit()
if not args.out:
    fail('Supply --out with a new or empty project folder.')
out=args.out.resolve()
if root==out or root in out.parents:
    fail('Choose a folder outside the kit.')
if out.exists() and (not out.is_dir() or any(out.iterdir())):
    fail('Choose a new or empty folder to keep earlier takes intact.')
if args.plan:
    if args.mode!='setup':
        fail('Use --plan with --mode setup so the new project can be staged from the script.')
    subprocess.run([sys.executable,root/'scripts/story.py','compile',args.plan],check=True)
out.mkdir(exist_ok=True,parents=True)
shutil.copytree(source,out,dirs_exist_ok=True)
if args.plan:
    shutil.copy2(args.plan,out/'Story.json')
    if 'visual_quality' in json.loads(args.plan.read_text(encoding='utf-8-sig')):
        shutil.copy2(args.plan.with_name('FrameDirection.jsonl'),out/'FrameDirection.jsonl')
    for filename in ('Timeline.json','Script.md'):
        shutil.copy2(args.plan.with_name(filename),out/filename)
if args.scene=='mach':
    for folder in ('data','audio'):
        shutil.copytree(root/'assets'/folder,out/'assets'/folder)
print('Project:',out,flush=True)
if args.mode=='setup':
    sys.exit()
def run(*argv):
    subprocess.run([sys.executable,*argv],cwd=out,check=True)
if args.mode=='preview':
    if args.scene=='traffic':
        run('preview.py')
        subprocess.run([str(out/'traffic.exe'),'--contacts'],cwd=out,check=True)
        print(out/'proof.jpg')
    elif args.scene=='dubai':
        run('study/test.py')
        run('study/testcoast.py')
        print(out/'study/check.jpg',out/'study/coast.jpg')
    else:
        run('shoot.py','30','40','90','103','201','224')
        run('finish.py','test')
        print(out/'type.jpg')
    sys.exit()
if args.scene=='traffic':
    run('render.py')
    run('post.py')
    run('finish.py')
    movie=out/'Traffic.mp4'
elif args.scene=='dubai':
    run('render.py')
    run('sound.py')
    run('finish.py')
    movie=out/'Burj Al Arab - Waterfront.mp4'
else:
    run('shoot.py')
    run('mix.py')
    run('finish.py')
    movie=out/'X15-Speed.mp4'
streams=json.loads(subprocess.check_output(['ffprobe','-v','error','-count_frames','-show_streams','-of','json',movie]))['streams']
v,a=streams[:2]
if not (v['codec_name']=='h264' and int(v['nb_read_frames'])==300 and v['avg_frame_rate']=='30/1'
        and a['codec_name']=='aac' and a['channels']==2 and all(abs(float(s['duration'])-10)<.01 for s in [v,a])):
    fail('Verify duration, frame count or audio before delivery.')
print('Verified 300 frames and stereo audio:',movie,flush=True)
print('Inspect the background sheet:',out/'Background.jpg')
print('SHA-256:',hashlib.sha256(movie.read_bytes()).hexdigest())
