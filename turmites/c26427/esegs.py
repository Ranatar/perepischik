# слово ребра режется по буквам c (219): сегмент = ответ на c (y/z) + сжатое содержимое; затем период последовательности сегментов
import sys
from ewords import word, compress
from eunits import ys, rs, expr
def segs(w):
    parts = w.split('c'); return parts  # parts[0] — до первого c
def fmt(p, Xc):
    if not p: return '∅'
    b = compress(p, 16)
    return ' '.join(t if r == 1 else '(%s)^[%s]' % (t, expr(r, Xc)) for t, r in b)
def period(lst):
    n = len(lst)
    for p in range(1, n + 1):
        if all(lst[i] == lst[i - p] for i in range(p, n)): return p
fn = sys.argv[1]; e0, e1, c0 = map(int, sys.argv[2:5])
for e in range(e1, e0 - 1, -1):
    k = e - c0; Xc = ys.get(k, 0) + 1
    P = segs(word(fn, e)); F = [fmt(p, Xc) for p in P]
    body = F[1:-1] if len(F) > 2 else F
    p = period(body) if body else 0
    print('ребро %d k=%d X=%d r(k+1..k+3)=%s,%s,%s: сегментов %d, период %d, повторов %.2f' % (e, k, Xc, rs.get(k+1), rs.get(k+2), rs.get(k+3), len(P), p, len(body)/p if p else 0))
    print('   начало:', F[0], '| конец:', F[-1])
    print('   ' + ' ‖ '.join(body[:p]))
