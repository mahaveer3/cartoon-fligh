from preview import frames
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
import json,cv2
from preview import compile
Path('poses').mkdir(exist_ok=True)
compile()
caps=[(2, 20, 'He spotted'), (20, 35, 'a woman'), (35, 59, 'on a bike.'), (66, 85, 'One bump,'), (85, 105, 'and she landed'), (105, 133, 'in his lap.'), (138, 156, 'An oncoming'), (156, 184, 'bus driver'), (185, 197, 'saw the'), (197, 217, 'whole thing.'), (229, 243, 'He missed'), (243, 260, 'the whistle.'), (264, 298, 'Not the cop.')]
out=Path('stills');out.mkdir(exist_ok=True)
for i,p in enumerate(frames(432,range(json.loads(Path('Timeline.json').read_text())['frames']))):
 im=Image.fromarray(p)
 for lo,hi,text in caps:
  if lo<=i<hi:
   font=ImageFont.truetype('C:/Windows/Fonts/ariblk.ttf',[25,30,29,28][min(i-lo,3)])
   ImageDraw.Draw(im).text((216,68 if 138<=i<180 else 644),text,anchor='mm',font=font,fill='#ffda66' if lo in [35,66,105,156,264] else 'white',stroke_width=4,stroke_fill='#120f19')
 im.save(out/f'{i:06}.jpg',quality=96,subsampling=0)
 if i%50==49:print(i+1,flush=True)
