import sys
r=int(sys.argv[1]); T=int(sys.argv[2]); sg,mu=int(sys.argv[3]),int(sys.argv[4]); tabs=sys.argv[5]  # tabs: повороты на c'=0,1 ('NL'), записи '10'
turns=sys.argv[5]; writes=sys.argv[6]; TN={'N':0,'R':1,'U':2,'L':3}
DX=[0,1,0,-1];DY=[-1,0,1,0]
E=[((r>>(4*e))&1,(r>>(4*e+1))&3,(r>>(4*e+3))&1) for e in range(4)]
g={}; x=y=d=s=0
h={}; X=Y=D=0
bad=0
for t in range(T):
    c=g.get((x,y),0); w,tn,ns=E[s*2+c]; g[(x,y)]=w; d=(d+tn)&3; s=ns; x+=DX[d]; y+=DY[d]
    b=(X+Y)&1; cp=h.get((X,Y),sg*b); tt=TN[turns[cp]]; 
    if mu and b: tt=(-tt)&3
    h[(X,Y)]=int(writes[cp]); D=(D+tt)&3; X+=DX[D]; Y+=DY[D]
    if (x,y)!=(X,Y): bad+=1; print('расхождение на шаге',t,(x,y),(X,Y)); break
print(r,'совпадение позиций за',T,'шагов' if not bad else '')
