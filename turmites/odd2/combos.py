"""Какие (d, x mod 2, y mod 2, s, c) встречаются за T шагов; сравнение с замыканием по разрешённым."""
import sys
r=int(sys.argv[1]); T=int(sys.argv[2])
DX=[0,1,0,-1];DY=[-1,0,1,0]
E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
g=set(); x=y=d=s=0; seen={}
for t in range(T):
    c=1 if (x,y) in g else 0
    k=(d,x&1,y&1,s,c); seen[k]=seen.get(k,0)+1
    w,tn,ns=E[s*2+c]
    if w: g.add((x,y))
    else: g.discard((x,y))
    d=(d+tn)&3; s=ns; x+=DX[d]; y+=DY[d]
states=sorted({k[:4] for k in seen})
print(r,'состояний (d,xp,yp,s):',len(states))
for st in states:
    a=seen.get(st+(0,),0); b=seen.get(st+(1,),0)
    print('  ',st,'белое',a,'чёрное',b, '<-- НЕТ' if a==0 or b==0 else '')
