# 24-е: слово типов → «монеты»: после каждого ×4 решается, будет ли ×6 (1) или нет (0). Под мерой Хаара — честные броски.
# Проверки: частоты всех k-грамм монет (хи-квадрат, k = 1…10), самая длинная серия нулей/единиц, автокорреляция до 20.
import sys, math, collections
w=open(sys.argv[1]).read().strip()
c=[]; i=0
while i<len(w):
    assert w[i]=='4'
    if i+1<len(w) and w[i+1]=='6': c.append(1); i+=2
    else: c.append(0); i+=1
n=len(c); print('монет', n, 'единиц', sum(c), 'доля %.5f'%(sum(c)/n), 'z=%.2f'%((sum(c)-n/2)/math.sqrt(n/4)))
def psi(c,k):  # циклические перекрывающиеся k-граммы (Гуд): ∇ψ²_k = ψ²_k − ψ²_{k−1} ~ хи2(2^{k−1})
    n=len(c); cc=c+c[:k]; v=0; cnt=collections.Counter()
    for j in range(k): v=2*v+cc[j]
    for j in range(n): cnt[v]+=1; v=((v<<1)&((1<<k)-1))|cc[j+k]
    return sum(x*x for x in cnt.values())*2**k/n-n
def serial(c,K=12):
    p=[0]+[psi(c,k) for k in range(1,K+1)]; return [((p[k]-p[k-1])-2**(k-1))/math.sqrt(2*2**(k-1)) for k in range(1,K+1)]
print('Гуд, z по k=1…12:', ' '.join('%.1f'%z for z in serial(c)))
import random
for seed in (1,2,3):
    r=random.Random(seed); cr=[r.getrandbits(1) for _ in range(n)]
    print('контроль', seed, ' '.join('%.1f'%z for z in serial(cr)))
best={0:0,1:0}; run=0
for j in range(n):
    run= run+1 if j and c[j]==c[j-1] else 1; best[c[j]]=max(best[c[j]],run)
print('длиннейшие серии: нулей', best[0], 'единиц', best[1], '(ожидание ~log2 n =', round(math.log2(n),1),')')
s=[2*x-1 for x in c]
print('автокорреляция·sqrt(n):', ' '.join('%.1f'%(sum(s[j]*s[j+l] for j in range(n-l))/math.sqrt(n)) for l in range(1,21)))
