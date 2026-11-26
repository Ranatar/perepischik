# 26427, 19-е: точная длина эпохи из цепочки Y (каждый шаг машины пересекает одно ребро => длина эпохи = сумма длин слов рёбер).
# Эпоха E: верхняя клетка зоны ↔ Y_E (тип τ_E = 6 при Y_E ≡ 2 mod 5, иначе 4), X = Y + 1, u_E = 3 (τ_E = 4) или 5 (τ_E = 6).
#   длина = Z_E + top_E + (2·(Y_{E+1} − ⌊Y_E/4⌋) + 1) + 2·Σ_{m≥1} (⌊Y_{E+1}/4^m⌋ − ⌊Y_E/4^{m+1}⌋)   [20-е: исправлено с X на Y]
#   top_E = 10·Y_E + 6 (τ=4) | 14·Y_E + 22 (τ=6)          — верхнее ребро (u_E букв c)
#   Z_{E+1} = u_{E+1}·( τ_E·Z_E/u_E + p(Y_E) ),  p = 12Y+8 (τ_E=4) | 16Y+24 (τ_E=6)  — нормальные рёбра (единицы × длина единицы)
#   Z_11 = 43 284 240 (рёбра e8…e17 эпохи 11, edgesw).  Сверка: ep14_counts.txt (edgesc), bound_ck18.txt.
import sys
from fractions import Fraction as F
def typ(Y): return 6 if Y % 5 == 2 else 4
def nxt(Y): return 3*Y+2 if typ(Y) == 6 else (5*Y)//2
Ys={}; Y=38
for k in range(6,90): Ys[k]=Y; Y=nxt(Y)
S=[14442326,57812139,231355580,925689775,5554807280,22221234697,88889952612,355572344929]
Z=F(43284240); u={4:3,6:5}
t=S[0]; E=11; N=int(sys.argv[1]) if len(sys.argv)>1 else 12
while E < 11+N:
    Yt=Ys[E]; T=typ(Yt); X0=Yt+1; X1=Ys[E+1]+1
    Y1=Ys[E+1]
    tail=2*sum(Y1//4**m - Yt//4**(m+1) for m in range(1,80))   # 20-е: по Y, а не по X (различие при Y ≡ −1 mod 4^m)
    top = 10*Yt+6 if T==4 else 14*Yt+22
    L = Z + top + 2*(Y1 - Yt//4) + 1 + tail
    assert L.denominator==1
    t+=int(L); i=E-10; real = S[i] if i < len(S) else None
    print('эпоха %d: Y_top=%d ×%d  длина %d  конец t=%d  %s' % (E, Yt, T, L, t, ('факт, разн %d' % (t-real)) if real else 'ПРЕДСКАЗАНИЕ'))
    T1=typ(Ys[E+1]); Z = u[T1]*(T*Z/u[T] + (12*Yt+8 if T==4 else 16*Yt+24))
    E+=1
