/* 24-е: машина 26427 с весами — сколько шагов муравья занимает каждый переход клетки (оракул считает it+1).
   ./anttime NMACH : печатает по каждому сдвигу границы-события (219 вправо через новое ребро) и по каждой новой
   правой клетке: машинное t, муравьиное T, чёрных плиток. В конце — то же для контроля.
   Режим 2: ./anttime NMACH E0 E1 — по эпохам E0..E1 (концы как в accel: 219 вправо через ребро E+8) печатает
   муравьиную длину эпохи и вклад каждой клетки x (сумма весов переходов в клетке x). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../tile/t4612.h"
static int OFF[NT][2], NCL, CLS[NT], CLN[NT];
static void setup(void){ NCL=0; for(int t=0;t<NT;t++){ int k=-1; for(int u=0;u<t;u++) if(SIDES[u]==SIDES[t]){k=CLS[u];break;}
  if(k<0){k=NCL++; CLN[k]=SIDES[t];} CLS[t]=k; } }
static void decode(long long code){ int o[8][2]; for(int k=0;k<NCL;k++){o[k][0]=code%CLN[k]; code/=CLN[k]; o[k][1]=code%CLN[k]; code/=CLN[k];}
  for(int t=0;t<NT;t++){OFF[t][0]=o[CLS[t]][0]; OFF[t][1]=o[CLS[t]][1];} }
#define MLO (-2)
#define R 4
#define MC 50000
long long cv[MC]; int ncv=0;
#define HS (1<<20)
long long hkey[HS]; int hval[HS];
int cid(long long c){ unsigned h=(unsigned)((unsigned long long)(c+1)*11400714819323198485ull>>44)%HS;
  while(hkey[h]){ if(hkey[h]==c+1) return hval[h]; h=(h+1)%HS; } if(ncv>=MC){fprintf(stderr,"MC\n");exit(1);} hkey[h]=c+1; hval[h]=ncv; cv[ncv]=c; return ncv++; }
int *TS,*TN,*TC,*TW; int NS=R*NT*12;
void oracle(int s,int b){ long long c=cv[b]; int r=s/(NT*12), t=(s/12)%NT, e=s%12; int i=0, m=MLO+r;
  for(long long it=0;;it++){ if(it>100000000){fprintf(stderr,"зацикл\n");exit(1);}
    int rr=m-MLO; if(rr<0||rr>=R){fprintf(stderr,"вылет из полосы\n");exit(1);}
    int bit=rr*NT+t; int col=(c>>bit)&1; int ex=(e+OFF[t][col])%SIDES[t]; c^=1LL<<bit;
    const int*a=ADJ[t][ex]; t=a[0]; e=a[3]; int di=a[1], dj=a[2]; m+=di+dj; i+=di;
    if(i!=0){ int r2=m-MLO; if(r2<0||r2>=R){fprintf(stderr,"вылет при выходе\n");exit(1);}
      int idx=s*MC+b; TS[idx]=i>0; TN[idx]=(r2*NT+t)*12+e; TC[idx]=cid(c); TW[idx]=(int)(it+1); return; } } }
int main(int argc,char**argv){ long long N=atoll(argv[1]); int E0=argc>2?atoi(argv[2]):-1, E1=argc>3?atoi(argv[3]):-1;
  setup(); decode(26427); cid(0);
  TS=malloc(sizeof(int)*(size_t)NS*MC); TN=malloc(sizeof(int)*(size_t)NS*MC); TC=malloc(sizeof(int)*(size_t)NS*MC); TW=malloc(sizeof(int)*(size_t)NS*MC);
  memset(TS,0xff,sizeof(int)*(size_t)NS*MC);
  int Lt=1<<12,O=8; int*tp=calloc(Lt,sizeof(int)); int k=O,q=150, kmax=O;
  long long T=0; static long long cost[4096], ncr[4096], nc[4096];
  int E=E0;
  for(long long t=0;t<N;t++){ int b=tp[k]; int idx=q*MC+b; if(TS[idx]<0) oracle(q,b);
    int sd=TS[idx]; tp[k]=TC[idx]; q=TN[idx]; T+=TW[idx]; if(E0>=0) cost[k]+=TW[idx];
    int e=sd?k+1:k; k+= sd?1:-1; if(E0>=0){ ncr[e]++; if(q==219&&sd) nc[e]++; }
    if(E0<0){ if(k>kmax){ kmax=k; long long bl=0; for(int x=0;x<Lt;x++) bl+=__builtin_popcountll(cv[tp[x]]); printf("new %d t %lld T %lld black %lld\n",k,t+1,T,bl); fflush(stdout);} }
    else if(q==219 && sd && e==E+8){ /* конец эпохи E */
      if(E>E0){ long long bl=0; for(int x=0;x<Lt;x++) bl+=__builtin_popcountll(cv[tp[x]]); printf("E=%d tend %lld Tend %lld black %lld |",E,t+1,T,bl); for(int x=7;x<=E+12;x++) printf(" %d:%lld/%lld/%lld",x,cost[x],ncr[x],nc[x]); printf("\n"); fflush(stdout); }
      memset(cost,0,sizeof cost); memset(ncr,0,sizeof ncr); memset(nc,0,sizeof nc); E++; if(E>E1) return 0; } }
  return 0; }
