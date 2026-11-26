// ./swap RULE T0 NTR GAP LAG H : опыт с подменой. Гоним до T0; затем NTR раз (через GAP шагов): копия поля,
// квадраты (2H+1)^2 с центрами (cx-a,cy) и (cx+a,cy), a=R/2, переставлены сдвигом (без поворота);
// муравей ставится в центр левого квадрата (s=0, все 4 направления), LAG шагов; средний dx, dy. Контроль — без перестановки.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define N 1024
static uint8_t g[N*N], h[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int wc[4],tn[4],ns[4];
static void run(uint8_t*f,int*px,int*py,int*pd,int*ps,long n){int x=*px,y=*py,d=*pd,s=*ps;
  for(long t=0;t<n;t++){uint8_t*c=&f[y*N+x];int e=s*2+*c;*c=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];}
  *px=x;*py=y;*pd=d;*ps=s;}
int main(int argc,char**argv){int rule=atoi(argv[1]);long T0=atol(argv[2]);int NTR=atoi(argv[3]);long GAP=atol(argv[4]);long LAG=atol(argv[5]);int H=atoi(argv[6]);
  for(int e=0;e<4;e++){int b=(rule>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
  int x=N/2,y=N/2,d=0,s=0; run(g,&x,&y,&d,&s,T0);
  double sx[2]={0},sy[2]={0},sxx[2]={0}; long n=0;
  for(int tr=0;tr<NTR;tr++){ run(g,&x,&y,&d,&s,GAP);
    int x0=N,x1=0,y0=N,y1=0; for(int j=0;j<N;j++)for(int i=0;i<N;i++)if(g[j*N+i]){if(i<x0)x0=i;if(i>x1)x1=i;if(j<y0)y0=j;if(j>y1)y1=j;}
    int cx=(x0+x1)/2,cy=(y0+y1)/2,R=(x1-x0)/2,a=R/2;
    for(int sw=0;sw<2;sw++)for(int dd=0;dd<4;dd++){
      memcpy(h,g,sizeof g);
      if(sw)for(int j=-H;j<=H;j++)for(int i=-H;i<=H;i++){int p=(cy+j)*N+cx-a+i,q=(cy+j)*N+cx+a+i;uint8_t t=h[p];h[p]=h[q];h[q]=t;}
      int ax=cx-a,ay=cy,ad=dd,as=0; run(h,&ax,&ay,&ad,&as,LAG);
      double ddx=ax-(cx-a),ddy=ay-cy; sx[sw]+=ddx;sy[sw]+=ddy;sxx[sw]+=ddx*ddx; if(sw)n++; }
  }
  for(int sw=0;sw<2;sw++){double m=sx[sw]/n,v=sxx[sw]/n-m*m; printf("%s n %ld  <dx> %+.2f ± %.2f  <dy> %+.2f\n",sw?"swap   ":"control",n,m,sqrt(v/n),sy[sw]/n);}
}
