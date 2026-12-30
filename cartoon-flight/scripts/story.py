"""Plan, time and inspect a film with the AI using the kit. Python 3.10+."""
import visual_quality as quality
import argparse
import json
import math
from pathlib import Path

FIELDS = ('action','camera','foreground','middle','distance','materials','light',
          'contact','sound','test')
BEATS = [
    ('Trouble','Start mid-action. Make the immediate problem readable in silhouette.'),
    ('Escalation','Show the first consequence through a change of force or scale.'),
    ('Worse','Close the escape route. Let the viewer see what changed.'),
    ('Somehow','Reveal a contradiction. Briefly hold a stable landmark.'),
    ('You see','Show the hidden cause in close-up before explaining it.'),
    ('Payoff','End on one visual joke or a clear visual resolution. Hold for recognition.')
]
def write(path,obj):
    path.write_text(json.dumps(obj,indent=2,ensure_ascii=False)+'\n',encoding='utf8')

def create(topic,seconds,fps,out):
    if not topic.strip() or not math.isfinite(seconds) or fps<=0 or seconds*fps<1:
        raise ValueError('Supply a topic, positive fps and at least one frame.')
    count=round(seconds*fps)
    indices=[0,1,2,3,4,5] if seconds>=18 else [0,1,3,4,5] if seconds>=9 else [0,4,5] if seconds>=4 else [0]
    indices=indices[:count]
    shots=[]
    for i in indices:
        name,cue=BEATS[i]
        shots.append(dict(beat=name,direction=cue,words='',caption='',weight=1,
                          **{field:'' for field in FIELDS}))
    import secrets
    suggested=secrets.SystemRandom().sample([1,2,12,14,15,26,27,28,29,30,49,51,53,54,55,56,65,71,76,77,78,83,84,86,87,88,89,95,98,99,103,104,105,107,109,110,112,115,116],5)
    plan=dict(schema_version=3,cast_suggestions=suggested,topic=topic,frames=count,fps=fps,word_target=round(seconds*2.55),
              benchmark='Take 11',visual_quality=quality.template(),shots=shots)
    out.mkdir(parents=True,exist_ok=True)
    target=out/'Story.json'
    if target.exists():
        raise ValueError(f'Existing plan at {target}. Edit it or choose a new directory.')
    write(target,plan)
    return target

def read(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))

def compile_plan(path):
    plan=read(path)
    if plan.get('schema_version',1)>=2 and not plan.get('visual_quality'):
        raise ValueError('Missing visual_quality. Restore the direction fields from a new story.')
    shots=plan['shots']
    frames,fps=plan['frames'],plan['fps']
    if not shots or type(frames)!=int or frames<len(shots) or fps<=0 or not math.isfinite(fps):
        raise ValueError('Check shot count, frame count and fps.')
    weights=[]
    for i,s in enumerate(shots,1):
        missing=[k for k in (*FIELDS,'beat') if not isinstance(s.get(k),str) or not s[k].strip()]
        if missing:
            raise ValueError(f'Shot {i} needs '+', '.join(missing))
        if 'visual_quality' in plan:
            quality.directions(plan,s)
        weight=float(s.get('weight',1))
        if not math.isfinite(weight) or weight<=0:
            raise ValueError('Weights must be finite and positive.')
        weights.append(weight)
    script=[f"# {plan['topic']}",'',f"{frames} frames at {fps} fps | Take 11 benchmark",'']
    timed=[]
    start=0
    for i,s in enumerate(shots):
        end=i+1+round((frames-len(shots))*sum(weights[:i+1])/sum(weights))
        seconds=(end-start)/fps
        words=s.get('words','').strip()
        if len(words.split())>max(3,seconds*3.4):
            print('Check speaking pace in shot',i+1)
        timed.append(dict(s,start_frame=start,end_exclusive=end,review_frame=(start+end-1)//2))
        script.extend([f"## {s['beat']} | {start/fps:.2f}–{end/fps:.2f} s | frames {start}–{end-1}",'',words,''])
        for k in ('caption',*FIELDS):
            if s.get(k):script.append(f"- **{k.title()}** — {s[k]}")
        script.append('')
        start=end
    if 'visual_quality' in plan:
        quality.export(plan,timed,path.parent)
    write(path.with_name('Timeline.json'),dict(plan,shots=timed))
    path.with_name('Script.md').write_text('\n'.join(script),encoding='utf8')
    print('Compiled',len(shots),'beats into',frames,'frames.')
    return timed

def review(path,movie):
    import cv2
    import numpy as np
    shots=compile_plan(path)
    plan=read(path)
    cap=cv2.VideoCapture(str(movie))
    if not cap.isOpened():raise ValueError(f'Cannot open {movie}')
    if abs(cap.get(cv2.CAP_PROP_FPS)-plan['fps'])>.01:
        raise ValueError('Movie frame rate differs from the plan.')
    wanted={k for s in shots for k in (s['start_frame'],s['review_frame'],s['end_exclusive']-1)}
    inspector=quality.Inspector(movie,shots)
    images={}
    index=0
    while True:
        ok,image=cap.read()
        if not ok:break
        inspector.inspect(index,image)
        if index in wanted:
            h,w=image.shape[:2]
            scale=min(480/w,480/h)
            small=cv2.resize(image,(round(w*scale),round(h*scale)),interpolation=cv2.INTER_AREA)
            label=np.full((30,small.shape[1],3),26,np.uint8)
            cv2.putText(label,f'Frame {index}',(6,21),0,.53,(240,240,240),1,cv2.LINE_AA)
            images[index]=np.vstack([label,small])
        index+=1
    cap.release()
    if index!=plan['frames']:raise ValueError(f"Decoded {index} frames, expected {plan['frames']}")
    inspector.finish()
    rows=[np.hstack([images[k] for k in (s['start_frame'],s['review_frame'],s['end_exclusive']-1)]) for s in shots]
    sheet=movie.with_name(movie.stem+' - visual review.jpg')
    if not cv2.imwrite(str(sheet),np.vstack(rows)):raise ValueError(f'Cannot save {sheet}')
    print('Inspect each row against Script.md and the Take 11 benchmark.',sheet)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    sub=parser.add_subparsers(dest='command',required=True)
    new=sub.add_parser('new')
    new.add_argument('topic')
    new.add_argument('--seconds',type=float,default=10)
    new.add_argument('--fps',type=float,default=30)
    new.add_argument('--out',type=Path,required=True)
    for mode in ('compile','review'):
        cmd=sub.add_parser(mode)
        cmd.add_argument('plan',type=Path)
        if mode=='review':cmd.add_argument('movie',type=Path)
    args=parser.parse_args()
    try:
        if args.command=='new':print(create(args.topic,args.seconds,args.fps,args.out))
        elif args.command=='compile':compile_plan(args.plan)
        else:review(args.plan,args.movie)
    except (ValueError,OSError,TypeError,KeyError) as error:
        parser.error(str(error))

