# 26427: отображение одной переменной (18-е): Y -> 3Y+2 при Y mod 20 in {2,17}, иначе floor(5Y/2); Y_6 = 38.
# r_{k+1} = 6 ровно при Y_k mod 20 in {2,17}. Сверка с rec-правилом 17-го (две переменные) — на N эпохах.
import sys
N = int(sys.argv[1]) if len(sys.argv) > 1 else 3000
Y = 38; out = []
for k in range(6, 6 + 13):
    out.append((k, Y + 1, 6 if Y % 20 in (2, 17) else 4)); Y = 3 * Y + 2 if Y % 20 in (2, 17) else (5 * Y) // 2
print('k, X_k, r_{k+1}:', out)
Y = 38; Z = 38; r1 = 4; bad = 0
for it in range(N):
    r2 = 6 if (r1 == 4 and Z % 8 in (1, 7)) else 4
    Zn = (5 * Z) // 2 if r1 == 4 else 3 * Z + 2
    Yn = 3 * Y + 2 if Y % 20 in (2, 17) else (5 * Y) // 2
    bad += Yn != Zn; Y, Z, r1 = Yn, Zn, r2
print('расхождений с правилом 17-го на', N, 'эпохах:', bad)
