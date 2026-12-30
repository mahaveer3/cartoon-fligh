"""Per-frame direction records and objective image diagnostics."""
import csv
import json
from pathlib import Path

DETAILS = {
    'subject': 'silhouette gaze pose expression',
    'composition': 'framing focus edges readability',
    'environment': 'near_detail mid_detail horizon parallax variation',
    'materials': 'texture scale roughness reflection',
    'lighting': 'key fill cast_shadow contact_shadow highlight',
    'motion': 'camera_easing inertia interaction secondary_motion continuity',
    'finish': 'color atmosphere blur captions'
}

EXTRA = {'art_direction':'cast_and_wardrobe body_shading sharpness grade realism density camera_travel reference_targets'}
def template():
    return {group:dict.fromkeys(fields.split(),'') for group,fields in {**DETAILS,**EXTRA}.items()}

def directions(plan,shot):
    base=plan.get('visual_quality',{})
    overrides=shot.get('visual_quality',{})
    values={}
    for group,fields in ({**DETAILS,**EXTRA} if plan.get("schema_version",1)>=3 else DETAILS).items():
        values[group]={**base.get(group,{}),**overrides.get(group,{})}
        for key in fields.split():
            value=values[group].get(key)
            if not isinstance(value,str) or value.strip().lower() in ('','todo','tbd','n/a','none','-'):
                raise ValueError(f"Complete visual_quality.{group}.{key} for {shot['beat']}")
    return values

def export(plan,shots,folder):
    path=folder/'FrameDirection.jsonl'
    with path.open('w',encoding='utf8') as output:
        for index,shot in enumerate(shots):
            details=directions(plan,shot)
            first,last=shot['start_frame'],shot['end_exclusive']
            context={key:shot[key] for key in ('action','camera','foreground','middle','distance','materials','light','contact','test')}
            for frame in range(first,last):
                record=dict(frame=frame,seconds=frame/plan['fps'],beat=index+1,
                            progress=(frame-first)/max(1,last-first-1),visual_quality=details,**context)
                output.write(json.dumps(record,ensure_ascii=False)+'\n')

class Inspector:
    def __init__(self,movie,shots):
        self.path=Path(movie).parent/(Path(movie).stem+' - frame audit')
        self.path.mkdir(exist_ok=True)
        self.shots=shots
        self.rows=[]
        self.batch=[]
        self.prev=None
        self.beat=0

    def inspect(self,index,image):
        import cv2
        import numpy as np
        while self.beat+1<len(self.shots) and index>=self.shots[self.beat]['end_exclusive']:
            self.beat+=1
        h,w=image.shape[:2]
        size=min(256/w,256/h)
        thumb=cv2.resize(image,(max(1,round(w*size)),max(1,round(h*size))),interpolation=cv2.INTER_AREA)
        gray=cv2.cvtColor(thumb,cv2.COLOR_BGR2GRAY)
        delta=0 if self.prev is None else cv2.absdiff(gray,self.prev).mean()
        flags=[]
        if gray.std()<4:flags.append('low contrast')
        if index and delta<.08:flags.append('possible hold')
        if delta>46:flags.append('abrupt change')
        dark=(gray<=4).mean()
        bright=(gray>=251).mean()
        if dark>.15 or bright>.15:flags.append('clipping')
        edges=cv2.Canny(gray,45,110)>0
        border=max(1,gray.shape[1]//10)
        self.rows.append([index,self.beat+1,gray.mean(),gray.std(),dark,bright,delta,edges.mean(),
                          edges[:,:border].mean(),edges[:,-border:].mean(),cv2.Laplacian(gray,cv2.CV_32F).var(),' | '.join(flags)])
        self.prev=gray
        tile=cv2.copyMakeBorder(thumb,22,0,0,0,cv2.BORDER_CONSTANT,value=(23,19,14))
        cv2.putText(tile,str(index),(4,16),0,.45,(67,173,255) if flags else (245,245,245),1,cv2.LINE_AA)
        self.batch.append(tile)
        if len(self.batch)==25:self.flush()

    def flush(self):
        import numpy as np
        import cv2
        if not self.batch:return
        first=len(self.rows)-len(self.batch)
        while len(self.batch)%5:self.batch.append(np.zeros_like(self.batch[0]))
        sheet=np.vstack([np.hstack(self.batch[i:i+5]) for i in range(0,len(self.batch),5)])
        if not cv2.imwrite(str(self.path/f'{first:06d}.jpg'),sheet):raise OSError('Frame sheet write failed')
        self.batch.clear()

    def finish(self):
        self.flush()
        with (self.path/'frames.csv').open('w',newline='') as file:
            writer=csv.writer(file)
            writer.writerow('frame beat luma contrast shadow_clip highlight_clip change detail left_detail right_detail sharpness flags'.split())
            writer.writerows(self.rows)
        print('Frames audited:',len(self.rows),'Flagged for inspection:',sum(bool(row[-1]) for row in self.rows))

