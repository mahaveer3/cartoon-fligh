from preview import frames,compile
import subprocess as sp,cv2, numpy as np
from art import atlas
atlas()
compile()
w=1350
p=sp.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-s','1350x2400','-r','30','-pix_fmt','rgb24','-i','-','-vf','scale=1080:1920:flags=lanczos:out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-c:v','libx264','-threads','3','-preset','veryfast','-crf','12','wide.mp4'],stdin=sp.PIPE)
it=frames(w,[300]+list(range(300)))
end=next(it)
for i,img in enumerate(it):
 if 271<=i<279:
  a=(i-270)/9
  img=cv2.addWeighted(img,1-a,end,a,0)
 p.stdin.write(img)
 if i%30==29: print(i+1,flush=True)
p.stdin.close();assert p.wait()==0

