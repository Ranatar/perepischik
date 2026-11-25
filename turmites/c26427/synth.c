#ifndef CKM
#define CKM ((1LL<<32)-1)
#endif
/* машина 26427 с достройкой таблицы на лету: переход клетки считается муравьём внутри столбца.
   ./tmsim2 N [EVERY] : печатает ленту (id содержимых) при каждой новой клетке справа; ids2.txt — id -> содержимое */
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
int *TS,*TN,*TC; int NS=R*NT*12; long long computed=0;
/* оракул: состояние s=(r*NT+t)*12+e, содержимое c -> сторона, новое s, новое c */
void oracle(int s,int b){ long long c=cv[b]; int r=s/(NT*12), t=(s/12)%NT, e=s%12; int i=0, m=MLO+r;
  for(long long it=0;;it++){ if(it>100000000){fprintf(stderr,"зацикл\n");exit(1);}
    int rr=m-MLO; if(rr<0||rr>=R){fprintf(stderr,"вылет из полосы s=%d c=%lld\n",s,c);exit(1);}
    int bit=rr*NT+t; int col=(c>>bit)&1; int ex=(e+OFF[t][col])%SIDES[t]; c^=1LL<<bit;
    const int*a=ADJ[t][ex]; t=a[0]; e=a[3]; int di=a[1], dj=a[2]; m+=di+dj; i+=di;
    if(i!=0){ int r2=m-MLO; if(r2<0||r2>=R){fprintf(stderr,"вылет при выходе\n");exit(1);}
      int idx=s*MC+b; TS[idx]=i>0; TN[idx]=(r2*NT+t)*12+e; TC[idx]=cid(c); computed++; return; } } }
/* synth: настоящая машина до T0, затем клетки левее S заменены источником.
   ./synth T0 S n NSTEPS DIR [m] : источник шлёт сегменты A (a^n c) и AB ((ab)^n c); по ответу на c:
   y — тот же вид, z — сменить вид, w (в A) — "b b" и снова A. m>0: длины сегментов чередуются n, n+m.
   Пишет слово каждого ребра (x-1|x) в DIR/eXX.txt (a=147 b=150 c=219 w=27 x=60 y=99 z=132). */
FILE*FO[1<<16]; long long CN[1<<16],CC[1<<16],CA[1<<16],CB[1<<16]; int everc[1<<16];
char L(int q){ return q==147?'a':q==150?'b':q==219?'c':q==27?'w':q==60?'x':q==99?'y':q==132?'z':'?'; }
int main(int argc,char**argv){ long long T0=atoll(argv[1]); int S=atoi(argv[2]), n=atoi(argv[3]); long long NST=atoll(argv[4]); const char*D=argv[5]; int mm=argc>6?atoi(argv[6]):0; int EM=argc>7?atoi(argv[7]):19; for(int f=0;f<EM;f++) everc[f]=1;
  setup(); decode(26427); cid(0);
  TS=malloc(sizeof(int)*(size_t)NS*MC); TN=malloc(sizeof(int)*(size_t)NS*MC); TC=malloc(sizeof(int)*(size_t)NS*MC);
  memset(TS,0xff,sizeof(int)*(size_t)NS*MC);
  int Lt=1<<16,O=8; int*tp=calloc(Lt,sizeof(int)); int k=O,q=150;
  /* источник */ int mode=1 /*0=A 1=AB*/, pos=0, len=n, segno=0, bb=0, after=1 /* ждём ответа на c */; long long bad=0, nsrc=0;
  for(long long t=0;t<T0+NST;t++){ int b=tp[k]; int idx=q*MC+b; if(TS[idx]<0) oracle(q,b);
    int sd=TS[idx]; tp[k]=TC[idx]; q=TN[idx]; int e=sd?k+1:k;
    if(t>=T0 && e>=S){ if(D[0]!='-'){ if(!FO[e]){char nm[300]; sprintf(nm,"%s/e%02d.txt",D,e); FO[e]=fopen(nm,"w");} fputc(L(q),FO[e]); }
      CN[e]++; if(q==219)CC[e]++; if(q==147)CA[e]++; if(q==150)CB[e]++;
      if(q==219 && sd && !everc[e]){ everc[e]=1; printf("EPOCH t=%lld entry=%d\n",t,e); for(int f=S;f<=e+12&&f<(1<<16);f++) if(CN[f]) printf(" %d len %lld c %lld a %lld b %lld\n",f,CN[f],CC[f],CA[f],CB[f]); fflush(stdout); memset(CN,0,sizeof CN); memset(CC,0,sizeof CC); memset(CA,0,sizeof CA); memset(CB,0,sizeof CB);} }
    k+= sd?1:-1;
    if(t>=T0 && k==S-1){ /* ответ пришёл в источник: q — ответ; решаем следующую букву */
      char r=L(q); int nq;
      if(bb==1){ nq=150; bb=2; if(r!='x') bad++; }
      else if(bb==2){ if(r!='z') bad++; bb=0; mode=0; pos=0; segno++; len=n+((mm&&(segno&1))?mm:0); nq=147; }
      else if(after){ after=0;
        if(r=='y'){ } else if(r=='z'){ mode^=1; } else if(r=='w'){ if(mode!=0) bad++; bb=1; nq=150; goto emit; } else bad++;
        pos=0; segno++; len=n+((mm&&(segno&1))?mm:0); nq=147; }
      else { /* внутри сегмента */
        if(mode==0){ nq = (pos<len)?147:219; }
        else { nq = (pos<2*len)? ((pos&1)?150:147) : 219; }
      }
      if(!bb && !after){ if(nq==219) after=1; else pos++; }
      emit:
      nsrc++; q=nq; if(FO[S]) fputc(L(q),FO[S]); CN[S]++; if(q==219)CC[S]++; if(q==147)CA[S]++; if(q==150)CB[S]++; k=S; } }
  for(int i=0;i<(1<<16);i++) if(FO[i]) fclose(FO[i]);
  int hi=Lt-1; while(hi>0&&tp[hi]==0)hi--;
  fprintf(stderr,"src %lld bad %lld hi %d\n",nsrc,bad,hi); return 0; }
