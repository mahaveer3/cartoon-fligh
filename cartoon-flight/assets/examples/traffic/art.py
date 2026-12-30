from PIL import Image,ImageDraw,ImageFont
import os
font=os.getenv("CARTOON_FONT","C:/Windows/Fonts/ariblk.ttf")
def atlas():
 with open('art.rgb','wb') as o:
  for i,words in enumerate([["STOP"],["PLEASE"],["ALL-WAY"],["SEAT BELT","CHECKPOINT"],["See you soon!","MOTORS  /  AUTO REPAIR"],["DOWNTOWN","EXIT  24"],["STOP"]]):
   bg=["#c80620","#ffe8a7","#b00613","#f6f2ed","#fff6e9","#096856","#c80620"][i]
   im=Image.new('RGB',(512,512),bg);d=ImageDraw.Draw(im)
   for j,s in enumerate(words):
    f=ImageFont.truetype(font,62)
    w=int(f.getlength(s))+12
    line=Image.new("RGB",(w,90),bg)
    ImageDraw.Draw(line).text((w/2,40),s,font=f,anchor='mm',fill=['white','#bc2719','white','#252643','#c02c2c','white','white'][i])
    a,b=[(380,210),(462,362),(482,430),(454,185),(445,181),(440,165),(380,210)][i]
    im.paste(line.resize((a,b)),((512-a)//2,int(256-b/2+(j-.5)*211*(len(words)-1))))
   o.write(im.tobytes())
if __name__=='__main__':atlas()
