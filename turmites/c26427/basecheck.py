# 26427, 20-е: лента в начале эпохи E (accel E E печатает) против формул PROOF.md §2. basecheck.py E…
import sys, subprocess
Es=list(map(int,sys.argv[1:])); sys.argv=['symb.py']
exec(open('symb.py').read().split("if __name__=='__main__':")[0])
out,FT,FS1=roles(32)
def typ(Y): return 6 if Y%5==2 else 4
for E in Es:
    o=subprocess.run(['./accel_d',str(E),str(E)],capture_output=True,text=True).stdout
    tape={int(a):int(b) for a,b in (x.split(':') for x in o.split('лента:')[1].split('головка')[0].split())}
    exp={7:4,8:8448}
    for x in range(9,E+5): exp[x]=4352
    exp[E+5]=FS1[(Ys[E-2]%32,typ(Ys[E-2]))]; exp[E+6]=FT[(Ys[E-1]%32,typ(Ys[E-1]))]
    exp[E+7]=CYC[REST[(Ys[E]-1)%16]]
    m=1
    while E+7+m<=max(tape): exp[E+7+m]=CYC[REST[(Ys[E]//4**m-1)%16]]; m+=1
    for x in range(0,7): exp[x]=0
    bad=[(x,tape[x],exp.get(x)) for x in sorted(tape) if exp.get(x)!=tape[x]]
    print('E=%d: клеток %d, расхождений %d %s | %s'%(E,len(tape),len(bad),bad[:5],o.split('головка')[1].strip()))
