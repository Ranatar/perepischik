"""Цвет клетки — функция последнего входа (d,xp,yp,s) или последнего выхода (d)? Проверка на всех посещённых клетках."""
import sys, collections
r=int(sys.argv[1]); T=int(sys.argv[2])
DX=[0,1,0,-1];DY=[-1,0,1,0]
E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
g={}; x=y=d=s=0; LIN={}; LOUT={}
for t in range(T):
    c=g.get((x,y),0); LIN[(x,y)]=(d,x&1,y&1,s,c)
    w,tn,ns=E[s*2+c]; g[(x,y)]=w; d2=(d+tn)&3; LOUT[(x,y)]=(d2,x&1,y&1,s,c)
    d=d2; s=ns; x+=DX[d]; y+=DY[d]
for name,L,f in (('вход (d,xp,yp,s)',LIN,lambda k:k[:4]),('вход + цвет до',LIN,lambda k:k),('выход (d2,xp,yp)',LOUT,lambda k:k[:3]),('выход (d2,xp,yp,s)',LOUT,lambda k:k[:4])):
    tab=collections.defaultdict(collections.Counter)
    for p,k in L.items(): tab[f(k)][g[p]]+=1
    bad=sum(min(v.values()) for v in tab.values() if len(v)>1)
    print(r,name,': ключей',len(tab),' смешанных',sum(1 for v in tab.values() if len(v)>1),' клеток против правила',bad)
