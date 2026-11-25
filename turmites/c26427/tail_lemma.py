# лемма о хвосте 26427: пустой хвост, кормим только 147 слева -> счётчик по основанию 4, ответы влево чередуются 27/60
import collections, sys
A=list(map(int,open('cycA.txt').read().split()))
T={}
for l in open(sys.argv[1] if len(sys.argv)>1 else 'tmfull2e9.txt'):
    s,c,side,ns,nc=map(int,l.split()); T[(s,c)]=(side,ns,nc)
tape=collections.defaultdict(int); ent=collections.Counter(); resp=[]
for n in range(4**7):
    k=0; s=147
    while k>=0:
        c=tape[k]
        if s in (147,150,219): ent[k]+=1
        side,ns,nc=T[(s,c)]; tape[k]=nc; k+=1 if side else -1; s=ns
    resp.append(s)
print('ответы чередуются 27,60:', resp[0]==27 and all(resp[i]!=resp[i+1] for i in range(len(resp)-1)), set(resp))
print('входы по клеткам:', [ent[j] for j in range(9)])
print('все содержимые в цикле A:', all(v in A for v in tape.values()))
