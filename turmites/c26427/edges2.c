/* слова на рёбрах ленты 26427 за эпоху.
   ./edges TABLE T0 T1 > out : машина по полной таблице (s c side ns nc), с пустой ленты, состояние 150, клетка O.
   На отрезке шагов [T0,T1) печатает каждое пересечение ребра между клетками x-1|x в виде "x буква",
   буква = состояние, с которым головка входит в соседнюю клетку (147/150/219 — вправо, 27/60/99/132 — влево).
   В конце — граница хвоста (первая клетка самого правого отрезка из цикла A) в stderr. */
#include <stdio.h>
#include <stdlib.h>
#define MS 256
#define MCN 600
long long cv[MCN]; int ncv=0;
int cid(long long c){ for(int i=0;i<ncv;i++) if(cv[i]==c) return i; cv[ncv]=c; return ncv++; }
int TS[MS][MCN], TN[MS][MCN], TC[MS][MCN];
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); long long T0=atoll(argv[2]), T1=atoll(argv[3]); int XMIN=argc>4?atoi(argv[4]):0; long long PT=argc>5?atoll(argv[5]):-1; int PC=argc>6?atoi(argv[6]):0; long long PV=argc>7?atoll(argv[7]):0;
  for(int s=0;s<MS;s++) for(int b=0;b<MCN;b++) TS[s][b]=-1;
  cid(0); long long s,c,side,ns,nc;
  while(fscanf(f,"%lld %lld %lld %lld %lld",&s,&c,&side,&ns,&nc)==5){ int b=cid(c); TS[s][b]=side; TN[s][b]=ns; TC[s][b]=cid(nc); }
  int L=1<<12, O=8; int*tp=calloc(L,sizeof(int)); int k=O, q=150;
  for(long long n=0;n<T1;n++){ if(n==T0){ fprintf(stderr,"tape"); for(int x=0;x<40;x++) fprintf(stderr," %lld",cv[tp[x]]); fprintf(stderr,"\n"); } if(n==PT){ tp[PC]=cid(PV); fprintf(stderr,"подмена клетки %d на %lld\n",PC,PV);} int b=tp[k];
    if(TS[q][b]<0){ fprintf(stderr,"нет перехода s=%d c=%lld n=%lld\n",q,cv[b],n); return 1; }
    int sd=TS[q][b]; tp[k]=TC[q][b]; q=TN[q][b];
    if(n>=T0 && (sd? k+1 : k)>=XMIN) printf("%d %d\n", sd? k+1 : k, q);   /* ребро (k|k+1) обозначаем k+1, (k-1|k) — k */
    k+= sd?1:-1; }
  /* граница: цикл A */
  long long A[20]={4096,2240,6336,2112,2084,6180,228,4324,100,32,4128,2272,6368,2144,2052,6148,196,4292,68,0};
  int hi=L-1; while(hi>0 && tp[hi]==0) hi--; int bd=hi;
  while(bd>0){ int inA=0; for(int i=0;i<20;i++) if(cv[tp[bd-1]]==A[i]) inA=1; if(!inA) break; bd--; }
  fprintf(stderr,"hi %d bd %d\n",hi,bd); return 0; }
