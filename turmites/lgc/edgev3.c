// ./edgev RULE T1 : в момент T1 для клеток с глубиной δ (BFS до непосещённой, 4-связно) = 1..DMAX:
// (глубина — от внешней пустоты, залитой от рамки; внутренние дырки не считаются краем) по числу посещений n (1,2,3,4-7,8-15,16+): доля клеток и <e_last·n̂>. Геометрия geo.h, центр — середина рамки.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "geo.h"
#define N 4096
static uint8_t g[(long)N*N], ld[(long)N*N]; static uint32_t cnt[(long)N*N], rc[(long)N*N]; static int16_t dep[(long)N*N]; static int q[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T1=atol(a[2]); geo_init(); int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y;
 for(long t=0;t<T1;t++){long p=(long)y*N+x; ld[p]=d; if(cnt[p]<4000000000u)cnt[p]++; if(t>=T1-T1/16&&rc[p]<4000000000u)rc[p]++; int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y;}
 long qh=0,qt=0; for(long i=0;i<(long)N*N;i++){dep[i]=-1;}
 {static uint8_t ext[(long)N*N]; long h=0,tl=0; for(int j=Y0-1;j<=Y1+1;j++)for(int i=X0-1;i<=X1+1;i++){if(j==Y0-1||j==Y1+1||i==X0-1||i==X1+1){long p=(long)j*N+i;ext[p]=1;q[tl++]=p;}}
  while(h<tl){long p=q[h++]; int i=p%N,j=p/N; for(int k=0;k<4;k++){int ii=i+DX[k],jj=j+DY[k]; if(ii<X0-1||ii>X1+1||jj<Y0-1||jj>Y1+1)continue; long pp=(long)jj*N+ii; if(!cnt[pp]&&!ext[pp]){ext[pp]=1;q[tl++]=pp;}}}
  for(long k=0;k<tl;k++){dep[q[k]]=0;} qt=tl;}
 while(qh<qt){long p=q[qh++]; int i=p%N,j=p/N; for(int k=0;k<4;k++){int ii=i+DX[k],jj=j+DY[k]; if(ii<X0-1||ii>X1+1||jj<Y0-1||jj>Y1+1)continue; long pp=(long)jj*N+ii; if(dep[pp]<0){dep[pp]=dep[p]+1;q[qt++]=pp;}}}
 double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0; enum{D=8,B=6}; double A[D+1][B]={{0}}; long C[D+1][B]={{0}};
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){long p=(long)j*N+i; if(!cnt[p])continue; int dd=dep[p]; if(dd<1)continue; if(dd>D)dd=D;
  uint32_t n=cnt[p]; int b=n==1?0:n==2?1:n==3?2:n<8?3:n<16?4:5; double nx,ny; geo(i-cx,j-cy,&nx,&ny); A[dd][b]+=DX[ld[p]]*nx+DY[ld[p]]*ny; C[dd][b]++;}
 printf("%d T %ld L %d   столбцы n = 1 | 2 | 3 | 4-7 | 8-15 | 16+   (доля, <e·n>)\n",r,T1,X1-X0);
 for(int dd=1;dd<=D;dd++){long tot=0; double at=0; for(int b=0;b<B;b++){tot+=C[dd][b];at+=A[dd][b];} printf("δ%s%d  все %+.3f  ",dd==D?"≥":"=",dd,at/tot);
  for(int b=0;b<B;b++)printf("| %.2f %+.2f ",(double)C[dd][b]/tot,C[dd][b]?A[dd][b]/C[dd][b]:0); printf("\n");} printf("δ: пребывание за [15T/16,T] на клетку (отн. к δ 30-40) | <e·n>\n"); enum{DM=41}; double R[DM]={0},E[DM]={0}; long K[DM]={0};
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){long p=(long)j*N+i; if(!cnt[p])continue; int dd=dep[p]; if(dd<1||dd>=DM)continue; double nx,ny; geo(i-cx,j-cy,&nx,&ny); R[dd]+=rc[p]; E[dd]+=DX[ld[p]]*nx+DY[ld[p]]*ny; K[dd]++;}
 double ref=0; long kr=0; for(int dd=30;dd<DM;dd++){ref+=R[dd];kr+=K[dd];} ref/=kr;
 for(int dd=1;dd<DM;dd++) if(K[dd]) printf("%d %.4f %+.3f\n",dd,R[dd]/K[dd]/ref,E[dd]/K[dd]); }
