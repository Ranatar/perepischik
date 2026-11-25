# разбор слов рёбер после synth: для каждого ребра — длины сегментов (буквы a) и тип единиц (число A-сегментов)
# sana.py DIR [EMIN] [EMAX]
import sys, os, re, collections
D=sys.argv[1]; EMIN=int(sys.argv[2]) if len(sys.argv)>2 else 0; EMAX=int(sys.argv[3]) if len(sys.argv)>3 else 99
for e in range(EMIN,EMAX+1):
    fn=os.path.join(D,'e%02d.txt'%e)
    if not os.path.exists(fn): continue
    w=open(fn).read()
    # сегменты: от ответа на c до следующего c; вид — есть ли b
    segs=[]; i=w.find('c')
    if i<0: print(e,'нет c', len(w)); continue
    units=[]; cur=[]; mode=None
    while True:
        j=w.find('c',i+1)
        if j<0: break
        rep=w[i+1] if i+1<len(w) else '?'
        s=w[i+2:j] if rep in 'yz' else w[i+1:j]
        # стык cwbxbz — b перед A-сегментом
        if rep=='w':
            s=w[i+6:j]  # пропустить w b x b z
        na=s.count('a'); nb=s.count('b')
        kind='AB' if nb>=na/2 and nb>0 else 'A'
        segs.append((rep,kind,na))
        i=j
    # единицы: подряд A затем AB; тип = число A в группе
    typ=collections.Counter(); lens=collections.Counter(); runs=[]; ca=0; prev=None
    for rep,kind,na in segs:
        lens[(kind,na)]+=1
        if kind=='A':
            if prev=='AB' and ca: pass
            if prev=='AB': ca=0
            ca+=1
        else:
            if prev=='A': typ[ca]+=1
        prev=kind
    L=sorted(lens.items(), key=lambda x:-x[1])[:6]
    print('e%02d'%e, 'len', len(w), 'сегм', len(segs), 'A-в-единице', dict(typ), 'длины', L)
