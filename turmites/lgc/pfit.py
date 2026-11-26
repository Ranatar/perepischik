import subprocess
for T0,T1,W in [(1<<24,1<<26,300),(1<<24,1<<26,1000),(1<<27,1<<28,300)]:
    out=subprocess.run(['./pwrite','8827',str(T0),str(T1),str(W)],capture_output=True,text=True).stdout.split('\n')
    rows=[l.split() for l in out if l.strip() and l.split()[0][0] in '+-']
    for b in range(3):
        pts=[(int(r[0])+2,float(r[1+2*b]),float(r[2+2*b])) for r in rows if float(r[2+2*b])>0]
        n=sum(p[2] for p in pts); mD=sum(p[0]*p[2] for p in pts)/n; mP=sum(p[1]*p[2] for p in pts)/n
        a=sum(p[2]*(p[0]-mD)*(p[1]-mP) for p in pts)/sum(p[2]*(p[0]-mD)**2 for p in pts); bb=mP-a*mD
        print(f'T 2^{T0.bit_length()-1}-2^{T1.bit_length()-1} W {W} u{b}: a {a:.3f} b {bb:+.2f}  <D> {mD:+.2f}  <P> {mP:+.2f}  -b/a {-bb/a:+.2f}')
