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
int *TS,*TN,*TC,*TW; int NS=R*NT*12; long long computed=0;
/* оракул: состояние s=(r*NT+t)*12+e, содержимое c -> сторона, новое s, новое c */
void oracle(int s,int b){ long long c=cv[b]; int r=s/(NT*12), t=(s/12)%NT, e=s%12; int i=0, m=MLO+r;
  for(long long it=0;;it++){ if(it>100000000){fprintf(stderr,"зацикл\n");exit(1);}
    int rr=m-MLO; if(rr<0||rr>=R){fprintf(stderr,"вылет из полосы s=%d c=%lld\n",s,c);exit(1);}
    int bit=rr*NT+t; int col=(c>>bit)&1; int ex=(e+OFF[t][col])%SIDES[t]; c^=1LL<<bit;
    const int*a=ADJ[t][ex]; t=a[0]; e=a[3]; int di=a[1], dj=a[2]; m+=di+dj; i+=di;
    if(i!=0){ int r2=m-MLO; if(r2<0||r2>=R){fprintf(stderr,"вылет при выходе\n");exit(1);}
      int idx=s*MC+b; TS[idx]=i>0; TN[idx]=(r2*NT+t)*12+e; TC[idx]=cid(c); TW[idx]=(int)(it+1); computed++; return; } } }
/* accel (20-е): ускоренная машина 26427. Настоящая машина до начала эпохи E0 (по умолч. 11), затем в каждой эпохе E
   клетки левее S = E+5 заменены источником — шаблоном нормального ребра §14 (вход клетки S, L = Y_{S-7}, приёмник typ(L)),
   который проверяет каждую букву, пришедшую слева. Клетки S и выше (верх, вход, весь хвост) — настоящий автомат с оракулом.
   Длина нижних рёбер (< S) — по формулам единиц. В конце эпохи: клетка S должна быть 4352 и источник — на границе единицы.
   ./accel E0 E1 : печатает по эпохе: E, Y_top, тип, t_начала_следующей, содержимое клеток E+5..E+10, проверки. */
typedef long long ll;
ll Ys[80]; ll Aend; int typ(ll Y){ return Y%5==2?6:4; }
/* генератор шаблона единицы: токены */
typedef struct { int kind; ll n; char ch; } Tok; /* kind 0: буква ch; 1: A(n) с фазой; 2: AB(n) */
Tok tk[40]; int ntk; ll Lsrc; int tsrc;
int ti; ll tj; int ph; /* позиция */
void mkunit(ll L,int t){ ntk=0; Lsrc=L; tsrc=t;
#define CH(c) tk[ntk++]=(Tok){0,0,c}
#define AA(n) tk[ntk++]=(Tok){1,n,0}
#define BB(n) tk[ntk++]=(Tok){2,n,0}
  CH('z');
  if(t==4){ AA(L); CH('c');CH('y'); AA(L); CH('c');CH('z'); BB(L); CH('c');CH('y'); BB(L); CH('c'); }
  else { AA(L); CH('c');CH('y'); AA(L+1); CH('c');CH('w');CH('b');CH('x');CH('b');CH('z'); AA(L); CH('c');CH('y'); AA(L+1); CH('c');CH('z');
         BB(L); CH('c');CH('y'); BB(L+1); CH('c'); }
  ti=0; tj=0; ph=0; }
ll units=0, csrc=0;
char nextch(void){ for(;;){ if(ti>=ntk){ ti=0; tj=0; ph=0; units++; }
    Tok*k=&tk[ti];
    if(k->kind==0){ ti++; tj=0; return k->ch; }
    if(k->kind==1){ if(tj>=2*k->n){ ti++; tj=0; continue; } ll j=tj++; if(j%2==0) return 'a'; char r=(ph%2==0)?'w':'x'; ph++; return r; }
    if(k->kind==2){ if(tj>=4*k->n){ ti++; tj=0; continue; } ll j=(tj++)%4; return "axbx"[j]; } } }
