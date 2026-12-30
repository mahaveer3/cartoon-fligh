import numpy as np,wave,subprocess,zipfile
sr=48000
def load(p):
 w=wave.open(p);assert w.getframerate()==sr
 return np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,w.getnchannels())/32768.
def write(p,x):
 with wave.open(p+'.wav','wb') as w:
  w.setparams((2,2,sr,0,'NONE',''));w.writeframes(np.int16(x*32767).tobytes())
def ix(t):return round(t*sr)
def clip(x,a,b):
 y=x[ix(a):ix(b)].copy()
 y[:240]*=np.linspace(0,1,240)[:,None];y[-480:]*=np.linspace(1,0,480)[:,None]
 return y
def place(track,y,t):
 i=ix(t);track[i:i+len(y)]+=y
def db(x):return 10*np.log10(np.mean(x*x)+1e-12)
air=load('Wind.wav')
fx=load('SourceHits.wav')
dry=load('raw.wav')
t=np.arange(len(air))[:,None]/sr
def ramp(a,b):
 u=np.clip((t-a)/(b-a),0,1);return u*u*(3-2*u)
inside=ramp(2.4,2.9)-ramp(4.13,4.63)+ramp(6.96,7.42)-ramp(8.45,8.95)
duck=ramp(.44,.65)-ramp(1.42,1.7)+ramp(2.45,2.66)-ramp(3.48,3.7)+ramp(6.14,6.38)-ramp(7.86,8.15)
def lp(x,cutoff):
 f=np.fft.rfftfreq(len(x),1/sr)
 return np.fft.irfft(np.fft.rfft(x,axis=0)/(1+(f[:,None]/cutoff)**4),axis=0)
wind=.33*(air*(1-inside)+lp(air,490)*inside*.26)*(1-.55*duck)
hits=np.zeros_like(air);voice=hits.copy()
for cue,src,vol in [(1,.5,.46),(3,2.9,.205),(6.7,6.5,.54)]:
 y=clip(fx,src-.14,src+.49)
 y*=np.clip((len(y)-np.arange(len(y))[:,None])/11000,0,1)
 y=lp(y,470 if cue==3 else 2100)
 place(hits,y*vol,cue-.14)
# Use the same 'Mach' for the first and third calls to keep the pronunciation consistent.
for cue,a,b in [(1,1.06,1.49),(3,3.06,3.54),(6.7,6.60,7.83)]:
 word=clip(dry,.66,1.026) if cue!=3 else clip(dry,2.68,3.032)
 place(voice,word*4.6,cue-.364)
 y=clip(dry,a-.01,b)
 place(voice,y*(.57/np.max(abs(y))),cue-.01)
out=wind+hits+voice
gain=.85/np.max(abs(out))
r=['<REAPER_PROJECT 0.1 "7.0" 0',' SAMPLERATE 48000 0 0']
for i,cue in enumerate([1,3,6.7]):r.append(f' MARKER {i+1} {cue} "Mach {cue}" 0 0 1 B')
with zipfile.ZipFile('Timeline.zip','w',8) as z:
 for name,y in [('Voice',voice),('Hits',hits),('Air',wind)]:
  write(name,y*gain);z.write(name+'.wav')
  r.extend([' <TRACK','  NAME '+name,'  <ITEM','   POSITION 0','   LENGTH 10','   <SOURCE WAVE','    FILE "'+name+'.wav"','   >','  >',' >'])
 open('X15.rpp','w').write('\n'.join(r+['>']))
 z.write('X15.rpp')
write('Mix',out*gain)
for a,b in [(1.7,2.3),(3.6,4.1),(5,6),(7.95,8.4)]:print(a,db(wind[ix(a):ix(b)]/1)-db(air[ix(a):ix(b)]))
for i in [1,3,6.7]:
 s=hits[ix(i)-4800:ix(i)+4800].reshape(20,-1)
 print(i,(np.argmax(np.mean(s*s,1))-10)*10,'ms')
