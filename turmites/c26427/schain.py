# цепочка (Y, тип) по рёбрам после synth и проверка двух правил; schain.py DIR n
import sys, os, collections
D=sys.argv[1]; n=sys.argv[2]
ch=[]
for e in range(10,40):
    fn=os.path.join(D,'e%02d.txt'%e)
    if not os.path.exists(fn): break
    w=open(fn).read(); segs=[]; i=w.find('c')
    if i<0: break
    while True:
        j=w.find('c',i+1)
        if j<0: break
        rep=w[i+1]; s=w[i+6:j] if rep=='w' else w[i+2:j]
        na=s.count('a'); nb=s.count('b'); segs.append(('AB' if nb>0 and nb>=na/2 else 'A',na)); i=j
    typ=collections.Counter(); ca=0; prev=None
    for kind,na in segs:
        if kind=='A':
            if prev=='AB': ca=0
            ca+=1
        elif prev=='A': typ[ca]+=1
        prev=kind
    full=[k for k in typ if typ[k]>=2]
    if not full: break
    t={2:4,4:6}.get(max(full,key=lambda k:typ[k]),0)
    Y=min(na for kind,na in segs if kind=='AB')
    ch.append((e,Y,t,len(full)))
out=[]; 
for a,b in zip(ch,ch[1:]):
    _,Y,t,_=a; _,Y2,t2,_=b
    rec = (Y2==(5*Y)//2) if t==4 else (Y2==3*Y+2) if t==6 else None
    par = 6 if (t==4 and Y%2==1) else 4
    m8 = 6 if (t==4 and Y%8 in (1,7)) else 4
    flag=''
    if par!=m8: flag=' <<различает: факт %d, чётн %d, mod8 %d'%(t2,par,m8)
    elif t2!=par: flag=' !!оба неверны'
    if not rec: flag+=' !!рекуррентность'
    out.append('  Y=%d(×%d, Y%%8=%d) -> Y=%d(×%d)%s'%(Y,t,Y%8,Y2,t2,flag))
print('n=%s цепочка:'%n, ' '.join('%d×%d'%(Y,t) for _,Y,t,_ in ch))
print('\n'.join(out))
