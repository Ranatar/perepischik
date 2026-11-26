# 26427, 19-е: шаблоны верхнего ребра, входа в хвост и рёбер хвоста; сверка с edgesw (буква в букву). egen_top.py DIR E
import os,sys
D=sys.argv[1]; E=int(sys.argv[2]); sys.argv=['x','.', '11']
exec(open('egen.py').read().split("D=sys.argv[1]")[0])
top=E+7; L=Ys[E]; X0=L+1; X1=Ys[E+1]+1; ok=0; tot=0
def chk(name,g,e):
    global ok,tot
    fn=D+'/e%02d.txt'%e
    if not os.path.exists(fn): w=''
    else: w=open(fn).read()
    tot+=1; ok+= g==w
    if g!=w: print('  ',name,'e%d нет'%e, len(g), len(w), g[:16], w[:16])
s,_=A(L,L%2); chk('верх', 'y'+s+'cz'+'axbx'*L+'cy'+'axbx'*L+'c', top)
s,_=A((X1-1)-(X0-1)//4, ((X0-1)//4)%2); chk('вход', s+'c', top+1)
m=1
while True:
    n=(X1-1)//4**m - (X0-1)//4**(m+1)
    if n==0 and (X1-1)//4**m==0: break
    s,_=A(n,((X0-1)//4**(m+1))%2); chk('хвост%d'%m, s, top+1+m); m+=1
print('эпоха',E,'верх/вход/хвост: совпало',ok,'из',tot)
