// ./vrefl CODE E0 LOG2N : вант; для каждого шага на новую плитку — вернулся ли следующим шагом на посещённую; распределение длины серий новых
#include <stdio.h>
#include <stdlib.h>
#include TILING
static int OFF[NT][2], NCL, CLS[NT], CLN[NT];
static void setup(void){ NCL=0; for(int t=0;t<NT;t++){ int k=-1; for(int u=0;u<t;u++) if(SIDES[u]==SIDES[t]){k=CLS[u];break;}
  if(k<0){k=NCL++; CLN[k]=SIDES[t];} CLS[t]=k; } }
static void decode(long long code){ int o[8][2]; for(int k=0;k<NCL;k++){o[k][0]=code%CLN[k]; code/=CLN[k]; o[k][1]=code%CLN[k]; code/=CLN[k];}
  for(int t=0;t<NT;t++){OFF[t][0]=o[CLS[t]][0]; OFF[t][1]=o[CLS[t]][1];} }
#define L 2048
int main(int argc,char**argv){ setup(); long long code=atoll(argv[1]); int e=atoi(argv[2]); long long N=1LL<<atoi(argv[3]); decode(code);
  unsigned char*f=calloc((size_t)L*L*NT,1); int t=getenv("VT_T")?atoi(getenv("VT_T")):0,i=L/2,j=L/2; long newv=0,back=0,run=0,hist[8]={0},nt[NT]={0};
  for(long long n=0;n<N;n++){ size_t p=((size_t)j*L+i)*NT+t; int c=f[p]&1; int isnew=!(f[p]&2); f[p]|=2;
    if(isnew){newv++;run++;nt[t]++;} else if(run){int b=run>7?7:run; hist[b]++; if(run==1&&n>1)back++; run=0;}
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; if(i<2||j<2||i>=L-2||j>=L-2)break;}
  long runs=0; for(int b=1;b<8;b++)runs+=hist[b];
  printf("%lld tiles %ld runs %ld single %.3f  runs≥4 %.3f  new per run %.2f\n",code,newv,runs,(double)hist[1]/runs,(double)(hist[4]+hist[5]+hist[6]+hist[7])/runs,(double)newv/runs); }
