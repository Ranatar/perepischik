/* ./bounce CODE N0 LEN -> траектория с шага N0, LEN шагов: n t i j вход цвет выход (S — квадрат) */
#include <stdio.h>
#include <stdlib.h>
#include "../tile/t33344.h"
int main(int argc,char**argv){ long long code=atoll(argv[1]),N0=atoll(argv[2]),L=atoll(argv[3]); long long M=1<<20;
  int OFF[3][2]; OFF[0][0]=code%4;OFF[0][1]=code/4%4;OFF[1][0]=OFF[2][0]=code/16%3;OFF[1][1]=OFF[2][1]=code/48;
  unsigned char*f=calloc((size_t)M*6,1); long long i=M/2; int j=0,t=0,e=0;
  for(long long n=0;n<N0+L;n++){ size_t p=((size_t)i*2+j)*3+t; int c=f[p]; int ex=(e+OFF[t][c])%SIDES[t];
    if(n>=N0) printf("%lld %c%lld.%d in%d c%d out%d\n",n,t==0?'S':t==1?'a':'b',i-M/2,j,e,c,ex);
    f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; } return 0; }
