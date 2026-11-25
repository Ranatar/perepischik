# проверка формул рёбер §13 на выводе synth (… - 0): stdin = вывод, argv: n m (m=1 — чередующийся источник)
import sys
n=int(sys.argv[1]); m=int(sys.argv[2]) if len(sys.argv)>2 else 0
def typ(Y): return 6 if Y%5==2 else 4
y={10:n}; ty={10: 6 if m else 4}
for e in range(11,60):
    p=y[e-1]; y[e]= 3*p+2 if ty[e-1]==6 else (5*p)//2; ty[e]=typ(y[e])
blocks=[]; cur=None
for line in sys.stdin:
    if line.startswith('EPOCH'):
        cur={'entry':int(line.split('entry=')[1])}; blocks.append(cur)
    elif cur is not None and line.startswith(' '):
        f=line.split(); cur[int(f[0])]=(int(f[2]),int(f[4]),int(f[6]),int(f[8]))
ok=bad=0
for B in blocks:
    en=B['entry']; top=en-1
    for e,v in B.items():
        if e=='entry' or e<11: continue
        L,c,a,b=v
        if e<top:
            Lin=y[e]; per=12*Lin+8 if ty[e]==4 else 16*Lin+24
            units=B[e+1][1]
            pred=units*per; what='норм'
        elif e==top: pred=10*y[e]+6 if ty[e]==4 else 14*y[e]+22; what='верх ×%d Y=%d (Y%%2=%d)'%(ty[e],y[e],y[e]%2)
        elif e==en: pred=2*((y[en]+1)-(y[top]+1)//4)-1; what='вход'
        else:
            k=e-en; pred=2*((y[en]+1)//4**k-(y[top]+1)//4**(k+1)); what='хвост'
        if pred==L: ok+=1
        else:
            bad+=1; print('эпоха entry=%d ребро %d %s: факт %d, формула %d (c=%d a=%d b=%d)'%(en,e,what,L,pred,c,a,b))
print('n=%d m=%d: рёбер сошлось %d, нет %d, эпох %d'%(n,m,ok,bad,len(blocks)))
