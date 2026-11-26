import sys, numpy as np
from PIL import Image
im=np.array(Image.open(sys.argv[1]))==0; ox,oy=map(int,sys.argv[3:5]); H,W=im.shape
Y,X=np.mgrid[0:H,0:W]; X=X+ox; Y=Y+oy
sx=np.where(X&1,1,-1); sy=np.where(Y&1,1,-1)
mx=2*im*sx; my=2*im*sy
def blur(a,r=7):
    k=np.exp(-np.arange(-3*r,3*r+1)**2/(2*r*r)); k/=k.sum()
    a=np.apply_along_axis(lambda v:np.convolve(v,k,'same'),0,a); return np.apply_along_axis(lambda v:np.convolve(v,k,'same'),1,a)
bx,by,bd=blur(-mx.astype(float)),blur(my.astype(float)),blur(im.astype(float))
ang=(np.arctan2(by,bx)/(2*np.pi))%1; mag=np.clip(np.hypot(bx,by)/0.15,0,1)
import colorsys
rgb=np.zeros((H,W,3))
for j in range(H):
  for i in range(W):
    rgb[j,i]=colorsys.hsv_to_rgb(ang[j,i],0.9,mag[j,i]) if bd[j,i]>0.5 else (1,1,1)
S=4; a=Image.fromarray((255*np.repeat(np.repeat(1-im[...,None].repeat(3,2),S,0),S,1)).astype(np.uint8))
b=Image.fromarray((255*np.repeat(np.repeat(rgb,S,0),S,1)).astype(np.uint8))
out=Image.new('RGB',(2*W*S+12,H*S),(255,255,255)); out.paste(a,(0,0)); out.paste(b,(W*S+12,0)); out.save(sys.argv[2])
