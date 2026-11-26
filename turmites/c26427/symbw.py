# 24-е: symb.py с весом — шаги муравья несутся как аффинная величина по j (Y = P·j + r); при прокрутке цикла
# вес цикла обязан быть постоянным, добавляется kk·вес. Проверка: цена клетки зоны = формула §17 при всех j ≥ J.
import sys
src=open("symb.py").read().rsplit("if __name__",1)[0]
src=src.replace("exec(open('xcheck.py').read().split(\"if __name__\")[0])",
                "exec(open('xcheck.py').read().split(\"if __name__\")[0].replace(\"['./orq']\",\"['./orqw']\"))")
src=src.replace("side,ns,nc=trans(q,c); c=nc;","side,ns,nc,w_=trans(q,c); c=nc; WT[0]=add(WT[0],af(0,w_));")
src=src.replace("lo,ro=seen[k]; dl=sub(L.o,lo); dr=sub(R.o,ro)","lo,ro,wo=seen[k]; dl=sub(L.o,lo); dr=sub(R.o,ro); dw=sub(WT[0],wo)\n            if dw[0]: raise Bad('вес цикла символен')")
src=src.replace("L.o=add(L.o,mul(kk,dl)); R.o=add(R.o,mul(kk,dr));","L.o=add(L.o,mul(kk,dl)); R.o=add(R.o,mul(kk,dr)); WT[0]=add(WT[0],mul(kk,dw[1]));")
src=src.replace("seen[k]=(L.o,R.o)","seen[k]=(L.o,R.o,WT[0])")
src=src.replace("Y=(P,r); J[0]=0; NSKIP[0]=0","Y=(P,r); J[0]=0; NSKIP[0]=0; WT[0]=(0,0)")
src=src.replace("out.append((r_,t,r,res[0],res[1],J[0],NSKIP[0]))","out.append((r_,t,r,res[0],res[1],J[0],NSKIP[0],WT[0]))")
src=src.replace("out.append((r_,t,r,'Bad: '+str(e),None,J[0],NSKIP[0]))","out.append((r_,t,r,'Bad: '+str(e),None,J[0],NSKIP[0],None))")
assert src.count('WT[0]')>=7
WT=[(0,0)]
exec(src)
def fz(Y,t):  # цена клетки зоны на единицу правого ребра (§17), Y = (a, b) аффинно
    a,b=Y
    if t==6: return (161*a,161*b+192)
    if b%2==0 and a%2==0: return (263*a//2,(263*b+108)//2)   # чётно → приёмник ×4
    return (191*a,191*b+84)
P=int(sys.argv[1]) if len(sys.argv)>1 else 32
out,FT,FS1=roles(P)
bad=[o for o in out if o[3]!='OK']
print('не OK:',len(bad), bad[:3])
nz=0; zb=0
for o in out:
    r_,t,r=o[0],o[1],o[2]
    if r_ in ('zone1','zone2'):
        k=1 if r_=='zone1' else 2; e=mul(fz((P,r),t),k); nz+=1
        if o[7]!=e: zb+=1; print('расходится',o, 'ждали',e)
print('клетка зоны: %d случаев, не по формуле %d; порог J ≤ %d'%(nz,zb,max(o[5] for o in out)))
for r_ in ('top','s1','s'):
    print(r_, [(o[1],o[2],o[7]) for o in out if o[0]==r_][:6], '…')
import json
json.dump([[o[0],o[1],o[2],o[7]] for o in out], open('symbw_%d.json'%P,'w'))
