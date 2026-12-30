from PIL import Image
import concurrent.futures as cf,requests,io,time
from pathlib import Path
a=Image.new('RGB',(6144,4096))
def get(pair):
 x,y=pair
 file=Path(f'{x}-{y}.jpg')
 for i in range(4):
  try:
   if not file.exists():
    data=requests.get(f'https://gibs.earthdata.nasa.gov/wmts/epsg4326/best/BlueMarble_ShadedRelief_Bathymetry/default/2004-07-01/500m/7/{y}/{x}.jpeg',timeout=8).content
    Image.open(io.BytesIO(data)).load()
    file.write_bytes(data)
   a.paste(Image.open(file),((x-81)*512,(y-17)*512));return
  except Exception:time.sleep(.25)
 print('failed',pair)
with cf.ThreadPoolExecutor(6) as pool:list(pool.map(get,[(x,y) for x in range(81,93) for y in range(17,25)]))
a.resize((768,512)).save('map.jpg')
open('terrain.rgb','wb').write(a.tobytes())
