// ./outside RULE TAB T0 LOG2T1 MODE : пятно до T0; затем клетки вне пятна (не посещённые) — MODE 0: оставить белыми, 1: случайная карта входов;
// дальше 2^LOG2T1 шагов: в моменты 2^k — rms расстояние муравья от центра пятна и сколько посещено новых клеток вне старого пятна
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N], v[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x2545F4914F6CDD1DULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[3]);int K=atoi(a[4]);int MODE=atoi(a[5]); if(a[6])st^=atoll(a[6])*0x9E3779B97F4A7C15ULL;
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 FILE*f=fopen(a[2],"r"); int n0; if(fscanf(f,"%d",&n0)!=1)return 1; int TX[16],TY[16],TD[16],TC[16],TS[16]; double TW[16];
 for(int i=0;i<n0;i++)if(fscanf(f,"%d %d %d %lf %d %d",&TX[i],&TY[i],&TD[i],&TW[i],&TC[i],&TS[i])!=6)return 1; fclose(f);
 double pb[2][2]; for(int xp=0;xp<2;xp++)for(int yp=0;yp<2;yp++){double W=0,B=0;for(int i=0;i<n0;i++)if(TX[i]==xp&&TY[i]==yp){W+=TW[i];if(TC[i])B+=TW[i];}pb[xp][yp]=B/W;}
 int x=N/2,y=N/2,d=0,s=0;
 for(long t=0;t<T0;t++){long p=(long)y*N+x;v[p]=1;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];}
 if(MODE==1)for(long i=0;i<(long)N*N;i++)if(!v[i]){int xx=i%N,yy=i/N;g[i]=rnd()<pb[xx&1][yy&1];}
 long nout=0; printf("mode %d:",MODE);
 for(long t=1;t<=(1L<<K);t++){long p=(long)y*N+x; if(!v[p]){v[p]=2;nout++;} int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<2||y<2||x>N-3||y>N-3){printf(" край на %ld",t);break;}
   if(!(t&(t-1))&&__builtin_ctzl(t)>=12&&!(__builtin_ctzl(t)&1))printf(" 2^%d:r=%.0f new=%ld",__builtin_ctzl(t),hypot(x-N/2,y-N/2),nout);}
 printf("\n");}
