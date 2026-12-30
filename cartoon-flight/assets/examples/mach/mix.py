"""48 kHz synchronized sound design for the Mach pass. No music."""
from pathlib import Path
import os,json,wave,numpy as np
os.chdir(Path(__file__).resolve().parent)
kit=Path(__file__).resolve().parent
def load(name):
 with wave.open(str(kit/f'assets/audio/{name}.wav')) as f:
  assert f.getframerate()==48000 and f.getnchannels()==2
  return np.frombuffer(f.readframes(f.getnframes()),'<i2').reshape(-1,2)/32768.
def write(path,a):
 with wave.open(path,'wb') as f:
  f.setparams((2,2,48000,0,'NONE',''))
  f.writeframes(np.int16(np.clip(a,-.99,.99)*32767).tobytes())
rng=np.random.default_rng(15)
fs=48000
t=np.arange(10*fs)/fs
f=np.fft.rfftfreq(len(t),1/fs)
def noise(lo,hi):
 a=np.fft.rfft(rng.normal(size=len(t)))
 r=np.fft.irfft(a/(1+(f/hi)**6)*(1-1/(1+(f/lo)**6)))
 return r/r.std()
def smooth(x):
 x=np.clip(x,0,1)
 return x*x*(3-2*x)
def window(a,b,d):
 return smooth((t-a)/d)*smooth((b-t)/d)
def stereo(a,pan=0):
 return np.stack([a*np.sqrt(1-pan),a*np.sqrt(1+pan)],axis=1)
def db(a):
 return round(10*np.log10(np.mean(a*a)+1e-10),2)
voice=load('Voice')
# Preserve the engine perspective. Remove most of the old pre-hit noise.
air=load('Air')
old=load('Hits')
inside=window(2.31,4.62,.52)+window(6.98,8.96,.46)
out=1-inside*.83
engine=noise(45,141)*.038+noise(148,430)*.012
flutter=(1+.15*np.sin(t*2*np.pi*(8.7+.19*t))+.09*noise(3,17))
propulsion=engine*flutter
background=air*1.08+stereo(propulsion*(.72+.048*t)*out)
effects=0.*old
cues=json.loads(Path('scene.json').read_text())['cues']
for j,(frame,label) in enumerate(cues):
 mark=frame/30
 s=round(fs*mark)
 dt=t-mark
 u=np.maximum(0,dt)
 # Short reverse air draw, timed pressure crack, two decaying structural resonances.
 cabin=j==1
 amp=[1.04,.76,1.16][j]
 pan=[.4,-.13,-.46][j]
 rush=noise(190,1350 if cabin else 4500)*.024+noise(90,530)*.036
 pull=np.exp(-((dt+.052)/.078)**2)*smooth(-dt/.022)
 tail=np.exp(-u/.174)*smooth(u/.019)
 effects+=amp*stereo(rush*(pull+tail*.73),pan*np.tanh(dt*16))
 # First transient begins on the exact edited frame (1600 samples per frame).
 impulse=(dt>=0)*np.exp(-u/.016)
 crack=noise(330,1950 if cabin else 6600)*(.099 if cabin else .121)
 pressure=noise(70,380)*.135
 attack=(crack+pressure)*impulse
 body=np.sin(2*np.pi*((72-7*j)*u+3.3*(1-np.exp(-u*56))))*.278*np.exp(-u*11)
 ring=.130*np.sin(2*np.pi*((190-j*18)*u+1.7*(1-np.exp(-u*84))))*np.exp(-u*20)
 boom=(body+ring)*smooth(u/.001)
 slap=(attack+boom)
 effects+=amp*(stereo(slap)+.27*stereo(np.roll(slap,round(.035*fs)),pan))
 effects+=old*window(mark-.01,mark+.49,.01)[:,None]*.68
 # Thin close mechanical rattle after impact with a low-passed cockpit return.
 effects+=stereo((dt>0)*np.exp(-u/.14)*noise(158,780)*.048*(.6+.4*np.cos(2*np.pi*28*u)),pan*.56)
 background*=1-.41*window(mark-.17,mark+.28,.112)[:,None]
 # Engine wash recovers with the camera.
 recovery=window(mark+.05,mark+.80,.23)
 background+=stereo(recovery*noise(125,1500)*.033*out,-pan)
mix=background+effects+voice
mix*=window(-.003,10,.024)[:,None]
# Soft peak control and a little headroom for lossy encoding.
mix=.944*np.tanh(1.19*mix)
write('sound.wav',mix)
write('impacts.wav',effects)
for i,_ in cues:
 a=i*1600
 print(i,'impact dBFS',db(effects[a:a+3200]),'pre',db(effects[a-3200:a]),'mix peak',abs(mix[a:a+6400]).max())
print('mix',db(mix),'peak',abs(mix).max())