char LT(int q){ return q==147?'a':q==150?'b':q==219?'c':q==27?'w':q==60?'x':q==99?'y':q==132?'z':'?'; }
int QQ(char c){ return c=='a'?147:c=='b'?150:c=='c'?219:0; }
FILE*FO[64]; int main(int argc,char**argv){ int E0=argc>1?atoi(argv[1]):11, E1=argc>2?atoi(argv[2]):19; int DE=getenv("DUMPE")?atoi(getenv("DUMPE")):-1; const char*DD=getenv("DUMPD");
  Ys[3]=2; Ys[4]=5; for(int k=5;k<80;k++){ ll Y=Ys[k-1]; Ys[k]= typ(Y)==6? 3*Y+2 : (5*Y)/2; }
  setup(); decode(26427); cid(0);
  TS=malloc(sizeof(int)*(size_t)NS*MC); TN=malloc(sizeof(int)*(size_t)NS*MC); TC=malloc(sizeof(int)*(size_t)NS*MC); TW=malloc(sizeof(int)*(size_t)NS*MC);
  memset(TS,0xff,sizeof(int)*(size_t)NS*MC);
  int Lt=1<<12,O=8; int*tp=calloc(Lt,sizeof(int)); int k=O,q=150;
  /* настоящая машина до первого 219 через ребро E0+7 */
  ll t=0, AT=0;
  for(;;t++){ int b=tp[k]; int idx=q*MC+b; if(TS[idx]<0) oracle(q,b);
    int sd=TS[idx]; tp[k]=TC[idx]; q=TN[idx]; AT+=TW[idx]; int e=sd?k+1:k; k+= sd?1:-1;
    if(q==219 && sd && e==E0+7) break; }
  ll tstart=t+1; /* шаг с ответом 99 — начало эпохи E0 */
  ll Astart=AT; printf("E0=%d начало t=%lld T=%lld\n",E0,tstart,Astart); printf("лента:"); for(int x=0;x<=E0+14;x++) printf(" %d:%lld",x,cv[tp[x]]); printf("  головка %d q %d\n",k,q); fflush(stdout);
  for(int E=E0; E<E1; E++){ int S=E+5; ll Lx=Ys[S-7]; int tx=typ(Lx); mkunit(Lx,tx); units=0; csrc=0;
    ll n=0, bad=0, an=0; int done=0;
    while(!done){ int b=tp[k]; int idx=q*MC+b; if(TS[idx]<0) oracle(q,b);
      int sd=TS[idx]; tp[k]=TC[idx]; q=TN[idx]; an+=TW[idx]; int e=sd?k+1:k; k+= sd?1:-1; n++;
      if(E==DE && e>=S && e<64){ if(!FO[e]){char nm[300]; sprintf(nm,"%s/e%02d.txt",DD,e); FO[e]=fopen(nm,"w");} fputc(LT(q),FO[e]); }
      if(q==219 && sd && e==E+8){ done=1; break; }
      if(k==S-1){ char exp=nextch(); if(LT(q)!=exp){ bad++; if(bad<5) printf("  расхождение у источника: пришло %c, ждали %c (n=%lld)\n",LT(q),exp,n); }
        char em=nextch(); q=QQ(em); if(E==DE){ if(!FO[S]){char nm[300]; sprintf(nm,"%s/e%02d.txt",DD,S); FO[S]=fopen(nm,"w");} fputc(em,FO[S]); } if(!q){ printf("шаблон: ожидалась буква вправо, а %c\n",em); return 1; } if(em=='c') csrc++; k=S; n++; } }
    /* нижние рёбра */
    ll Ue=csrc, bottom=0; /* Ue = число c на ребре e+1 */
    for(int e=S-1;e>=10;e--){ ll L=Ys[e-7]; int te= e==10?4:typ(L); bottom += Ue*(te==4? 12*L+8 : 16*L+24); Ue*=te; }
    bottom += 2*24*Ue;
    ll len=n+bottom; ll tnext=tstart+len;
    /* 24-е: шаги муравья в клетках левее S — по формулам цены (antcell.py): на единицу правого ребра */
    { int unitb0=(ti==ntk); ll U=units+(unitb0?1:0), ab=0;
      for(int x=S-1;x>=10;x--){ ll L=Ys[x-7]; int tx= x==10?4:typ(L); int tr=typ(Ys[x-6]);
        ll f= tx==6? 161*L+192 : (tr==4? (263*L+108)/2 : 191*L+84); ab+=U*f; if(x==10) ab+=2512*U; /* клетки 7,8,9 на единицу правого ребра клетки 10 */ U*=tr; }
      Aend=Astart+an+ab; if(getenv("ADBG")) printf("  an=%lld ab=%lld\n",an,ab); }
    int unitb = (ti==ntk); /* источник выдал последнюю c единицы */
    printf("E=%d T_end=%lld Y_E=%lld x%d | S=%d L=%lld x%d единиц %lld (на границе %d) bad %lld | длина %lld конец t=%lld | клетки S..S+6:",
      E,Aend,Ys[E],typ(Ys[E]),S,Lx,tx,units+(unitb?1:0),unitb,bad,len,tnext);
    for(int x=S;x<=S+6;x++) printf(" %lld",cv[tp[x]]); printf("%s\n", cv[tp[S]]==4352?"":"  !!S не 4352"); fflush(stdout);
    if(E==DE){ for(int i=0;i<64;i++) if(FO[i]){fclose(FO[i]);FO[i]=0;} if(E1==DE+1) return 0; }
    tstart=tnext; Astart=Aend; } return 0; }
