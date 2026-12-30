from checkcuts import *
import csv,collections,html
from PIL import Image,ImageDraw,ImageFont
exclude=set('1.7 1.9 1.16 1.19 2.5 2.8 2.9 2.18 3.0 3.11 3.15 4.2 4.7 5.2 5.15 5.16 5.17 6.8 6.11 7.0 7.10 7.20 8.2 8.11 8.17 8.21 8.25 9.6 9.17 9.18 10.0 10.4 10.5 10.21 10.22 10.23 11.9 11.15 12.9 12.17 12.18 13.0 13.5 13.12 13.14 14.10 14.12 14.13 14.18 14.19 14.21 14.24 14.26 15.0 15.2 15.3 15.12 15.24 16.2 16.11 16.13 17.2 17.3 18.4 18.6 18.13 18.22 19.10 20.0 20.4 20.5 20.8 20.14 20.15 20.16 21.8 21.13 22.8 22.22 23.14 24.11 24.15 24.24 25.0 25.7 25.8 25.9 25.14 26.3 26.7 26.11 27.3 27.5 28.4 28.10 29.3'.split())
review=set('1.4 1.21 2.25 3.14 4.11 4.16 7.12 9.0 10.1 12.6 13.1 13.3 13.9 14.7 14.15 14.16 14.17 14.20 15.6 15.7 15.8 16.10 17.0 17.1 17.6 19.14 20.10 21.5 24.0 24.5 24.19 24.22 25.15 26.0 27.7 28.1 28.9 28.13 29.1'.split())
promote=set('2.20 3.5 4.12 5.13 10.16 12.15 12.16 13.22 14.11 15.4 19.5 21.15 24.17 25.13 26.2 27.4 29.8'.split())
G=Path('Shot changes');G.mkdir(exist_ok=True)
titles=Path('Analysis/titles.txt').read_text().splitlines()
font=ImageFont.truetype('C:/Windows/Fonts/segoeuib.ttf',16)
rows=[];cards=[];options=[]
for m in M:
 n=m['n'];id=m['id'];title=titles[n-1]
 group=[]
 for k,(i,j,t,u) in enumerate(events(n)):
  key=f'{n}.{k}'
  if key in exclude:continue
  if key in promote:u=0
  if key in review:u=1
  if t=='C':frames=[i,j,min(j+5,m['count']-1)]
  else:frames=[max(i-3,0),(i+j)//2,min(j+3,m['count']-1)]
  group.append((frames,t,bool(u)))
 folder=G/id;folder.mkdir(exist_ok=True)
 cap=cv2.VideoCapture('Small copies/'+id+'.mp4')
 wanted={i for f,*_ in group for i in f}
 pics={}
 for i in range(max(wanted)+1):
  assert cap.grab()
  if i in wanted:pics[i]=Image.fromarray(cv2.resize(cap.retrieve()[1],(216,384),interpolation=cv2.INTER_AREA)[:,:,::-1])
 cap.release()
 for no,(f,t,u) in enumerate(group,1):
  mid=f[1];sec=m['t'][mid];stamp=f'{int(sec//60):02}:{sec%60:06.3f}'
  tag='Review' if u else ('Cut' if t=='C' else 'Fade')
  kind='Hard cut' if t=='C' else 'Fade / dissolve'
  name=('Possible '+kind.lower() if u else kind)
  color={'Review':'#ffcb81','Cut':'#7ddcff','Fade':'#b1f288'}[tag]
  path=f'{id}/{no:02}_F{mid:04}.jpg'
  tile=Image.new('RGB',(660,458),'#111619');d=ImageDraw.Draw(tile)
  d.text((4,4),f'{n:02}.{no:02}    {stamp}    {name}',font=font,fill=color)
  d.text((655,4),id,font=font,fill='#d1d9de',anchor='ra')
  for x,idx,label in zip([0,222,444],f,['Before','Cut frame' if t=='C' else 'Middle','After']):
   tile.paste(pics[idx],(x,35));d.text((x+4,425),f'{label}    F{idx:04}',font=font,fill='#eeeef0')
  tile.save(G/path,quality=91)
  rows.append([n,title,id,no,tag,name,stamp,sec,*f,path])
  cards.append(f'<article data-v="{n}" data-t="{tag}"><a href="{path}"><img width="660" height="458" loading="lazy" src="{path}" alt="{id} {name} {stamp}"></a><div>{n:02} · {html.escape(title)} <a href="../Small%20copies/{id}.mp4#t={max(0,sec-1):.3f},{sec+1:.3f}">Play ±1s</a></div></article>')
 options.append(f'<option value="{n}">{n:02} · {html.escape(title)}</option>')
 print(n,len(group),flush=True)
with (G/'Transitions.csv').open('w',encoding='utf-8-sig',newline='') as file:
 w=csv.writer(file);w.writerow(['Video no','Title','ID','Event','Category','Visual classification','Time mm:ss.sss','Seconds','Before frame','Cut or midpoint frame','After frame','Picture']);w.writerows(rows)
counts=collections.Counter(r[4] for r in rows);print(counts)
page="""<!doctype html><html lang=en><meta charset=utf-8><meta name=viewport content="width=device-width, initial-scale=1"><title>Shot changes • 29 references</title>
<style>body{background:#101416;color:#f0f4f7;font:16px/1.5 Segoe UI, sans-serif;margin:2% auto;width:96%;max-width:1500px}h1{font-size:clamp(34px,5vw,60px);margin:0}p{max-width:90ch;color:#c7d1d5}nav{display:flex;gap:12px;align-items:center;flex-wrap:wrap;position:sticky;top:0;background:#101416;padding:16px 0;border-bottom:1px solid #394146}select{max-width:100%;padding:10px;background:#242d32;color:white;border:1px solid #647580;border-radius:6px;font-size:16px}a{color:#c1f782}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,545px),1fr));gap:24px;margin:18px 0}article{background:#161d21;padding:10px;border-radius:8px}img{display:block;width:100%;height:auto}article div{padding:7px;font-size:14px}article div a{float:right}b{color:#ffd68c}</style>
<h1>Shot changes</h1><p>29 videos · 50,899 frames · <a href="Transitions.csv">Download frame list</a></p>
<p>Blue marks hard cuts. The center picture is the first incoming frame, with the preceding frame on the left and five frames of follow-through on the right. Green marks fades, including cross-dissolves. The center is an estimated midpoint, flanked by context frames. Amber marks possible edits that could be camera motion, lighting, occlusion or effects.</p>
<p>Frame numbers start at zero. Times use the source video timestamps. The scan ignored the lower-middle caption strip. Pictures retain the original text and come from the small copies. Click a strip to enlarge it. The scan can miss subtle edits or mistake movement for a transition.</p>
<nav><select aria-label="Video" id="vid"><option value="">All 29 videos</option>"""+''.join(options)+"""</select><select id="kind" aria-label="Type"><option value="">All changes and review items</option>"""+''.join(f'<option value="{k}">{name} ({counts[k]})</option>' for k,name in [('Cut','Hard cuts'),('Fade','Fades and dissolves'),('Review','Review separately')])+"""</select><b id="total"></b></nav><main>"""+''.join(cards)+"""</main><script>const v=document.querySelector('#vid'),t=document.querySelector('#kind');function refresh(){let n=0;for(const a of document.querySelectorAll('article')){a.hidden=!!((v.value&&v.value!==a.dataset.v)||(t.value&&t.value!==a.dataset.t));if(!a.hidden)n++}document.querySelector('#total').textContent=n+' shown';window.scrollTo(0,0)}v.onchange=t.onchange=refresh;refresh()</script></html>"""
(G/'Gallery.html').write_text(page,encoding='utf8')
