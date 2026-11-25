# 26427, 19-е: накачка для леммы клетки. Прогон клетки (последовательность (вход, содержимое)) сжимается в блоки (B)^k
# (периоды до 40); для L и L+P сравнивается строение (одинаковые B в одном порядке) и показатели (разность должна
# быть одной и той же для всех L ≡ r mod P выше порога). pump.py P L0 L1 u
import sys
src=open('cellcheck.py').read().split("L0,L1=int(sys.argv[1])")[0]
src=src.replace("        side,ns,nc=trans(q,c)","        SEQ.append((q,c)); side,ns,nc=trans(q,c)")
args=sys.argv[1:]; sys.argv=['x','2','3']; SEQ=[]
exec(src)
P,L0,L1,u=map(int,args)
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
    # склеить одиночные
    return out
def run(L,alt):
    SEQ.clear(); t=6 if alt else 4; L2=3*L+2 if t==6 else (5*L)//2; t2=6 if (t==4 and L%2==1) else 4
    Wr=unit(L2,t2)*u; Wl=unit(L,t)*(u*(4 if t2==4 else 6)); r=check(Wl,Wr); assert r=='OK',(L,alt,r)
    return compress(SEQ[:])
bad=0; tot=0
for alt in (0,1):
    for L in range(L0,L1):
        a=run(L,alt); b=run(L+P,alt); c=run(L+2*P,alt); tot+=1
        sa=[B for B,k in a]; sb=[B for B,k in b]; sc=[B for B,k in c]
        if not (sa==sb==sc):
            bad+=1; print('alt',alt,'L',L,'строение разное', len(sa),len(sb),len(sc)); continue
        d1=[kb-ka for (B,ka),(_,kb) in zip(a,b)]; d2=[kc-kb for (B,kb),(_,kc) in zip(b,c)]
        if d1!=d2: bad+=1; print('alt',alt,'L',L,'показатели не аффинны')
        elif L==L0: print('alt',alt,'L',L,'блоков',len(sa),'приращения',sorted(set(d1)))
print('P=%d: проверено %d, не сошлось %d'%(P,tot,bad))
