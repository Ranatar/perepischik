// ./profr RULE T0 T1 : плотность пребывания муравья по расстоянию r от центра рамки (бины 4 клетки), на единицу площади кольца
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]),T1=atol(a[3]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y; double h[200]={0};
 for(long t=0;t<=T1;t++){ if(t>=T0){double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0; int b=(int)(hypot(x-cx,y-cy)/4); if(b<200)h[b]++;}
  long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 double tot=T1-T0+1; printf("# L %d\n",x1-x0);
 for(int b=0;b<200;b++)if(h[b]>0){double area=M_PI*16*((b+1)*(b+1)-b*b); printf("%d %.3e\n",4*b+2,h[b]/tot/area);}}
