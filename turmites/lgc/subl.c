// ./subl RULE T : после T шагов — доля чёрных на подрешётках (x mod 2, y mod 2) по 8 секторам угла и по кольцам u
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y;
 for(long t=0;t<T;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0,R=(x1-x0+y1-y0)/4.0; double n[8][4]={0},b[8][4]={0};
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy)/R; if(rr<0.2||rr>0.7)continue;
   int sec=((int)floor((atan2(dy,dx)+M_PI)/(2*M_PI)*8))&7; int sl=(i&1)+2*(j&1); n[sec][sl]++; b[sec][sl]+=g[(long)j*N+i];}
 printf("# L %d; сектор (угол от -pi), доли чёрных на (0,0) (1,0) (0,1) (1,1)\n",x1-x0);
 for(int k=0;k<8;k++){printf("sec %d ang %+4.0f:",k,-180+45*k+22.5);for(int l=0;l<4;l++)printf(" %.3f",b[k][l]/n[k][l]);printf("\n");}}
