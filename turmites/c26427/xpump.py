# 26427, 20-е: явные клетки эпохи как функции одного параметра (Y, τ) своей роли; накачка Y -> Y+P.
#  top: верх с Y0=Y, старт R[(Y-1) mod 16], первый вход 219 слева; слова top(Y,τ) | вход в хвост.   итог -> F_top(Y,τ)
#  s1 : клетка S+1 с Y1=Y; старт F_top(Y,τ) (она была верхом эпохой раньше); слова unit(Y,τ)^u | top(g(Y,τ),τ').  итог -> F_s1(Y,τ)
#  s  : клетка S с Y2=Y; старт F_s1(Y,τ); слова unit(Y,τ)^{u·τ'} | unit(g(Y,τ),τ')^u; итог обязан быть 4352.
# xpump.py P YMIN YBASE : прямая проверка всех Y в [YMIN, YBASE+2P) и обоих τ, затем накачка: строение прогонов при Y, Y+P, Y+2P
# одинаково, показатели аффинны (для Y в [YBASE, YBASE+P)). Выход: таблицы F_top, F_s1 по (Y mod P, τ).
import sys
args=sys.argv[1:]; sys.argv=['xcheck.py']
src=open('xcheck.py').read().split("if __name__")[0]
src=src.replace("        side,ns,nc=trans(q,c)","        SEQ.append((q,c)); side,ns,nc=trans(q,c)")
SEQ=[]; exec(src)
REST=[0,1,2,4,5,6,7,9,10,11,12,14,15,16,17,19]
def g(Y,t): return 3*Y+2 if t==6 else (5*Y)//2
def nt(Y,t): return 6 if (t==4 and Y%2==1) else 4
def entryY(Y0,t0):
    Y1=g(Y0,t0); s,_=A(Y1-Y0//4,(Y0//4)%2); return s+'c'
F={'top':{},'s1':{}}; FR={}
def role(r,Y,t):
    SEQ.clear()
    if r=='top':
        res=run(top(Y,t),entryY(Y,t),CYC[REST[(Y-1)%16]],219)
    elif r=='s1':
        Y0,t0=g(Y,t),nt(Y,t); u=3 if t0==4 else 5
        res=run(unit(Y,t)*u, top(Y0,t0), FR['top'][(Y%P,t)])
    else:
        Y1,t1=g(Y,t),nt(Y,t); Y0,t0=g(Y1,t1),nt(Y1,t1); u=3 if t0==4 else 5
        res=run(unit(Y,t)*(u*t1), unit(Y1,t1)*u, FR['s1'][(Y%P,t)])
    return res, SEQ[:]
def compress(s):
    out=[]; i=0; n=len(s)
    while i<n:
        best=None
        for p in range(1,81):
            if i+2*p>n: break
            k=1
            while s[i+k*p:i+(k+1)*p]==s[i:i+p]: k+=1
            if k>=3: best=(p,k); break
        if best: p,k=best; out.append((tuple(s[i:i+p]),k)); i+=p*k
        else: out.append(((s[i],),1)); i+=1
    return out
P,YMIN,YB=map(int,args); YMAX=YB+2*P
for r in ('top','s1','s'):
    bad=0; fin={}
    for t in (4,6):
        for Y in range(YMIN,YMAX):
            res,_=role(r,Y,t)
            if res[0]!='OK' or (r=='s' and res[1]!=4352): bad+=1; print(r,'Y',Y,'τ',t,res); 
            if r!='s': F[r][(Y,t)]=res[1]
            fin.setdefault((Y%P,t),set()).add(res[1])
    nondet=[k for k in fin if len(fin[k])>1]
    FR[r]={k:min(v) for k,v in fin.items()}
    print('%s: прямо Y=%d…%d, не сошлось %d; итог — функция (Y mod %d, τ)? %s'%(r,YMIN,YMAX-1,bad,P,'да' if not nondet else 'НЕТ: %s'%nondet[:5]))
    # накачка
    pb=0
    for t in (4,6):
        for Y in range(YB,YB+P):
            a=compress(role(r,Y,t)[1]); b=compress(role(r,Y+P,t)[1]); c=compress(role(r,Y+2*P,t)[1])
            sa=[B for B,k in a]; sb=[B for B,k in b]; sc=[B for B,k in c]
            if not (sa==sb==sc): pb+=1; print(r,'накачка: строение разное Y',Y,'τ',t,len(sa),len(sb),len(sc)); continue
            d1=[kb-ka for (B,ka),(_,kb) in zip(a,b)]; d2=[kc-kb for (B,kb),(_,kc) in zip(b,c)]
            if d1!=d2: pb+=1; print(r,'накачка: не аффинно Y',Y,'τ',t)
            if any(len(B)>1 and kb==ka and False for (B,ka),(_,kb) in zip(a,b)): pass
    print('%s: накачка P=%d от Y=%d…%d: не сошлось %d'%(r,P,YB,YB+P-1,pb))
    if r!='s': print('  таблица', sorted((k,sorted(v)) for k,v in fin.items() if k[0]<P)[:2*P])
    sys.stdout.flush()
