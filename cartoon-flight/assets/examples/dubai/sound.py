"""Procedural stereo location sound. All timings are seconds in the 30 fps shot."""
from pathlib import Path
import os,numpy as np,wave
os.chdir(Path(__file__).resolve().parent)
sr=48000
rng=np.random.default_rng(5262)
t=np.arange(sr*10)/sr
mix=np.zeros((len(t),2))
freq=np.fft.rfftfreq(len(t),1/sr)
def hiss(lo,hi):
 x=np.fft.rfft(rng.normal(size=len(t)))
 x*=1/(1+(freq/hi)**6)*(1-1/(1+(freq/lo)**6))
 y=np.fft.irfft(x)
 return y/y.std()
def fade(x):
 x=np.clip(x,0,1)
 return x*x*(3-2*x)
def bump(c,w):return np.exp(-((t-c)/w)**2)
def place(y,pan):
 mix[:,0]+=y*np.sqrt(1-pan)
 mix[:,1]+=y*np.sqrt(1+pan)
sea=(.20+.8*fade((3.6-t)/2.2)+.41*fade((t-7.1)/2.4))
# Asymmetric lapping waves, with fine spray over slower swells.
for side in [-1,1]:
 surge=.5+.25*np.cos(2*np.pi*(t*.37+side*.19))+.19*np.sin(2*np.pi*t*.59+side)
 rush=hiss(110,590)*.055+hiss(550,3200)*.026+hiss(2400,8200)*.007
 place(rush*sea*(.46+surge)*.55,side*.78)
 for k in range(12):
  u=t-rng.uniform(-.6,10)
  v=u.clip(0)
  splash=fade(u/.043)*np.exp(-v/rng.uniform(.105,.48))
  place(splash*sea*(.016*hiss(340,980)+.012*hiss(1600,6250)),side*.82)
# Boat rises into view and slides to the left of the microphone.
u=t-1.14
motorfreq=75-13*np.tanh(u*1.85)+.85*np.sin(36*t)+.29*np.sin(72*t)
phase=np.cumsum(motorfreq)*2*np.pi/sr
engine=.052*np.sin(phase)+.023*np.sin(phase*2.02)+.015*np.sin(phase*3.03+.42)
wash=(hiss(100,340)*.042+hiss(850,4500)*.039)*(.86+.14*np.sin(36*t))
place((engine+wash)*bump(1.16,.79),-.57*np.tanh(u*2.1))
# Small air pockets caught by the bow wave. Staggered, stereo chirps.
for _ in range(960):
 i=int(rng.uniform(.09,2.21)*sr)
 q=np.arange(920)/sr
 f=rng.uniform(350,2550)
 k=rng.uniform(.006,.035)*np.sin(2*np.pi*f*(q+6*q*q))*np.exp(-q*rng.uniform(180,460))
 k*=np.exp(-((i/sr-1.05)/.69)**2)
 mix[i:i+len(q),rng.integers(2)]+=k
# Distant gull calls rise and tail off in the coastal air.
for start,duration,lo,high,pan,volume in [(.16,.76,705,1290,-.56,.013),(.91,.45,750,1200,-.47,.007),(8.56,.83,635,1150,.52,.009),(9.31,.41,680,1070,.60,.006)]:
 q=(t-start)/duration
 k=q.clip(0,1)
 f=lo+(high-lo)*fade(k/.17)*(1-.95*fade((k-.22)/.82))+9*np.sin(t*85)+3*np.sin(t*186)
 ph=np.cumsum(f)*2*np.pi/sr
 call=(np.sin(ph)+.52*np.sin(2*ph)+.13*np.sin(3*ph))*fade(q/.075)*fade((1-q)/.58)
 place(call*volume*2.25,pan)
# Broad wind on the climb with two shorter close passes at the crown.
for side in [-1,1]:
 air=.035*hiss(43,155)+.022*hiss(150,830)+.006*hiss(900,3800)
 gust=.17+.47*bump(3.16+.13*side,.78)+.39*bump(4.86,.81)+.81*bump(7.21+.11*side,1.04)
 place(air*gust,side*.67)
for c,w,p in [(4.36,.53,.59),(5.44,.44,.84),(6.26,.54,-.57)]:
 s=(t-c)/w
 envelope=np.exp(-s*s*1.27)
 passby=.057*hiss(57,231)+.03*hiss(260,660)+.023*hiss(700,1770)*fade(1-s)
 place(passby*.67*envelope,p*np.tanh(s*2.5))
mix*=fade(t/.16)[:,None]*fade((10-t)/.54)[:,None]
mix=.66*mix/np.max(np.abs(mix))
with wave.open('Gulf.wav','wb') as f:
 f.setparams((2,2,sr,0,'NONE',''))
 f.writeframes((mix*32767).astype('<i2').tobytes())
print('stereo RMS',10*np.log10(np.mean(mix**2)))
