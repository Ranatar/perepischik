# 26427, 19-е: местная проверка клетки зоны по шаблонам §14. Клетка с содержимым C0 стоит между левым словом
# (z·тело_τ(L))^{u·s(τ')} и правым (z·тело_τ'(L'))^u; переходы — по таблице tmfull2e10.txt; выходы клетки должны совпасть
# с буквами шаблонов. cellcheck.py LMIN LMAX [u]
import sys
sys.argv_save=sys.argv[:]; sys.argv=['x','.','11']
exec(open('egen.py').read().split("D=sys.argv[1]")[0])
sys.argv=sys.argv_save
NUM={'a':147,'b':150,'c':219,'w':27,'x':60,'y':99,'z':132}; LET={v:k for k,v in NUM.items()}
TR={}
for l in open('tmfull2e10.txt'):
    s,c,side,ns,nc=map(int,l.split()); TR[(s,c)]=(side,ns,nc)
import subprocess
OR=subprocess.Popen(['./orq'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
def trans(q,c):
    if (q,c) not in TR:
        OR.stdin.write('%d %d\n'%(q,c)); OR.stdin.flush(); TR[(q,c)]=tuple(map(int,OR.stdout.readline().split()))
    return TR[(q,c)]
def check(Wl, Wr, C0=4352):
    c=C0; il=0; ir=0; bnd=[]
    q=NUM[Wr[0]]; ir=1; steps=0
    while True:
        side,ns,nc=trans(q,c); c=nc; L=LET.get(ns,'?'); steps+=1
        if side==0:
            if il>=len(Wl) or Wl[il]!=L: return 'влево %s, ждали %s (il=%d)'%(L, Wl[il] if il<len(Wl) else 'конец', il)
            il+=1
            if il>=len(Wl): return 'левое слово кончилось раньше'
            q=NUM[Wl[il]]; il+=1
        else:
            if ir>=len(Wr) or Wr[ir]!=L: return 'вправо %s, ждали %s (ir=%d)'%(L, Wr[ir] if ir<len(Wr) else 'конец', ir)
            ir+=1
            if ir<len(Wr) and Wr[ir-1]=='c' and Wr[ir]=='z': bnd.append(c)
            if ir>=len(Wr):
                if any(bnd[i]!=bnd[i+4] for i in range(len(bnd)-4)): return 'содержимое на границах единиц не 4-периодично: %s'%bnd
                return 'OK' if il==len(Wl) else 'правое кончилось, левое на %d из %d'%(il,len(Wl))
            q=NUM[Wr[ir]]; ir+=1
L0,L1=int(sys.argv[1]),int(sys.argv[2]); u=int(sys.argv[3]) if len(sys.argv)>3 else 2
bad=0; n=0
for L in range(L0,L1+1):
    for alt in (0,1):
        t=6 if alt else 4; L2=3*L+2 if t==6 else (5*L)//2; t2=6 if (t==4 and L%2==1) else 4
        Wr=unit(L2,t2)*u; Wl=unit(L,t)*(u*(4 if t2==4 else 6))
        r=check(Wl,Wr); n+=1
        if r!='OK': bad+=1; print('L=%d %s: %s'%(L,'чередующийся' if alt else 'постоянный',r))
print('проверено',n,'случаев, не сошлось',bad)
