# 26427, 19-е: отображение Y -> 3Y+2 при Y ≡ 2 (mod 5), иначе floor(5Y/2); Y_6 = 38 (дно: Y_3 = 2, Y_4 = 5, Y_5 = 12).
# Сравнение со старым правилом (17-го/18-го: Y mod 20 in {2,17}) и статистика.
import sys, math
N = int(sys.argv[1]) if len(sys.argv) > 1 else 20000
def new(Y): return 3*Y+2 if Y % 5 == 2 else (5*Y)//2
def old(Y): return 3*Y+2 if Y % 20 in (2, 17) else (5*Y)//2
Y = Z = 38; k = 6; first = None; seq = []
while k < 40:
    t = 6 if Y % 5 == 2 else 4; seq.append((k, Y, t))
    if first is None and new(Y) != old(Z): first = k
    Y, Z = new(Y), old(Z); k += 1
print('первое расхождение со старым правилом: после клетки k =', first)
for k, Y, t in seq[:22]: print(' k=%d Y=%d ×%d' % (k, Y, t))
Y = 38; n4 = n6 = n46 = 0; prev = 4; L0 = 0; odd4 = 0
for i in range(N):
    t = 6 if Y % 5 == 2 else 4
    if t == 6: n6 += 1
    else:
        n4 += 1; odd4 += Y % 2
    Y = new(Y)
print('шагов', N, 'доля ×6', n6/N, 'P(6|4)=', n6/n4, 'доля нечётных среди ×4', odd4/n4)
print('средний множитель на клетку: ', math.exp((math.log(Y)-math.log(38))/N), ' (предск. при p=1/2: ', math.exp((2*math.log(2.5)+math.log(3))/3), ')')
