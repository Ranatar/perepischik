"""Замыкание с памятью разворота: состояние (d, x mod 2, y mod 2, s, цвет текущей клетки если известен, цвет, записанный в предыдущей клетке).
Цвет известен только при развороте (возврат в только что покинутую клетку) и на старте (белое). Остальное — оба цвета (надёжная оценка сверху).
Если разметка держится на таком замыкании — доказано для хода с белого поля."""
import csv, collections
DX=[0,1,0,-1];DY=[-1,0,1,0]
cat={int(r['rep']):r for r in csv.DictReader(open('catalog2.csv'))}
emp={int(l.split()[0]) for l in open('odd2/manhattan.txt')}
exact={int(l.split()[0]) for l in open('odd2/closure.txt') if 'exact_manh=1' in l}
def closure(r):
    E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
    st0=(0,0,0,0,0,0); seen={st0}; stack=[st0]; arr=set()
    while stack:
        d,xp,yp,s,f,wp=stack.pop()
        for c in ((f,) if f is not None else (0,1)):
            w,tn,ns=E[s*2+c]; d2=(d+tn)&3; n=(d2,(xp+DX[d2])&1,(yp+DY[d2])&1,ns, wp if tn==2 else None, w)
            arr.add(n[:4])
            if n not in seen: seen.add(n); stack.append(n)
    return arr
def manh(arr):
    T={}
    for d,xp,yp,s in arr:
        k=(0,xp,DX[d]) if DX[d] else (1,yp,DY[d])
        if T.setdefault(k,s)!=s: return False
    return len({a[3] for a in arr})==2
new=[r for r in emp-exact if manh(closure(r))]
print('эмпирических без точного:',len(emp-exact),' доказано с памятью разворота:',len(new))
print('виды:',collections.Counter(cat[r]['kind'] for r in new))
print('хаос:',[r for r in new if cat[r]['kind']=='chaotic'])
print('не доказано:',sorted((r,cat[r]['kind']) for r in emp-exact if r not in new)[:40])
