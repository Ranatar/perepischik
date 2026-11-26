// ./windq RULE T A B M : комплексная амплитуда плотности A(θ)=<c·exp(2πi(Ax+By)/M)> по 16 секторам кольца u∈[0.2,0.7]; обмотка и |A|
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <complex.h>
#define N 4096
static uint8_t g[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int A=atoi(a[3]),B=atoi(a[4]),M=atoi(a[5]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y;
 for(long t=0;t<T;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y; if(x<2||y<2||x>N-3||y>N-3)break;}
 double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0,R=(X1-X0+Y1-Y0)/4.0; enum{S=16}; double complex am[S]={0}; double n[S]={0}, glob_n=0; double complex glob=0;
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy)/R; if(rr>0.7)continue;
   double complex w=cexp(2*M_PI*I*(((A*i+B*j)%M+M)%M)/M)*g[(long)j*N+i]; glob+=w; glob_n++;
   if(rr<0.2)continue; int sec=((int)floor((atan2(dy,dx)+M_PI)/(2*M_PI)*S))%S; am[sec]+=w; n[sec]++;}
 double complex G=glob/glob_n; for(int q=0;q<S;q++)am[q]-=G*n[q];
 double tot=0,prev=0,mag=0; for(int k=0;k<=S;k++){int q=k%S; double ph=carg(am[q]); if(k){double dd=ph-prev;while(dd>M_PI)dd-=2*M_PI;while(dd<-M_PI)dd+=2*M_PI;tot+=dd;} prev=ph; if(k<S)mag+=cabs(am[q])/n[q];}
 printf("%d (%d,%d)/%d L %d: winding %+.2f  <|A|> %.3f  |global| %.3f\n",r,A,B,M,X1-X0,tot/(2*M_PI),mag/S,cabs(glob)/glob_n);}
