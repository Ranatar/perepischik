# 26427, 19-е: шаблон слова нормального ребра зоны и сверка с выгрузкой edgesw (буква в букву).
# Единица = 'z' + тело; тело приёмника ×4 (вход постоянный L):  A(L) c y A(L) c z AB(L) c y AB(L) c
#                    приёмника ×6 (вход L, L+1 попеременно):  A(L) c y A(L+1) c w b x b z A(L) c y A(L+1) c z AB(L) c y AB(L+1) c
# A(n): n букв a с ответами w, x, w, x … (фаза ответов сквозная; за единицу чётное число a, поэтому каждая начинается с w);
# AB(n) = (axbx)^n.  egen.py DIR E — для эпохи E (верх ↔ Y_E, нормальные рёбра e10…E+6; ребро e ↔ Y_{e−7}, e10: L = 2, приёмник ×4).
import sys, os
def typ(Y): return 6 if Y % 5 == 2 else 4
def nxt(Y): return 3*Y+2 if typ(Y) == 6 else (5*Y)//2
Ys={3:2}; 
for k in range(4,60): Ys[k]=nxt(Ys[k-1]) if k>4 else 5
# у дна: Y_3 = 2 (клетка 10 — ×4 по входу от источника), Y_4 = 5, далее правило
for k in range(5,60): Ys[k]=nxt(Ys[k-1])
def A(n, ph):
    s=''.join('a'+('w' if (ph+i)%2==0 else 'x') for i in range(n)); return s, (ph+n)%2
def unit(L, t):
    ph=0; out='z'
    if t==4:
        s,ph=A(L,ph); out+=s+'cy'; s,ph=A(L,ph); out+=s+'cz'; out+='axbx'*L+'cy'+'axbx'*L+'c'
    else:
        s,ph=A(L,ph); out+=s+'cy'; s,ph=A(L+1,ph); out+=s+'cwbxbz'; s,ph=A(L,ph); out+=s+'cy'; s,ph=A(L+1,ph); out+=s+'cz'
        out+='axbx'*L+'cy'+'axbx'*(L+1)+'c'
    return out
D=sys.argv[1]; E=int(sys.argv[2])
words={}
for e in range(10,E+8):
    fn=os.path.join(D,'e%02d.txt'%e)
    words[e]=open(fn).read()
top=E+7; units={}
units[top-1]=words[top].count('c')
for e in range(top-1,9,-1):
    L=Ys[e-7]; t=4 if e==10 else typ(L)
    if e<top-1: units[e]=words[e+1].count('c')
    w=unit(L,t)*units[e]
    print('e%d L=%d ×%d единиц %d: %s' % (e, L, t, units[e], 'СОВПАЛО' if w==words[e] else 'нет (длина %d против %d, первое расхождение %d)' % (len(w), len(words[e]), next((i for i in range(min(len(w),len(words[e]))) if w[i]!=words[e][i]), -1))))
