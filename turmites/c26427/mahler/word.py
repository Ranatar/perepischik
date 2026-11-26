# 24-е: слово типов цепочки 26427 далеко: Y → 3Y+2 при Y ≡ 2 (mod 5), иначе ⌊5Y/2⌋, Y₆ = 38.
# Пишет: каждые STEP шагов — k, число ×6, отклонение D = n6 − (k−5)/3, нормированное D/sqrt(k·2/27) (дисперсия монетной модели).
import sys, time, math
N=int(sys.argv[1]); STEP=int(sys.argv[2]) if len(sys.argv)>2 else 10000
Y=38; n6=0; n=0; t0=time.time(); w=[]
for k in range(7, N+7):
    if Y%5==2: Y=3*Y+2; n6+=1; w.append('6')
    else: Y=(5*Y)>>1; w.append('4')
    n+=1
    if n%STEP==0:
        D=n6-n/3; print(n, n6, '%.5f'%(n6/n), '%.1f'%D, '%.3f'%(D/math.sqrt(n*2/27)), '%.0fs'%(time.time()-t0), flush=True)
open('word_%d.txt'%N,'w').write(''.join(w))
