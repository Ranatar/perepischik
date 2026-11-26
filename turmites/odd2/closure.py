"""Точное условие «состояние лишнее»: замыкание старта в (d, x mod 2, y mod 2, s) при обоих цветах.
Если на замыкании s — функция (ось, чётность вдоль хода, знак), состояние диктует разметка при ЛЮБОМ поле (доказательство,
а не наблюдение). python3 odd2/closure.py -> odd2/closure.txt; сверка с odd2/manhattan.txt (эмпирика 2·10^4 шагов)."""
import csv
DX=[0,1,0,-1];DY=[-1,0,1,0]
cat={int(r['rep']):r for r in csv.DictReader(open('catalog2.csv'))}
emp={int(l.split()[0]) for l in open('odd2/manhattan.txt')}
def closure(r):
    E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
    start=(0,0,0,0)  # d, xp, yp, s — перед первым чтением, клетка (0,0)
    seen={start}; st=[start]; arr=set()
    while st:
        d,xp,yp,s=st.pop()
        for c in (0,1):
            w,tn,ns=E[s*2+c]; d2=(d+tn)&3; x2=(xp+DX[d2])&1; y2=(yp+DY[d2])&1
            n=(d2,x2,y2,ns)
            arr.add(n)
            if n not in seen: seen.add(n); st.append(n)
    return seen,arr
res={}
for r in cat:
    seen,arr=closure(r)
    T={}; ok=True
    for d,xp,yp,s in arr:
        k=(0,xp,DX[d]) if DX[d] else (1,yp,DY[d])
        if T.setdefault(k,s)!=s: ok=False; break
    both=len({a[3] for a in arr})==2
    T2={}; ok2=True
    for d,xp,yp,s in arr:
        if T2.setdefault((d,xp,yp),s)!=s: ok2=False; break
    res[r]=(ok and both, ok2 and both, len(seen))
A={r for r in res if res[r][0]}; B={r for r in res if res[r][1]}
print('классов', len(cat), '| точный манхэттен (ось,чётность,знак):', len(A), '| s = f(d, x mod 2, y mod 2):', len(B), '| эмпирика:', len(emp))
print('эмпирика и точный:', len(A&emp), ' только эмпирика:', len(emp-A), ' только точный:', len(A-emp))
import collections
print('виды «только эмпирика»:', collections.Counter(cat[r]['kind'] for r in emp-A).most_common())
print('виды точных:', collections.Counter(cat[r]['kind'] for r in A).most_common())
with open('odd2/closure.txt','w') as f:
    for r in sorted(B): f.write(f"{r} {cat[r]['kind']} exact_manh={int(r in A)} emp={int(r in emp)} closure={res[r][2]}\n")
print('8827' , res.get(8827), '16234', res.get(16234))
