# 26427, 20-е: проверка явной части эпохи по клеткам. Эпоха E: клетка S=E+5 (вход — нормальное ребро Y_{E-2}),
# S+1 (вход — нормальное Y_{E-1}, выход — верхнее ребро), верх E+7 (вход — верхнее ребро Y_E, выход — вход в хвост).
# Каждая клетка гоняется по своему автомату (оракул orq) между двумя шаблонными словами; выход должен совпасть с шаблоном.
import sys
sys.argv_save=sys.argv[:]; sys.argv=['x','.','11']
exec(open('egen.py').read().split("D=sys.argv[1]")[0])
sys.argv=sys.argv_save
NUM={'a':147,'b':150,'c':219,'w':27,'x':60,'y':99,'z':132}; LET={v:k for k,v in NUM.items()}
import subprocess
OR=subprocess.Popen(['./orq'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
TR={}
def trans(q,c):
    if (q,c) not in TR:
        OR.stdin.write('%d %d\n'%(q,c)); OR.stdin.flush(); TR[(q,c)]=tuple(map(int,OR.stdout.readline().split()))
    return TR[(q,c)]
CYC=list(map(int,open('cycA.txt').read().split()))
def top(Y,t):
    ph=Y%2
    if t==4:
        s,ph=A(Y,ph); return 'y'+s+'cz'+'axbx'*Y+'cy'+'axbx'*Y+'c'
    out='y'; s,ph=A(Y+1,ph); out+=s+'cwbxbz'; s,ph=A(Y,ph); out+=s+'cy'; s,ph=A(Y+1,ph); out+=s+'cz'
    return out+'axbx'*Y+'cy'+'axbx'*(Y+1)+'c'
def entry(E):
    Y0=Ys[E]; Y1=Ys[E+1]; s,_=A(Y1-Y0//4,(Y0//4)%2); return s+'c'   # 20-е: по Y (не X)
def run(Wl,Wr,c0,q0=None):
    """q0=None: первый вход — Wr[0] (справа); иначе q0 приходит слева (вне слов). Возврат (итог, содержимое)."""
    c=c0; il=0
    if q0 is None: q=NUM[Wr[0]]; ir=1
    else: q=q0; ir=0
    while True:
        side,ns,nc=trans(q,c); c=nc; L=LET.get(ns,'?')
        if side==0:
            if il>=len(Wl) or Wl[il]!=L: return ('влево %s, ждали %s (il=%d из %d)'%(L, Wl[il] if il<len(Wl) else 'конец', il,len(Wl)),c)
            il+=1
            if il>=len(Wl): return ('левое слово кончилось',c)
            q=NUM[Wl[il]]; il+=1
        else:
            if ir>=len(Wr) or Wr[ir]!=L: return ('вправо %s, ждали %s (ir=%d из %d)'%(L, Wr[ir] if ir<len(Wr) else 'конец', ir,len(Wr)),c)
            ir+=1
            if ir>=len(Wr): return ('OK' if il==len(Wl) else 'правое кончилось, левое %d из %d'%(il,len(Wl)), c)
            q=NUM[Wr[ir]]; ir+=1
def epoch(E,cS,cS1,ctop,verbose=True):
    Y2,Y1,Y0=Ys[E-2],Ys[E-1],Ys[E]; t2,t1,t0=typ(Y2),typ(Y1),typ(Y0)
    u=3 if t0==4 else 5
    WT=top(Y0,t0); W1=unit(Y1,t1)*u; W0=unit(Y2,t2)*(u*t1)
    r0=run(W0,W1,cS); r1=run(W1,WT,cS1); r2=run(WT,entry(E),ctop,219)
    if verbose: print('E=%d Y=%d,%d,%d ×%d,%d,%d | S: %s → %d | S+1: %s → %d | верх(%d=a%d): %s → %d'%(E,Y2,Y1,Y0,t2,t1,t0,r0[0],r0[1],r1[0],r1[1],ctop,CYC.index(ctop) if ctop in CYC else -1,r2[0],r2[1]))
    return r0,r1,r2
if __name__=='__main__':
    ST={12:(4352,135200,2272),13:(4352,137252,4096),14:(4384,137440,2272),15:(4384,4096,0),16:(4352,135168,0),17:(4352,135168,0)}
    for E in sorted(ST): epoch(E,*ST[E])
