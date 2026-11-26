// ./curd RULE T1 : входы за окно [15T/16,T] по глубине δ от края (на момент T): средние радиальная <e·n̂> и касательная <e·t̂> (t̂ — против часовой
// в экранных осях: t = (-ny, nx)) составляющие направления входа. Круг (geo.h), центр — середина рамки на 15T/16.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "geo.h"
#define N 4096
static uint8_t g[(long)N*N]; static uint32_t cnt[(long)N*N]; static float ar[(long)N*N], at[(long)N*N]; static uint32_t ac[(long)N*N]; static int16_t dep[(long)N*N]; static int q[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T1=atol(a[2]); geo_init(); int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y; double cx=0,cy=0; long TW=T1-T1/16;
 for(long t=0;t<T1;t++){long p=(long)y*N+x; if(t==TW){cx=(X0+X1)/2.0;cy=(Y0+Y1)/2.0;}
  if(t>=TW){double nx,ny; geo(x-cx,y-cy,&nx,&ny); ar[p]+=DX[d]*nx+DY[d]*ny; at[p]+=DX[d]*(-ny)+DY[d]*nx; ac[p]++;}
  cnt[p]=1; int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y;}
 static uint8_t ext[(long)N*N]; long h=0,tl=0; for(long i=0;i<(long)N*N;i++)dep[i]=-1;
 for(int j=Y0-1;j<=Y1+1;j++)for(int i=X0-1;i<=X1+1;i++){if(j==Y0-1||j==Y1+1||i==X0-1||i==X1+1){long p=(long)j*N+i;ext[p]=1;q[tl++]=p;}}
 while(h<tl){long p=q[h++]; int i=p%N,j=p/N; for(int k=0;k<4;k++){int ii=i+DX[k],jj=j+DY[k]; if(ii<X0-1||ii>X1+1||jj<Y0-1||jj>Y1+1)continue; long pp=(long)jj*N+ii; if(!cnt[pp]&&!ext[pp]){ext[pp]=1;q[tl++]=pp;}}}
 for(long k=0;k<tl;k++)dep[q[k]]=0; long qh=0,qt=tl;
 while(qh<qt){long p=q[qh++]; int i=p%N,j=p/N; for(int k=0;k<4;k++){int ii=i+DX[k],jj=j+DY[k]; if(ii<X0-1||ii>X1+1||jj<Y0-1||jj>Y1+1)continue; long pp=(long)jj*N+ii; if(dep[pp]<0){dep[pp]=dep[p]+1;q[qt++]=pp;}}}
 enum{DM=60}; double R[DM]={0},Tt[DM]={0}; double C[DM]={0};
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){long p=(long)j*N+i; int dd=dep[p]; if(dd<1||dd>=DM||!ac[p])continue; R[dd]+=ar[p];Tt[dd]+=at[p];C[dd]+=ac[p];}
 printf("%d T %ld L %d\n",r,T1,X1-X0); for(int lo=1;lo<DM-1;lo+=(lo<8?1:6)){int hi=lo<8?lo+1:lo+6; if(hi>DM)hi=DM; double a1=0,a2=0,cc=0; for(int dd=lo;dd<hi;dd++){a1+=R[dd];a2+=Tt[dd];cc+=C[dd];}
  if(cc)printf("δ %2d-%2d  входов %.0f  рад %+.4f  кас %+.4f\n",lo,hi-1,cc,a1/cc,a2/cc);}}
