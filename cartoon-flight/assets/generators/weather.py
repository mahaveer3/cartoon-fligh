import cv2 as cv,numpy as np
rng=np.random.default_rng(312)
w,h=4096,2048
def noise(n,aspect=1):
 a=rng.standard_normal((n,max(4,int(2*n/aspect))),dtype=np.float32)
 return cv.resize(a,(w,h),interpolation=cv.INTER_CUBIC)
y,x=np.mgrid[0:h,0:w].astype('f')
x+=noise(10)*48+noise(32)*11+noise(75)*2.7
y+=noise(10)*40+noise(32)*11+noise(75)*2.7
def field(a):return cv.remap(a,x,y,cv.INTER_LINEAR,borderMode=cv.BORDER_WRAP)
macro=field(noise(7,1.7)*.68+noise(14)*.42+noise(32,1.5)*.32)
puffs=np.zeros((h,w),np.float32)
for n,weight in [(58,.57),(105,.45),(190,.32),(350,.22),(630,.15),(1024,.10)]:
 a=noise(n)
 puffs+=weight*np.maximum(a,noise(n))
v=macro+(.5*field(puffs)+.5*puffs)+noise(550)*.07
v=(v-v.mean())/v.std()
z=np.clip((v+.52)*.35,0,1)**.72
z=cv.GaussianBlur(z,(5,5),.85)
shade=np.zeros_like(z)
for i in [1,2,4,8,12,18,26,37,56]:
 shade=np.maximum(shade,np.roll(z,(-int(.09*i),-i),(0,1))-z-.016*i)
shade=cv.GaussianBlur(np.exp(-5*shade),(5,5),1)
wisps=field(noise(24,4)+.65*noise(64,5)+.35*noise(200,6))
cirrus=np.clip((wisps-.1)*.35,0,1)
shadow=cv.GaussianBlur(np.clip(z*3,0,1),(29,29),4)
np.uint8(255*np.stack([z,shade,shadow,cirrus],2)).tofile('cloudbank.bin')
cv.imwrite('clouds.jpg',cv.resize(np.uint8(255*z*shade),(720,360)))

