# единицы слов на рёбрах: eunits.py FILE EDGE_MIN EDGE_MAX CELL0
# CELL0: номер клетки, съеденной на сдвиге 0 (клетка c <-> X_{c-CELL0}); показатели печатаются как X+d или X/2+d, X/4+d…
import sys
from ewords import word, compress
X = {6: 39}
Y = 38
# X_k из рекуррентности (rec.py): Y -> floor(5Y/2) (x4) | 3Y+2 (x6)
r = {7: 4, 8: 4}
k = 6
seqY = {6: 38}
rr = {}
def run(K=30):
    Y = 38; r1 = 4  # r_7
    ys = {6: 38}; rs = {7: 4}
    # правило: r_{k+2}=6 <=> r_{k+1}=4 и Y_k = ±1 mod 8
    for k in range(6, K):
        rk1 = rs[k + 1]
        Ynext = (5 * Y) // 2 if rk1 == 4 else 3 * Y + 2
        rs[k + 2] = 6 if (rk1 == 4 and Y % 8 in (1, 7)) else 4
        Y = Ynext; ys[k + 1] = Y
    return ys, rs
ys, rs = run()
def expr(n, Xc):
    best = None
    for name, base in (('X', Xc), ('X/2', Xc // 2), ('X/4', Xc // 4), ('X/8', Xc // 8), ('2X', 2 * Xc), ('X/16', Xc // 16)):
        d = n - base
        if best is None or abs(d) < abs(best[1]): best = (name, d)
    nm, d = best
    return nm if d == 0 else '%s%+d' % (nm, d)
def units(blocks):
    # период списка блоков
    n = len(blocks)
    for p in range(1, n + 1):
        if all(blocks[i] == blocks[i % p] for i in range(1, n - 1)): return blocks[:p], (n - 1) / p
    return blocks, 1
if __name__ == '__main__':
    fn = sys.argv[1]; e0, e1, c0 = map(int, sys.argv[2:5])
    for e in range(e1, e0 - 1, -1):
        cell = e  # ребро e = вход в клетку e слева
        k = cell - c0; Xc = ys.get(k, 0) + 1
        b = compress(word(fn, e), 80)
        u, m = units(b)
        s = ' '.join(t if r == 1 else '(%s)^[%s]' % (t, expr(r, Xc)) for t, r in u)
        print('ребро %d (клетка k=%d, X=%d, r_k+1=%s r_k+2=%s) единиц ~%.2f: %s' % (e, k, Xc, rs.get(k + 1), rs.get(k + 2), m, s))
