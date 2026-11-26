// ./lastavg RULE T0 T1 K : K снимков между T0 и T1; по толще (r < 0.8 R, r > 4) средние <e_last·r̂>, <e_last·θ̂> с разбросом по снимкам
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 4096
static uint8_t g[(long)N*N], ld[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]),T1=atol(a[3]);int K=atoi(a[4]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 for(long i=0;i<(long)N*N;i++)ld[i]=255;
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y; long t=0; double sr=0,sr2=0,st=0,st2=0;
 for(int k=0;k<K;k++){long Tk=T0+(T1-T0)*k/(K>1?K-1:1);
  for(;t<Tk;t++){long p=(long)y*N+x; ld[p]=d; int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y;}
  double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0,R=(X1-X0+Y1-Y0)/4.0,A=0,B=0;long n=0;
  for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){long p=(long)j*N+i;if(ld[p]==255)continue;double dx=i-cx,dy=j-cy,rr=hypot(dx,dy);if(rr<4||rr>0.8*R)continue;
    A+=(DX[ld[p]]*dx+DY[ld[p]]*dy)/rr; B+=(dx*DY[ld[p]]-dy*DX[ld[p]])/rr; n++;}
  A/=n;B/=n; sr+=A;sr2+=A*A;st+=B;st2+=B*B; printf("  t %ld L %d: rad %+.4f tang %+.4f\n",Tk,X1-X0,A,B);}
 double mr=sr/K,mt=st/K; printf("%d: rad %+.4f ± %.4f  tang %+.4f ± %.4f (разброс снимков)\n",r,mr,sqrt((sr2/K-mr*mr)/K),mt,sqrt((st2/K-mt*mt)/K));}
