# по эпохам: у каждой клетки — сегменты второй единицы (буквы a, b, ответ на c), тип единицы, Y mod 8
import sys, collections
from eunits import ys, rs
L={147:'a',150:'b',219:'c',27:'w',60:'x',99:'y',132:'z'}
def joint(fn):
    J=collections.defaultdict(list)
    for l in open(fn):
        x,q=l.split(); x=int(x); ch=L[int(q)]
        J[x].append(ch); J[x-1].append(ch.upper())
    return {c:''.join(v) for c,v in J.items()}
for fn in sys.argv[1:]:
    E=int(fn.split('ep')[-1].split('.')[0]); J=joint(fn)
    for c in sorted(J):
        if c+1 not in J or c>=E+6 or c-7<6: continue
        k=c-7; w=J[c]; units=w.split('C')
        if len(units)<3: continue
        u=units[1]; parts=u.split('c')
        segs=[]
        for i,p in enumerate(parts[1:]):
            segs.append((p[:1] if p else '-', parts[i].count('a'), parts[i].count('b')))
        Y=ys[k]
        print('E%d k=%d Y=%d Y%%8=%d Y%%16=%d r(k+1)=%s r(k+2)=%s  сегм=%d :' % (E,k,Y,Y%8,Y%16,rs[k+1],rs[k+2],len(parts)-1),
              ' '.join('%s[%d,%d]' % (r,a-Y,b) for r,a,b in segs))
