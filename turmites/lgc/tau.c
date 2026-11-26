// ./tau RULE T0 T1 LAG : муравей при u в [0.4,0.8]; снос по радиусу за LAG шагов в зависимости от tau = сколько шагов назад он был в этой клетке (бины 2^k)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N]; static int64_t last[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
#define H (1<<17)
static int hx[H],hy[H],hk[H]; static double hcx[H],hcy[H];
int main(int argc,char**a){int r=atoi(a[1]);long T0=atol(a[2]),T1=atol(a[3]);int LAG=atoi(a[4]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 for(long i=0;i<(long)N*N;i++)last[i]=-1;
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y; double dr[40]={0},tg[40]={0}; long nn[40]={0},ntot=0;
 for(long t=0;t<=T1;t++){long p=(long)y*N+x;
  if(t>=T0){int j=t&(H-1);
   if(t-T0>=LAG){int i=(t-LAG)&(H-1); if(hk[i]>=0){double ex=hx[i]-hcx[i],ey=hy[i]-hcy[i],rr=hypot(ex,ey);double ddx=x-hx[i],ddy=y-hy[i];
     dr[hk[i]]+=(ddx*ex+ddy*ey)/rr; tg[hk[i]]+=(ex*ddy-ey*ddx)/rr; nn[hk[i]]++;}}
   double R=(x1-x0+y1-y0)/4.0,cx=(x0+x1)/2.0,cy=(y0+y1)/2.0,u=fmax(fabs(x-cx),fabs(y-cy))/R;
   hx[j]=x;hy[j]=y;hcx[j]=cx;hcy[j]=cy;hk[j]=-1;
   if(u>=0.4&&u<0.8){ntot++; long ta=last[p]<0?-1:t-last[p]; int k=ta<0?39:63-__builtin_clzl(ta); hk[j]=k;}
  }
  last[p]=t;
  int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 printf("L %d lag %d  n(u .4-.8) %ld\n",x1-x0,LAG,ntot);
 for(int k=0;k<40;k++)if(nn[k])printf("tau %s2^%-2d frac %.4f  drift/lag %+.5f  tang/lag %+.5f\n",k==39?"new ":"",k==39?0:k,nn[k]/(double)ntot,dr[k]/nn[k]/LAG,tg[k]/nn[k]/LAG);}
