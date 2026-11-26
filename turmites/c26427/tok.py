# 26427, 20-е: слово ребра -> токены A(n,φ) (n букв a с ответами w/x попеременно, φ=0 — с w), AB(n) = (axbx)^n, прочие буквы.
import sys
def tok(w):
    out=[]; i=0; N=len(w)
    while i<N:
        if w.startswith('axbx',i):
            j=i
            while w.startswith('axbx',j): j+=4
            out.append('AB(%d)'%((j-i)//4)); i=j; continue
        if w[i]=='a' and i+1<N and w[i+1] in 'wx':
            ph=0 if w[i+1]=='w' else 1; j=i; exp=w[i+1]
            while j+1<N and w[j]=='a' and w[j+1]==exp and not w.startswith('axbx',j):
                j+=2; exp='x' if exp=='w' else 'w'
            out.append('A(%d,%d)'%((j-i)//2,ph)); i=j; continue
        out.append(w[i]); i+=1
    return out
if __name__=='__main__':
    for fn in sys.argv[1:]:
        t=tok(open(fn).read()); s=' '.join(t)
        print(fn.split('/')[-2:], len(t), s[:400])
