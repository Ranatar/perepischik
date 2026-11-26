"""Класс «шахматная доска» (s = чётность времени, closure2.txt: t). На клетке доски b = (x+y)&1 муравей в состоянии s = b⊕k.
Пробую перекраску c' = c ⊕ σ·b (σ = 0, 1) и отражение поворотов на b = 1 (μ = 0, 1): если правило перестаёт зависеть от b,
это одно-состоянийный муравей с правилом (c' → запись, поворот) на фоне c' = σ·b (шахматка при σ = 1)."""
import csv, collections
cat={int(r['rep']):r for r in csv.DictReader(open('catalog2.csv'))}
T=set()
for l in open('odd2/closure2.txt'):
    a=l.split()
    if len(a)==3 and a[0]=='chaotic' and a[1]=='t': pass
# список t-класса берём заново из closure.txt + признак
exec(open('odd2/closure2.py').read().split("out=collections.Counter()")[0])
TN='NRUL'
res=collections.Counter(); rows=[]
for l in open('odd2/closure.txt'):
    a=l.split(); r=int(a[0]); arr=closure(r)
    if not depends(arr,('t',)) or depends(arr,()): continue
    # k: состояние на клетке с b=0 (старт: (0,0), b=0, s=0 → k=0 для входа? берём из arr)
    k=None
    for d,x,y,s in arr: k=s^((x+y)&1); break
    E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
    found=None
    for sg in (0,1):
        for mu in (0,1):
            tab={}
            ok=True
            for b in (0,1):
                s=b^k
                for c in (0,1):
                    w,tn,ns=E[s*2+c]; cp=c^(sg*b); wp=w^(sg*b); tp=tn if not(mu and b) else (-tn)&3
                    key=cp; val=(wp,tp)
                    if tab.setdefault(key,val)!=val: ok=False
            if ok and found is None: found=(sg,mu,tab)
    kind=cat[r]['kind']
    if found:
        sg,mu,tab=found; name=''.join(TN[tab[c][1]] for c in (0,1)) if all(c in tab for c in (0,1)) else '?'
        wr=''.join(str(tab[c][0]) for c in (0,1)) if all(c in tab for c in (0,1)) else '?'
        res[(kind,name,wr,sg,mu)]+=1; rows.append((r,kind,name,wr,sg,mu))
    else: res[(kind,'нет',)]+=1; rows.append((r,kind,'нет'))
for k,v in sorted(res.items(),key=lambda z:-z[1]): print(v,k)
with open('odd2/chess.txt','w') as f:
    for row in rows: f.write(' '.join(map(str,row))+'\n')
print('хаос:',[row for row in rows if row[1]=='chaotic'][:40])
