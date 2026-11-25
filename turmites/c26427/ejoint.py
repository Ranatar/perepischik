# совместная трасса клетки C: события на рёбрах C (слева) и C+1 (справа) в порядке времени, сжатая
# буквы слева заглавные-нет: левое ребро — a b c (вход), w x y z (выход); правое ребро — A B C (выход вправо), W X Y Z (ответ)
import sys
from ewords import compress
fn, C = sys.argv[1], int(sys.argv[2]); lim = int(sys.argv[3]) if len(sys.argv) > 3 else 10**9
L = {147: 'a', 150: 'b', 219: 'c', 27: 'w', 60: 'x', 99: 'y', 132: 'z'}
s = []
for l in open(fn):
    x, q = l.split(); x = int(x)
    if x == C: s.append(L[int(q)])
    elif x == C + 1: s.append(L[int(q)].upper())
    if len(s) >= lim: break
w = ''.join(s)
print(' '.join(t if r == 1 else '(%s)^%d' % (t, r) for t, r in compress(w, 40)))
