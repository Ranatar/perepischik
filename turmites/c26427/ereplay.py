# прогон автомата клетки C по совместной трассе (эпоха из edges): содержимое при каждом приходе 219 слева и ответ
import sys, os
T={}
for l in open('tmfull2e10.txt'):
    s,c,side,ns,nc=map(int,l.split()); T[(s,c)]=(side,ns,nc)
fn, C, c0, nunits = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
ev=[]  # (сторона ребра, состояние)
for l in open(fn):
    x,q=map(int,l.split())
    if x==C: ev.append(('L',q))
    elif x==C+1: ev.append(('R',q))
cont=c0; na=0; units=0; log=[]
i=0
while i<len(ev) and units<nunits:
    e,q=ev[i]
    if (e=='L' and q in (147,150,219)) or (e=='R' and q in (27,60,99,132)):
        if e=='L' and q==147: na+=1
        side,ns,nc=T[(q,cont)]
        if e=='L' and q==219: log.append((na, cont, 'вправо' if side else ns))
        cont=nc
        if side and ns==219: units+=1; log.append(('C',)); na=0
    i+=1
print(log)
