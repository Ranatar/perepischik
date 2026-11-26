// ./inv RULE T : Sx = Σ c·(-1)^x, Sy = Σ c·(-1)^y, и x, y муравья, s, d — каждые T/20 шагов
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define N 2048
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0; long Sx=0,Sy=0,Sxy=0;
 for(long t=0;t<=T;t++){ if(t%(T/20)==0||t<12)printf("t %ld x %d y %d s %d d %d  Sx %ld Sy %ld Sxy %ld   x+2Sx %ld  y-2Sy %ld\n",t,x-N/2,y-N/2,s,d,Sx,Sy,Sxy,(x-N/2)+2*Sx,(y-N/2)-2*Sy);
  long p=(long)y*N+x;int e=s*2+g[p];int dc=wc[e]-g[p]; int sx=(x&1)?-1:1, sy=(y&1)?-1:1; Sx+=dc*sx; Sy+=dc*sy; Sxy+=dc*sx*sy;
  g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];}}
