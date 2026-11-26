# сверка: итоги символьного прогона (P=32) против прямых прогонов xcheck.run при Y = 64…159 (все три роли)
import sys
exec(open('symb.py').read().split("if __name__=='__main__':")[0])
out,FT,FS1=roles(32)
def g(Y,t): return 3*Y+2 if t==6 else (5*Y)//2
def nt(Y,t): return 6 if (t==4 and Y%2==1) else 4
def entryY(Y0,t0):
    Y1=g(Y0,t0); s,_=A(Y1-Y0//4,(Y0//4)%2); return s+'c'
bad=0; n=0
for t in (4,6):
    for Y in range(64,160):
        r=run(top(Y,t),entryY(Y,t),CYC[REST[(Y-1)%16]],219); n+=1
        if r!=('OK',FT[(Y%32,t)]): bad+=1; print('top',Y,t,r,FT[(Y%32,t)])
        Y0,t0=g(Y,t),nt(Y,t); u=3 if t0==4 else 5
        r=run(unit(Y,t)*u, top(Y0,t0), FT[(Y%32,t)]); n+=1
        if r!=('OK',FS1[(Y%32,t)]): bad+=1; print('s1',Y,t,r)
print('сверено',n,'расхождений',bad)
