# 24-е: цена клетки зоны (старт 4352) в шагах муравья между шаблонами §14; аффинна ли по L на единицу правого ребра?
import sys
sys.argv_save=sys.argv[:]; sys.argv=['x','.','11']
exec(open('egen.py').read().split("D=sys.argv[1]")[0])
sys.argv=sys.argv_save
NUM={'a':147,'b':150,'c':219,'w':27,'x':60,'y':99,'z':132}; LET={v:k for k,v in NUM.items()}
import subprocess
OR=subprocess.Popen(['./orqw'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
TR={}
def trans(q,c):
    if (q,c) not in TR:
        OR.stdin.write('%d %d\n'%(q,c)); OR.stdin.flush(); TR[(q,c)]=tuple(map(int,OR.stdout.readline().split()))
    return TR[(q,c)]
def cost(Wl,Wr,C0=4352):
    c=C0; il=0; q=NUM[Wr[0]]; ir=1; W=0
    while True:
        side,ns,nc,w=trans(q,c); c=nc; W+=w; L=LET[ns]
        if side==0:
            assert Wl[il]==L; il+=1; q=NUM[Wl[il]]; il+=1
        else:
            assert Wr[ir]==L; ir+=1
            if ir>=len(Wr): assert il==len(Wl); return W,c
            q=NUM[Wr[ir]]; ir+=1
if __name__=='__main__':
    L0,L1=int(sys.argv[1]),int(sys.argv[2])
    for L in range(L0,L1+1):
        for alt in (0,1):
            t=6 if alt else 4; L2=3*L+2 if t==6 else (5*L)//2; t2=6 if (t==4 and L%2==1) else 4
            r=[]
            for u in (1,2,3):
                Wr=unit(L2,t2)*u; Wl=unit(L,t)*(u*t2); r.append(cost(Wl,Wr))
            print(L,t,t2,r[0][0],r[1][0]-r[0][0],r[2][0]-r[1][0],r[0][1],r[1][1],r[2][1])
