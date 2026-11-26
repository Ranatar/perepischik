// ./firstv RULE T0 T1 : первые входы в новые клетки на [T0,T1): <e·n̂> (геометрия geo.h, центр — середина рамки на T0),
// доля |e·n̂|>0.5 (радиальные), средняя длина серий подряд идущих новых клеток (шагов без возврата в старое)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "geo.h"
#define N 8192
static uint8_t g[(long)N*N], vis[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]),T1=atol(a[3]); geo_init(); int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y; double cx=0,cy=0; double S=0,Sr=0; long n=0,runs=0,inrun=0,newn=0;
 for(long t=0;t<T1;t++){long p=(long)y*N+x;
  if(t==T0){cx=(X0+X1)/2.0;cy=(Y0+Y1)/2.0;}
  if(!vis[p]){vis[p]=1; if(t>=T0){double nx,ny; geo(x-cx,y-cy,&nx,&ny); double o=DX[d]*nx+DY[d]*ny; S+=o; if(fabs(o)>0.5)Sr++; n++; if(!inrun){runs++;inrun=1;} newn++;}}
  else inrun=0;
  int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y; if(x<2||y<2||x>N-3||y>N-3){printf("край\n");break;}}
 printf("%d [%ld,%ld) новых %ld  <e·n> %+.3f  радиальных %.2f  серий %ld, средняя серия %.1f, L %d\n",r,T0,T1,n,S/n,Sr/n,runs,(double)newn/runs,X1-X0);}
