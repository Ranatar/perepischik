import sys, math, colorsys
from PIL import Image
im=Image.open(sys.argv[1]); W,H=im.size; px=im.load(); org=tuple(map(int,sys.argv[3:5]))
B=6; S=4
out=Image.new('RGB',(2*W*S+10,H*S),(255,255,255))
big=im.convert('RGB').resize((W*S,H*S),Image.NEAREST); out.paste(big,(0,0))
fld=Image.new('RGB',(W*S,H*S),(255,255,255)); fp=fld.load()
for by in range(0,H-B+1,2):
  for bx in range(0,W-B+1,2):
    n=0;mx=my=0;dens=0
    for j in range(by,by+B):
      for i in range(bx,bx+B):
        c=1 if px[i,j]==0 else 0; X=i+org[0]; Y=j+org[1]
        sx=1 if X&1 else -1; sy=1 if Y&1 else -1
        mx+=2*c*sx; my+=2*c*sy; dens+=c; n+=1
    mx/=n;my/=n;dens/=n
    if dens<0.4: continue
    # родные координаты разметки: отражаем x
    ang=math.atan2(my,-mx); mag=min(1,math.hypot(mx,my)/0.4)
    r,g,b=colorsys.hsv_to_rgb((ang/(2*math.pi))%1,0.9,0.25+0.75*mag)
    for j in range(S*2):
      for i in range(S*2):
        X=(bx+B//2-1)*S+i; Y=(by+B//2-1)*S+j
        if X<W*S and Y<H*S: fp[X,Y]=(int(255*r),int(255*g),int(255*b))
out.paste(fld,(W*S+10,0)); out.save(sys.argv[2]); print(out.size)
