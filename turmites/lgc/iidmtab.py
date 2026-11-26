"""Таблица для iidm2: по (x mod 2, y mod 2) — список (направление входа, частота, цвет после входа = w(s)); цвет зависит только от s."""
import sys
r=int(sys.argv[1]); T=int(sys.argv[2])
DX=[0,1,0,-1];DY=[-1,0,1,0]
E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
assert E[0][0]==E[1][0] and E[2][0]==E[3][0], 'запись зависит от цвета'
g=set(); x=y=d=s=0; cnt={}; st={}
for t in range(T):
    if t: k=(x&1,y&1,d); cnt[k]=cnt.get(k,0)+1; st.setdefault(k,set()).add(s)
    c=1 if (x,y) in g else 0; w,tn,ns=E[s*2+c]
    if w: g.add((x,y))
    else: g.discard((x,y))
    d=(d+tn)&3; s=ns; x+=DX[d]; y+=DY[d]
# стартовые (x,y,d,s) из замыкания: берём наблюдённые
print(len(cnt))
for k in sorted(cnt):
    assert len(st[k])==1
    sv=st[k].pop(); print(k[0],k[1],k[2],cnt[k],E[sv*2][0],sv)
