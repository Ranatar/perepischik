// ./lastprof RULE T0 T1 K : K снимков; профиль <e_last·r̂> по относительному радиусу r/R (бины 0,1; R = полуширина рамки)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "geo.h"
#define N 4096
static uint8_t g[(long)N*N], ld[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]),T1=atol(a[3]);int K=atoi(a[4]); geo_init();int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 for(long i=0;i<(long)N*N;i++)ld[i]=255;
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y; long t=0; double A[12]={0},C[12]={0};
 for(int k=0;k<K;k++){long Tk=T0+(T1-T0)*k/(K>1?K-1:1);
  for(;t<Tk;t++){long p=(long)y*N+x; ld[p]=d; int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y;}
  double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0,R=0,nx,ny; for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){if(ld[(long)j*N+i]==255)continue; double q=geo(i-cx,j-cy,&nx,&ny); if(q>R)R=q;}
  for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){long p=(long)j*N+i;if(ld[p]==255)continue;double dx=i-cx,dy=j-cy,rr=geo(dx,dy,&nx,&ny);if(rr<3)continue;
    int b=(int)(10*rr/R); if(b>11)b=11; A[b]+=DX[ld[p]]*nx+DY[ld[p]]*ny; C[b]++;}
  if(k==K-1)printf("%d t %ld L %d:",r,Tk,X1-X0);}
 for(int b=0;b<12;b++)printf(" %+.3f",C[b]?A[b]/C[b]:0); printf("\n");}
