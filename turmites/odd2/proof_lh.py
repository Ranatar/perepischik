"""Строгое доказательство манхэттенской разметки для петель и шоссе из «не доказано» closure3 — точным прогоном.
Петля: полное состояние (позиция, d, s, поле) на t и t+P совпадает -> движение периодично навсегда.
Шоссе: от t периоды — точные сдвиги на v (относительные шаги, d, s, прочитанный и записанный цвет); проверяем периоды 0..K+D+2,
где с периода K клетки периода не пересекают рамку истории до t (по проекции на v), D = max k с kv в A−A.
Тогда дальше по индукции (клетку периода m писали только периоды m−D..m−1 или она белая) — сдвиги навсегда.
Множество прибытий (d, x%2, y%2, s) за прогон полно -> проверка manh() из closure3."""
import csv, sys
DX=[0,1,0,-1];DY=[-1,0,1,0]
cat={int(r['rep']):r for r in csv.DictReader(open('../catalog2.csv'))}
src=open('closure3.py').read().replace("'catalog2.csv'","'../catalog2.csv'").replace("'odd2/","'")
exec(src.split("new=[")[0])
emp={int(l.split()[0]) for l in open('manhattan.txt')}
exact={int(l.split()[0]) for l in open('closure.txt') if 'exact_manh=1' in l}
left=sorted(r for r in emp-exact if not manh(closure(r)))
def E(r): return [((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
def run(r,T):
    T_=E(r); F={}; x=y=d=s=0; hist=[]
    for t in range(T):
        c=F.get((x,y),0); w,tn,ns=T_[s*2+c]; hist.append((x,y,d,s,c,w)); F[(x,y)]=w; d=(d+tn)&3; s=ns; x+=DX[d]; y+=DY[d]
    return hist,(x,y,d,s),F
def arrivals(hist):
    return {(h[2],h[0]&1,h[1]&1,h[3]) for h in hist[1:]}
def prove_loop(r,t0,P):
    for t in range(t0,t0+50*P+60):
        h1,st1,F1=run(r,t); h2,st2,F2=run(r,t+P)
        f1={k for k,v in F1.items() if v}; f2={k for k,v in F2.items() if v}
        if st1==st2 and f1==f2: return t,h2
    return None,None
def prove_hw(r,t0,P,vx,vy):
    for t in range(t0,t0+20*P+20):
        h,_,_=run(r,t+P); 
        x0,y0=h[t][0],h[t][1]; A=[(hh[0]-x0,hh[1]-y0) for hh in h[t:t+P]]
        old=[(hh[0]-x0,hh[1]-y0) for hh in h[:t]]
        v2=vx*vx+vy*vy; pa=min(a[0]*vx+a[1]*vy for a in A); po=max([o[0]*vx+o[1]*vy for o in old],default=-10**9)
        K=max(0,(po-pa)//v2+1)
        AA={(a[0]-b[0],a[1]-b[1]) for a in A for b in A}; D=0
        while any((k*vx,k*vy) in AA for k in range(D+1,D+40)): D+=1
        D=max(k for k in range(0,200) if (k*vx,k*vy) in AA)
        M=K+D+3; hh,_,_=run(r,t+M*P)
        ok=True
        for m in range(1,M):
            for i in range(P):
                a=hh[t+i]; b=hh[t+m*P+i]
                if (b[0]-a[0],b[1]-a[1])!=(m*vx,m*vy) or a[2:]!=b[2:]: ok=False;break
            if not ok: break
        if ok: return t,hh,(K,D,M)
    return None,None,None
res=[]
for r in left:
    c=cat[r]; k=c['kind']
    if k=='loop':
        t,h=prove_loop(r,int(c['onset']),int(c['period'])); info=''
    elif k=='highway':
        t,h,info=prove_hw(r,int(c['onset']),int(c['period']),int(c['dx']),int(c['dy']))
    else:
        res.append((r,k,'—')); continue
    if t is None: res.append((r,k,'не сошлось')); continue
    ok=manh(arrivals(h)); res.append((r,k,f"{'ДОКАЗАНО' if ok else 'разметка НЕ держится'} t={t} {info}"))
for x in res: print(*x)
print('итого доказано:',sum('ДОКАЗАНО' in x[2] for x in res),'из',len(res))
