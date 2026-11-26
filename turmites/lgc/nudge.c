// ./nudge RULE T0 NTR GAP LAG : в естественные моменты (u в [0.4,0.8]) муравья сдвигают/поворачивают и смотрят радиальный снос за LAG
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define N 1024
static uint8_t g[N*N], h[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int wc[4],tn[4],ns[4];
static void run(uint8_t*f,int*px,int*py,int*pd,int*ps,long n){int x=*px,y=*py,d=*pd,s=*ps;
  for(long t=0;t<n;t++){uint8_t*c=&f[y*N+x];int e=s*2+*c;*c=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];}
  *px=x;*py=y;*pd=d;*ps=s;}
#define NV 9
int vx[NV]={0,1,2,0,1,0,0,0,0}, vy[NV]={0,0,0,2,1,0,0,0,0}, vd[NV]={0,0,0,0,0,1,2,3,0}, vs[NV]={0,0,0,0,0,0,0,0,1};
const char*nm[NV]={"natural","x+1","x+2","y+2","x+1,y+1","d+1","d+2","d+3","s^1"};
int main(int argc,char**argv){int rule=atoi(argv[1]);long T0=atol(argv[2]);int NTR=atoi(argv[3]);long GAP=atol(argv[4]);long LAG=atol(argv[5]);
  for(int e=0;e<4;e++){int b=(rule>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
  int x=N/2,y=N/2,d=0,s=0; run(g,&x,&y,&d,&s,T0);
  double sr[NV]={0},st[NV]={0},s2[NV]={0}; int n=0;
  while(n<NTR){ run(g,&x,&y,&d,&s,GAP);
    int x0=N,x1=0,y0=N,y1=0; for(int j=0;j<N;j++)for(int i=0;i<N;i++)if(g[j*N+i]){if(i<x0)x0=i;if(i>x1)x1=i;if(j<y0)y0=j;if(j>y1)y1=j;}
    double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0,R=(x1-x0+y1-y0)/4.0;
    int c=0; while(c<200000){double u=fmax(fabs(x-cx),fabs(y-cy))/R; if(u>=0.4&&u<0.8)break; run(g,&x,&y,&d,&s,1);c++;}
    if(c>=200000)continue; n++;
    for(int v=0;v<NV;v++){memcpy(h,g,sizeof g);int ax=x+vx[v],ay=y+vy[v],ad=(d+vd[v])&3,as=s^vs[v];
      double ex=ax-cx,ey=ay-cy,rr=hypot(ex,ey); int bx=ax,by=ay; run(h,&ax,&ay,&ad,&as,LAG);
      double dx=ax-bx,dy=ay-by,rad=(dx*ex+dy*ey)/rr; sr[v]+=rad; st[v]+=(ex*dy-ey*dx)/rr; s2[v]+=rad*rad;}
  }
  for(int v=0;v<NV;v++){double m=sr[v]/n;printf("%-9s n %d radial %+7.2f ± %.2f  tang %+7.2f\n",nm[v],n,m,sqrt((s2[v]/n-m*m)/n),st[v]/n);}
}
