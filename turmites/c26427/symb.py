# 26427, 20-е: строгая «накачка» — символьный прогон клетки при Y = P·j + r (j символьно, j ≥ J).
# Слово = токены: ('F', строка) или ('P', период, n) — период, повторённый n раз, n = a·j + b (аффинно).
# Прогон — как run() в xcheck, но с ускорением: если состояние (содержимое, вход, позиции в токенах по модулю периодов)
# повторилось, цикл прокручивается k раз, k = min⌊остаток/сдвиг⌋ (аффинно по j, делимость проверяется).
# Ответ: итог (содержимое) и порог J, начиная с которого вывод верен для всех j. Нужна прямая проверка Y < P·J + r.
import sys
_a=sys.argv[:]; sys.argv=['xcheck.py']; exec(open('xcheck.py').read().split("if __name__")[0])
sys.argv=_a
class Bad(Exception): pass
J=[0]
def af(a,b=0): return (a,b)
def add(x,y): return (x[0]+y[0],x[1]+y[1])
def sub(x,y): return (x[0]-y[0],x[1]-y[1])
def mul(x,k): return (x[0]*k,x[1]*k)
def fdiv(x,d):
    if x[0]%d: raise Bad('делимость %s/%d'%(x,d))
    return (x[0]//d, x[1]//d)
def pos(x):  # x > 0 для всех j ≥ J ?
    a,b=x
    if a==0: return b>0
    if a>0: J[0]=max(J[0], (-b)//a+1); return True
    J[0]=max(J[0], b//(-a)+1); return False
def iszero(x):
    if x==(0,0): return True
    if x[0]==0:
        if x[1]<0: raise Bad('позиция за концом токена')
        return False
    if not pos(x): raise Bad('остаток токена отрицателен при больших j')
    return False   # ненулевой наклон: не ноль при j ≥ J
def tlen(t): return af(0,len(t[1])) if t[0]=='F' else mul(t[2],len(t[1]))
def letter(t,o):
    if t[0]=='F':
        assert o[0]==0; return t[1][o[1]]
    p=len(t[1])
    if o[0]%p: raise Bad('фаза символьна')
    return t[1][o[1]%p]
class Pos:
    def __init__(s,W): s.W=W; s.i=0; s.o=af(0); s.norm()
    def norm(s):
        while s.i<len(s.W) and iszero(sub(tlen(s.W[s.i]),s.o)): s.i+=1; s.o=af(0)
    def end(s): return s.i>=len(s.W)
    def get(s): return letter(s.W[s.i],s.o)
    def adv(s): s.o=add(s.o,af(0,1)); s.norm()
    def key(s):
        if s.end(): return ('E',)
        t=s.W[s.i]
        if t[0]=='F': return (s.i,'F',s.o)
        p=len(t[1]); 
        if s.o[0]%p: raise Bad('фаза')
        return (s.i,'P',s.o[1]%p)
    def rem(s): return sub(tlen(s.W[s.i]),s.o)
def srun(Wl,Wr,c0,q0=None,maxsteps=10**6):
    L=Pos(Wl); R=Pos(Wr); c=c0
    if q0 is None: q=NUM[R.get()]; R.adv()
    else: q=q0
    seen={}; steps=0; hist=[]
    while True:
        steps+=1
        if steps>maxsteps: raise Bad('шагов много')
        side,ns,nc=trans(q,c); c=nc; let=LET.get(ns,'?')
        P_=L if side==0 else R
        if P_.end() or P_.get()!=let: return ('расхождение: %s %s, ждали %s'%('влево' if side==0 else 'вправо',let,'конец' if P_.end() else P_.get()),c)
        P_.adv()
        if side==1 and R.end(): return ('OK' if L.end() else 'правое кончилось раньше левого', c)
        if P_.end(): return ('слово кончилось',c)
        q=NUM[P_.get()]; P_.adv()
        # ускорение: состояние повторилось — прокрутить цикл
        try: k=(c,q,side,L.key(),R.key())
        except Bad: k=None
        if k is None: continue
        if k in seen:
            lo,ro=seen[k]; dl=sub(L.o,lo); dr=sub(R.o,ro)
            if dl[0] or dr[0]: raise Bad('сдвиг символен')
            dl,dr=dl[1],dr[1]; ks=[]
            for P2,d in ((L,dl),(R,dr)):
                if d>0:
                    if P2.W[P2.i][0]!='P': raise Bad('цикл по F')
                    r=P2.rem()
                    if r[0]%d: raise Bad('делимость остатка %s на %d'%(r,d))
                    ks.append((r[0]//d, r[1]//d))
            if ks:
                kk=ks[0]
                for x in ks[1:]:
                    if pos(sub(kk,x)): kk=x
                kk=sub(kk,af(0,1))
                if kk[0]>0 or kk[1]>0:
                    if not pos(kk): pass
                    else:
                        L.o=add(L.o,mul(kk,dl)); R.o=add(R.o,mul(kk,dr)); L.norm(); R.norm(); NSKIP[0]+=1
            seen={}
            continue
        seen[k]=(L.o,R.o)
NSKIP=[0]
# символьные шаблоны: Y = (a, b) = a·j + b
def sA(n,ph):
    if n[0]%2: raise Bad('чётность n')
    e=n[1]%2; m=((n[0])//2,(n[1]-e)//2); toks=[('P','awax' if ph==0 else 'axaw',m)]
    if e: toks.append(('F','aw' if ph==0 else 'ax'))
    return toks,(ph+e)%2
def sAB(n): return [('P','axbx',n)]
def F_(x): return [('F',x)]
def sunit(Lf,t):
    ph=0; out=F_('z')
    if t==4:
        x,ph=sA(Lf,ph); out+=x+F_('cy'); x,ph=sA(Lf,ph); out+=x+F_('cz')+sAB(Lf)+F_('cy')+sAB(Lf)+F_('c')
    else:
        L1=add(Lf,af(0,1))
        x,ph=sA(Lf,ph); out+=x+F_('cy'); x,ph=sA(L1,ph); out+=x+F_('cwbxbz'); x,ph=sA(Lf,ph); out+=x+F_('cy'); x,ph=sA(L1,ph); out+=x+F_('cz')
        out+=sAB(Lf)+F_('cy')+sAB(L1)+F_('c')
    return out
def stop(Y,t):
    ph=Y[1]%2
    if t==4:
        x,ph=sA(Y,ph); return F_('y')+x+F_('cz')+sAB(Y)+F_('cy')+sAB(Y)+F_('c')
    Y1=add(Y,af(0,1)); out=F_('y'); x,ph=sA(Y1,ph); out+=x+F_('cwbxbz'); x,ph=sA(Y,ph); out+=x+F_('cy'); x,ph=sA(Y1,ph); out+=x+F_('cz')
    return out+sAB(Y)+F_('cy')+sAB(Y1)+F_('c')
def sg(Y,t):
    if t==6: return (3*Y[0],3*Y[1]+2)
    if Y[0]%2: raise Bad('g'); 
    return (5*Y[0]//2,(5*Y[1])//2)
def snt(Y,t): return 6 if (t==4 and Y[1]%2==1) else 4
def sq4(Y):
    if Y[0]%4: raise Bad('q4')
    return (Y[0]//4,Y[1]//4)
def sentry(Y,t):
    Y1=sg(Y,t); q=sq4(Y)
    if q[0]%2: raise Bad('фаза входа')
    x,_=sA(sub(Y1,q),q[1]%2); return x+F_('c')
REST=[0,1,2,4,5,6,7,9,10,11,12,14,15,16,17,19]
def roles(P):
    FT={}; FS1={}; out=[]
    for r_ in ('top','s1','s','zone1','zone2'):
        for t in (4,6):
            for r in range(P):
                Y=(P,r); J[0]=0; NSKIP[0]=0
                try:
                    if r_=='top':
                        res=srun(stop(Y,t),sentry(Y,t),CYC[REST[(r-1)%16]],219); FT[(r,t)]=res[1]
                    elif r_=='s1':
                        Y0,t0=sg(Y,t),snt(Y,t); u=3 if t0==4 else 5
                        res=srun(sunit(Y,t)*u, stop(Y0,t0), FT[(r,t)]); FS1[(r,t)]=res[1]
                    elif r_ in ('zone1','zone2'):
                        k=1 if r_=='zone1' else 2; Y1,t1=sg(Y,t),snt(Y,t)
                        res=srun(sunit(Y,t)*(k*t1), sunit(Y1,t1)*k, 4352)
                    else:
                        Y1,t1=sg(Y,t),snt(Y,t); Y0,t0=sg(Y1,t1),snt(Y1,t1); u=3 if t0==4 else 5
                        res=srun(sunit(Y,t)*(u*t1), sunit(Y1,t1)*u, FS1[(r,t)])
                        if res[0]=='OK' and res[1]!=4352: res=('итог не 4352',res[1])
                    out.append((r_,t,r,res[0],res[1],J[0],NSKIP[0]))
                except Bad as e:
                    out.append((r_,t,r,'Bad: '+str(e),None,J[0],NSKIP[0]))
    return out,FT,FS1
if __name__=='__main__':
    P=int(sys.argv[1]) if len(sys.argv)>1 else 32
    out,FT,FS1=roles(P)
    bad=[o for o in out if o[3]!='OK']
    for o in out:
        if o[3]!='OK' or o[0] in ('zone1','zone2') and o[2]<4: print(o)
    for r_ in ('top','s1','s','zone1','zone2'):
        print(r_, 'итоги:', sorted(set((o[1],o[4]) for o in out if o[0]==r_)))
    Jmax=max(o[5] for o in out)
    print('P=%d: случаев %d, не OK %d; порог J ≤ %d (Y ≥ %d достаточно проверить прямо ниже)'%(P,len(out),len(bad),Jmax,P*Jmax+P))
