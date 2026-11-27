/* Полоска 3.3.3.4.4: вант только на рядах j=0,1 (квадраты) и треугольниках j=0. ./strip CODE E0 LOG2N [W]
   печатает моменты, когда ширина посещённого (по i) достигает 2^k: W t t/W^2 ; и итог */
#include <stdio.h>
#include <stdlib.h>
#include "../tile/t33344.h"
int main(int argc,char**argv){ long long code=atoll(argv[1]); int e=atoi(argv[2]); long long N=1LL<<atoi(argv[3]);
  long long M=argc>4?atoll(argv[4]):(1LL<<26); int OFF[3][2]; int o0=code%4,o1=code/4%4,p0=code/16%3,p1=code/48;
  OFF[0][0]=o0;OFF[0][1]=o1;OFF[1][0]=OFF[2][0]=p0;OFF[1][1]=OFF[2][1]=p1;
  unsigned char*f=calloc((size_t)M*6,1); long long i=M/2; int j=0,t=0; long long lo=i,hi=i,nx=16;
  for(long long n=0;n<N;n++){ if(j<0||j>1){printf("left strip at %lld\n",n);return 1;}
    size_t p=((size_t)i*2+j)*3+t; int c=f[p]; int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1;
    const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3];
    if(i<lo)lo=i; if(i>hi)hi=i; if(hi-lo>=nx){printf("%lld %lld %.3f\n",nx,n+1,(double)(n+1)/nx/nx);fflush(stdout);nx*=2;}
    if(i<2||i>M-3){printf("edge at %lld\n",n+1);return 0;} }
  printf("end %lld width %lld\n",N,hi-lo); return 0; }
