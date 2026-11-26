"""Классификация разметок из closure.txt: от чего зависит s на замыкании (минимальный набор признаков)."""
import csv, itertools, collections
DX=[0,1,0,-1];DY=[-1,0,1,0]
cat={int(r['rep']):r for r in csv.DictReader(open('catalog2.csv'))}
exec(open('odd2/closure.py').read().split("res={}")[0].split("cat={")[0])
def closure(r):
    E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
    seen={(0,0,0,0)}; st=[(0,0,0,0)]; arr=set()
    while st:
        d,xp,yp,s=st.pop()
        for c in (0,1):
            w,tn,ns=E[s*2+c]; d2=(d+tn)&3; n=(d2,(xp+DX[d2])&1,(yp+DY[d2])&1,ns); arr.add(n)
            if n not in seen: seen.add(n); st.append(n)
    return arr
F={'t':lambda d,x,y:(x+y)&1,'xp':lambda d,x,y:x,'yp':lambda d,x,y:y,'axis':lambda d,x,y:d&1,'sign':lambda d,x,y:d>>1,
   'along':lambda d,x,y:x if d&1 else y}
def depends(arr,keys):
    T={}
    for d,x,y,s in arr:
        k=tuple(F[f](d,x,y) for f in keys)
        if T.setdefault(k,s)!=s: return False
    return True
out=collections.Counter(); ex=collections.defaultdict(list)
for l in open('odd2/closure.txt'):
    a=l.split(); r=int(a[0]); arr=closure(r)
    best=None
    for n in range(0,4):
        for keys in itertools.combinations(['t','axis','sign','along','xp','yp'],n):
            if depends(arr,keys): best=keys; break
        if best is not None: break
    key=('+'.join(best) or 'const')
    out[(key,a[1])]+=1; ex[key].append(r) if a[1]=='chaotic' else None
for (k,kind),n in sorted(out.items()): print(f'{k:20s} {kind:9s} {n}')
for k,v in ex.items(): print('chaotic', k, v[:60])
