# 26427, 20-е: явная часть эпохи при всех L подряд. Цепочка задаётся (L, τ2): Y1 = g(L,τ2), τ1 = 6 ⇔ τ2 = 4 и L нечётно; Y0 = g(Y1,τ1) …
# Перебираем старты (c_S, c_{S+1}) и итерируем переход эпохи: c_S' = итог S+1, c_{S+1}' = итог верха, верх' = R[(Y'−1) mod 16].
# xscan.py LMIN LMAX NEP
import sys
args=sys.argv[1:]; sys.argv=['xcheck.py']
src=open('xcheck.py').read().split("if __name__")[0]; exec(src)
REST=[0,1,2,4,5,6,7,9,10,11,12,14,15,16,17,19]
def g(Y,t): return 3*Y+2 if t==6 else (5*Y)//2
def nt(Y,t): return 6 if (t==4 and Y%2==1) else 4
def topE(Y0,t0):
    Y1=g(Y0,t0); s,_=A(Y1-Y0//4,(Y0//4)%2); return s+"c"
L0,L1,NEP=map(int,args)
REC=[]; seen={}; bad=0; n=0; nfull=[0]
for L in range(L0,L1+1):
  for t2 in (4,6):
    Y2,ty2=L,t2; Y1,ty1=g(Y2,ty2),nt(Y2,ty2); Y0,ty0=g(Y1,ty1),nt(Y1,ty1)
    cS,cS1=4352,135168   # произвольный старт; смотрим, куда сходится
    for ep in range(NEP):
        u=3 if ty0==4 else 5
        WT=top(Y0,ty0); W1=unit(Y1,ty1)*u; W0=unit(Y2,ty2)*(u*ty1)
        ctop=CYC[REST[(Y0-1)%16]]
        r2=run(WT,topE(Y0,ty0),ctop,219)
        r1=run(W1,WT,cS1) if ep>=1 else ('OK',None)
        r0=run(W0,W1,cS) if ep>=2 else ('OK',4352)
        n+=1
        key=(cS if ep>=2 else '-',cS1 if ep>=1 else '-',Y0%16,ty0)
        ok = r0[0]=='OK' and r1[0]=='OK' and r2[0]=='OK' and r0[1]==4352
        if ep>=2: nfull[0]+=1
        seen.setdefault(key,set()).add((r1[1],r2[1],ok))
        if not ok:
            bad+=1; print('L=%d τ=%d ep%d (cS=%s cS1=%s top=%s) Y=%d,%d,%d: %s %s | %s %s | %s %s'%(L,t2,ep,cS,cS1,ctop,Y2,Y1,Y0,r0[0],r0[1],r1[0],r1[1],r2[0],r2[1])); break
        REC.append(dict(ep=ep,Y2=Y2,t2=ty2,Y1=Y1,t1=ty1,Y0=Y0,t0=ty0,cS=cS,cS1=cS1,ctop=ctop,fS=r0[1],f1=r1[1],ftop=r2[1]))
        cS,cS1=r1[1],r2[1]
        Y2,ty2,Y1,ty1=Y1,ty1,Y0,ty0; Y0,ty0=g(Y1,ty1),nt(Y1,ty1)
print('эпох проверено',n,'полных',nfull[0],'не сошлось',bad)
import pickle; pickle.dump(REC,open('xscan_rec.pkl','wb'))
for k in sorted(seen,key=str): print(k, sorted(seen[k]))
