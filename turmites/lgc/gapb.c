// ./gapb RULE T1 DLO DHI : для клеток с глубиной δ∈[DLO,DHI] (на момент T1) — радиальная составляющая входа за окно [T1/2,T1]
// по log2 промежутка до следующего захода в ту же клетку (последний — отдельно). Два прогона: глубина, затем окно.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "geo.h"
#define N 4096
static uint8_t g[(long)N*N], vis[(long)N*N]; static int16_t dep[(long)N*N]; static int q[(long)N*N]; static long lt[(long)N*N]; static float lr[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int wc[4],tn[4],ns[4];
int main(int c,char**a){int r=atoi(a[1]);long T1=atol(a[2]);int DLO=atoi(a[3]),DHI=atoi(a[4]); geo_init();
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y;
 for(long t=0;t<T1;t++){long p=(long)y*N+x; vis[p]=1; int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y;}
 {static uint8_t ext[(long)N*N]; long h=0,tl=0; for(long i=0;i<(long)N*N;i++)dep[i]=-1;
 for(int j=Y0-1;j<=Y1+1;j++)for(int i=X0-1;i<=X1+1;i++){if(j==Y0-1||j==Y1+1||i==X0-1||i==X1+1){long p=(long)j*N+i;ext[p]=1;q[tl++]=p;}}
 while(h<tl){long p=q[h++]; int i=p%N,j=p/N; for(int k=0;k<4;k++){int ii=i+DX[k],jj=j+DY[k]; if(ii<X0-1||ii>X1+1||jj<Y0-1||jj>Y1+1)continue; long pp=(long)jj*N+ii; if(!vis[pp]&&!ext[pp]){ext[pp]=1;q[tl++]=pp;}}}
 for(long k=0;k<tl;k++)dep[q[k]]=0; long qh=0,qt=tl;
 while(qh<qt){long p=q[qh++]; int i=p%N,j=p/N; for(int k=0;k<4;k++){int ii=i+DX[k],jj=j+DY[k]; if(ii<X0-1||ii>X1+1||jj<Y0-1||jj>Y1+1)continue; long pp=(long)jj*N+ii; if(dep[pp]<0){dep[pp]=dep[p]+1;q[qt++]=pp;}}}}
 double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0;
 for(long i=0;i<(long)N*N;i++){g[i]=0;lt[i]=-1;} x=N/2;y=N/2;d=0;s=0; double A[64]={0}; long C[64]={0};
 for(long t=0;t<T1;t++){long p=(long)y*N+x;
  if(t>=T1/2&&dep[p]>=DLO&&dep[p]<=DHI){double nx,ny; geo(x-cx,y-cy,&nx,&ny); double o=DX[d]*nx+DY[d]*ny;
    if(lt[p]>=0){int b=63-__builtin_clzl(t-lt[p]); A[b]+=lr[p];C[b]++;} lt[p]=t; lr[p]=o;}
  int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];}
 double AL=0; long CL=0; for(long i=0;i<(long)N*N;i++)if(lt[i]>=0){AL+=lr[i];CL++;}
 double At=AL; long Ct=CL; for(int b=0;b<64;b++){At+=A[b];Ct+=C[b];}
 printf("%d T %ld δ %d-%d: все входы %+.4f (%ld), последние %+.4f (%ld)\n",r,T1,DLO,DHI,At/Ct,Ct,AL/CL,CL);
 for(int b=0;b<64;b++)if(C[b]>100)printf("  промежуток 2^%d: %+.4f  доля %.3f\n",b,A[b]/C[b],(double)C[b]/Ct);}
