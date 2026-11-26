# 24-е: цена клетки зоны в шагах муравья на одну букву c её правого ребра — аффинна ли по L?
import sys
Y={3:2,4:5}
for k in range(5,60): y=Y[k-1]; Y[k]=3*y+2 if y%5==2 else 5*y//2
typ=lambda L: 6 if L%5==2 else 4
rows=[]
for line in open(sys.argv[1]):
    E=int(line.split()[0][2:]); d={}
    for tok in line.split('|')[1].split():
        x,v=tok.split(':'); c,n,cc=map(int,v.split('/')); d[int(x)]=(c,n,cc)
    for x in range(7,E+5):
        c,n,_=d[x]; cr=d[x+1][2]; L=Y[x-7] if x>=10 else None
        t=typ(L) if x>=11 else (4 if x==10 else None); t2=typ(Y[x-6]) if x>=10 else None
        rows.append((E,x,L,t,t2,c,cr, c/cr if cr else None, d[x][1]))
for r in rows: print(*r)
