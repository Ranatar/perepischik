// ./pwrite RULE T0 T1 W : окна по W шагов; D = радиальный сдвиг муравья за окно, P = записанная радиальная поляризация
// (сумма по записям Δc·(-sx cosθ + sy sinθ), θ — угол клетки от центра; sx=(-1)^(x+1)). Таблица <P> по бинам D и по u начала окна.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]),T1=atol(a[3]);int W=atoi(a[4]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y; double P=0; int wx=0,wy=0; double cx=0,cy=0,R=1;
 double sp[3][21]={{0}},nn[3][21]={{0}}; double ptot=0; long nw=0;
 for(long t=0;t<=T1;t++){
  if(t>=T0 && (t-T0)%W==0){ if(t>T0){double ex=wx-cx,ey=wy-cy,rr=hypot(ex,ey); if(rr>0){double D=((x-wx)*ex+(y-wy)*ey)/rr;
        double u=fmax(fabs(wx-cx),fabs(wy-cy))/R; int ub=u<0.3?0:(u<0.6?1:2); int k=(int)floor(D/4)+10; if(k<0)k=0;if(k>20)k=20; sp[ub][k]+=P; nn[ub][k]++; ptot+=P; nw++;}}
    cx=(x0+x1)/2.0;cy=(y0+y1)/2.0;R=(x1-x0+y1-y0)/4.0; wx=x;wy=y;P=0;}
  long p=(long)y*N+x;int e=s*2+g[p]; int dc=wc[e]-g[p];
  if(t>=T0&&dc){double dx=x-cx,dy=y-cy,rr=hypot(dx,dy); if(rr>0){double sx=(x&1)?1:-1,sy=(y&1)?1:-1; P+=dc*(-sx*dx/rr+sy*dy/rr);}}
  g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 printf("# W %d окон %ld, <P> на окно %+.4f\n# D(бин 4)   u<0.3   0.3-0.6   >0.6   (в скобках число окон)\n",W,nw,ptot/nw);
 for(int k=0;k<=20;k++){printf("%+4d",(k-10)*4);for(int b=0;b<3;b++)printf("  %+.3f %6.0f",nn[b][k]?sp[b][k]/nn[b][k]:0,nn[b][k]);printf("\n");}}
