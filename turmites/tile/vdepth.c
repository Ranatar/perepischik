// ./vdepth CODE E0 LOG2T0 LOG2W LAG : вант; на T0 считаем глубину каждой посещённой плитки (шаги по смежности до непосещённой, BFS);
// затем 2^W шагов: средний сдвиг глубины за LAG вперёд/назад по начальной глубине, доля времени по глубинам и число плиток на глубине.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include TILING
static int OFF[NT][2], NCL, CLS[NT], CLN[NT];
static void setup(void){ NCL=0; for(int t=0;t<NT;t++){ int k=-1; for(int u=0;u<t;u++) if(SIDES[u]==SIDES[t]){k=CLS[u];break;}
  if(k<0){k=NCL++; CLN[k]=SIDES[t];} CLS[t]=k; } }
static void decode(long long code){ int o[8][2]; for(int k=0;k<NCL;k++){o[k][0]=code%CLN[k]; code/=CLN[k]; o[k][1]=code%CLN[k]; code/=CLN[k];}
  for(int t=0;t<NT;t++){OFF[t][0]=o[CLS[t]][0]; OFF[t][1]=o[CLS[t]][1];} }
#define L 1024
int main(int argc,char**argv){ setup(); long long code=atoll(argv[1]); int e=atoi(argv[2]); long long T0=1LL<<atoi(argv[3]), W=1LL<<atoi(argv[4]); int LAG=atoi(argv[5]); decode(code);
  size_t NN=(size_t)L*L*NT; unsigned char*f=calloc(NN,1); short*dep=malloc(NN*2); int*q=malloc(NN*4); short*pd=malloc(W*2);
  int t=getenv("VT_T")?atoi(getenv("VT_T")):0,i=L/2,j=L/2;
  for(long long n=0;n<T0;n++){ size_t p=((size_t)j*L+i)*NT+t; int c=f[p]&1; f[p]|=2;
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; }
  long qh=0,qt=0; for(size_t p=0;p<NN;p++){dep[p]=-1;}
  for(int jj=1;jj<L-1;jj++)for(int ii=1;ii<L-1;ii++)for(int tt=0;tt<NT;tt++){size_t p=((size_t)jj*L+ii)*NT+tt; if(f[p]&2)continue;
    int nb=0; for(int s=0;s<SIDES[tt];s++){const int*a=ADJ[tt][s]; size_t p2=((size_t)(jj+a[2])*L+ii+a[1])*NT+a[0]; if(f[p2]&2)nb=1;} if(nb){dep[p]=0;q[qt++]=p;}}
  int maxd=0; while(qh<qt){size_t p=q[qh++]; int tt=p%NT; long c2=p/NT; int ii=c2%L,jj=c2/L; for(int s=0;s<SIDES[tt];s++){const int*a=ADJ[tt][s]; int i2=ii+a[1],j2=jj+a[2]; if(i2<1||j2<1||i2>=L-1||j2>=L-1)continue; size_t p2=((size_t)j2*L+i2)*NT+a[0];
      if(dep[p2]<0&&(f[p2]&2)){dep[p2]=dep[p]+1; if(dep[p2]>maxd)maxd=dep[p2]; q[qt++]=p2;}}}
  long cnt[200]={0}; for(size_t p=0;p<NN;p++)if((f[p]&2)&&dep[p]>=0&&dep[p]<200)cnt[dep[p]]++;
  long nflip=0; if(getenv("SKIN")){int D=atoi(getenv("SKIN")); for(size_t p=0;p<NN;p++)if((f[p]&2)&&dep[p]>=(getenv("SKIN0")?atoi(getenv("SKIN0")):1)&&dep[p]<=D&&p%NT<3&&!(f[p]&1)){f[p]|=1;nflip++;}}
  long newt=0;
  for(long long n=0;n<W;n++){ size_t p=((size_t)j*L+i)*NT+t; int c=f[p]&1; pd[n]=dep[p]; if(!(f[p]&2)){f[p]|=2;newt++;}
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; }
  double F[200]={0},B[200]={0},C[200]={0},occ[200]={0}; long tot=0;
  for(long long k=0;k<W;k++){int d=pd[k]; if(d<0)continue; occ[d]++; tot++; if(k<LAG||k+LAG>=W)continue; if(pd[k+LAG]<0||pd[k-LAG]<0)continue; F[d]+=pd[k+LAG]-d; B[d]+=pd[k-LAG]-d; C[d]++;}
  printf("# %lld maxdepth %d lag %d flipped %ld new tiles in window %ld\n",code,maxd,LAG,nflip,newt);
  if(getenv("BLK")){ static double bk[200][NT],bn[200][NT]; for(size_t p=0;p<NN;p++)if((f[p]&2)&&dep[p]>=0&&dep[p]<200){int tt=p%NT; bk[dep[p]][tt]+=f[p]&1; bn[dep[p]][tt]++;}
    for(int d=1;d<=maxd&&d<200;d++){printf("blk depth %2d:",d); for(int tt=0;tt<NT;tt++)printf(" %.2f",bn[d][tt]?bk[d][tt]/bn[d][tt]:-1); printf("\n");} }
  for(int d=0;d<=maxd&&d<200;d++)if(C[d]>100)printf("depth %3d tiles %5ld time/tile %.2e fwd %+.2f bwd %+.2f\n",d,cnt[d],occ[d]/tot/cnt[d],F[d]/C[d],B[d]/C[d]); }
