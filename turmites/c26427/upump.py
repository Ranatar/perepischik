# 26427, 19-е: накачка по числу единиц u. В прогоне с u = 8 на каждой границе правой единицы записываются (содержимое, позиция
# в левом слове); нужно: позиция = k·(длина левой единицы)·s (обе позиции на границах единиц) и есть j ≤ 8, после которого
# содержимое снова 4352 — тогда прогон на u единиц = (прогон на j)^… + прогон на u mod j, и всё сводится к u < j. upump.py LMIN LMAX
import sys
src=open('cellcheck.py').read().split("L0,L1=int(sys.argv[1])")[0]
src=src.replace("if ir<len(Wr) and Wr[ir-1]=='c' and Wr[ir]=='z': bnd.append(c)","if ir<len(Wr) and Wr[ir-1]=='c' and Wr[ir]=='z': bnd.append((c,il))")
src=src.replace("if any(bnd[i]!=bnd[i+4] for i in range(len(bnd)-4)): return 'содержимое на границах единиц не 4-периодично: %s'%bnd","BND[:]=bnd")
args=sys.argv[1:]; sys.argv=['x','2','3']; BND=[]
exec(src)
L0,L1=map(int,args); bad=0; js={}
for L in range(L0,L1+1):
    for alt in (0,1):
        t=6 if alt else 4; L2=3*L+2 if t==6 else (5*L)//2; t2=6 if (t==4 and L%2==1) else 4
        ul=unit(L,t); s=4 if t2==4 else 6; Wr=unit(L2,t2)*8; Wl=ul*(8*s)
        r=check(Wl,Wr)
        if r!='OK': bad+=1; print(L,alt,r); continue
        FB=BND[1::2]  # границы «c z» дважды за правую единицу: середина (A→AB) и конец
        okpos=all(il==(k+1)*len(ul)*s for k,(c,il) in enumerate(FB))
        j=next((k+1 for k,(c,il) in enumerate(FB) if c==4352), None)
        if not okpos or j is None: bad+=1; print(L,alt,'позиции' if not okpos else 'нет возврата к 4352',[(c,il) for c,il in FB])
        js[j]=js.get(j,0)+1
print('проверено',2*(L1-L0+1),'не сошлось',bad,'длины возврата j:',js)
