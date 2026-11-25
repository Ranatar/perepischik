# сжатие слов на рёбрах (вывод edges): ewords.py FILE EDGE [PMAX]
# буквы: 147=a 150=b 219=c (вправо), 27=w 60=x 99=y 132=z (влево). Слово режется на блоки (единица)^n жадно.
import sys
L = {147: 'a', 150: 'b', 219: 'c', 27: 'w', 60: 'x', 99: 'y', 132: 'z'}
def word(fn, e):
    return ''.join(L[int(q)] for x, q in (l.split() for l in open(fn)) if int(x) == e)
def compress(w, pmax=64):
    out = []; i = 0; n = len(w)
    while i < n:
        best = (1, 1, 1)  # (покрытие, p, повторы)
        for p in range(1, pmax + 1):
            if i + 2 * p > n: break
            u = w[i:i + p]; r = 1
            while w[i + r * p:i + (r + 1) * p] == u: r += 1
            if r >= 2 and p * r > best[0] * (1 if best[2] > 1 else 0) + 0 and p * r > best[0]:
                best = (p * r, p, r)
        cov, p, r = best
        if r >= 2: out.append((w[i:i + p], r)); i += p * r
        else:
            if out and out[-1][1] == 1: out[-1] = (out[-1][0] + w[i], 1)
            else: out.append((w[i], 1))
            i += 1
    return out
def show(blocks):
    return ' '.join(u if r == 1 else '(%s)^%d' % (u, r) for u, r in blocks)
if __name__ == '__main__':
    fn, e = sys.argv[1], int(sys.argv[2]); pmax = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    w = word(fn, e); b = compress(w, pmax)
    print('ребро', e, 'длина', len(w), 'блоков', len(b)); print(show(b))
