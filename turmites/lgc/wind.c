// ./wind RULE T : вектор M=(mx,my) — модуляции (-1)^x, (-1)^y доли чёрных — в 16 секторах кольца u∈[0.2,0.7]; индекс (обмотка) и проекции на радиальное/повёрнутое
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 4096
static uint8_t g[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y;
 for(long t=0;t<T;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y; if(x<2||y<2||x>N-3||y>N-3)break;}
 double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0,R=(x1-x0+y1-y0)/4.0; enum{S=16}; double n[S][4]={0},b[S][4]={0};
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy)/R; if(rr<0.2||rr>0.7)continue;
   int sec=((int)floor((atan2(dy,dx)+M_PI)/(2*M_PI)*S))%S; int sl=(i&1)+2*(j&1); n[sec][sl]++; b[sec][sl]+=g[(long)j*N+i];}
 double prev=0,tot=0,A=0,B=0,C=0,D=0,first=0; printf("L %d:",x1-x0);
 for(int k=0;k<=S;k++){int q=k%S;double rho[4];for(int l=0;l<4;l++)rho[l]=b[q][l]/n[q][l];
   double mx=rho[1]+rho[3]-rho[0]-rho[2], my=rho[2]+rho[3]-rho[0]-rho[1]; double ph=atan2(my,mx);
   if(k==0)first=ph; else {double dd=ph-prev; while(dd>M_PI)dd-=2*M_PI; while(dd<-M_PI)dd+=2*M_PI; tot+=dd;}
   prev=ph; if(k<S){double th=-M_PI+(q+0.5)*2*M_PI/S; A+=mx*cos(th)+my*sin(th); B+=-mx*cos(th)+my*sin(th); C+=hypot(mx,my);}}
 printf(" winding %+.2f  <|M|> %.3f  <M·(cos,sin)> %+.3f  <M·(-cos,sin)> %+.3f\n",tot/(2*M_PI),C/S,A/S,B/S);}
