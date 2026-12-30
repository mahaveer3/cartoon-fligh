import numpy as np,subprocess as sp,wave,os
os.chdir('output/jet')
sr=44100
t=np.arange(sr*27)/sr
rng=np.random.default_rng(77)
def noise(width):
 x=rng.normal(size=len(t)).cumsum()
 return (x-np.roll(x,width))/np.sqrt(width)
def env(x):return np.clip(x,0,1)
rise=env((t-18)/3)
mix=(noise(210)*.022+noise(11)*.006+np.sin(np.cumsum(2*np.pi*(139+rise*96+5*np.sin(2*t))/sr))*.015)*np.interp(t,[0,.5,7,8,11,12,15,18,21,22,24,27],[.8,1.5,1,.48,.48,1,.7,1,2.1,1.6,.49,.3])
for at in [.46,11.8]:
 x=np.maximum(t-at,0)
 mix+=(noise(220)*.13*np.exp(-14*x)+.047*np.sin(x*4800-x*x*3200)*np.exp(-6*x))*(t>=at)
for at in [4.38,5.55,6.85]:
 mix+=noise(19)*.07*np.exp(-((t-at)/.081)**2)
mix+=noise(2)*.044*env((t-7.16)*50)*env((7.88-t)*5)
for i,(start,dur) in enumerate([(0.06,2.75),(3,1.96),(5,1),(6.09,1.59),(8,2.94),(11,3.97),(15.18,3.29),(19,2.86),(22.53,3.79)]):
 def read(speed):
  return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',f'{i}.wav','-af',f'atempo={speed}','-ar',str(sr),'-ac','1','-f','f32le','-']),np.float32)
 a=read(1)
 a=read(max(.76,len(a)/sr/dur))
 k=round(start*sr)
 mix[k:k+len(a)]+=a*.77/np.max(np.abs(a))
mix*=env(t*16)*env((27-t)*4)
with wave.open('mix.wav','wb') as f:
 f.setparams((1,2,sr,0,'NONE','none'));f.writeframes((np.clip(mix,-.97,.97)*32767).astype('<i2').tobytes())
