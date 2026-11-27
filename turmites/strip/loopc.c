/* на 95/83: сколько отрезков «прибыл в треугольник X через квадратный порт → следующий контакт с квадратом — выход из X тем же портом» */
#include <stdio.h>
#include <stdlib.h>
#include "../tile/t33344.h"
int main(int argc,char**argv){ long long code=atoll(argv[1]); long long N=1LL<<atoi(argv[2]); long long M=1<<20;
  int OFF[3][2]; OFF[0][0]=code%4;OFF[0][1]=code/4%4;OFF[1][0]=OFF[2][0]=code/16%3;OFF[1][1]=OFF[2][1]=code/48;
  unsigned char*f=calloc((size_t)M*6,1); long long i=M/2,arr=-1,seg=0,loops=0,minlen=1<<30,len=0; int j=0,t=0,e=0,prevsq=1;
  for(long long n=0;n<N;n++){ size_t p=((size_t)i*2+j)*3+t; int c=f[p];
    if(t>0 && prevsq){ arr=(long long)p; len=0; }
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; len++;
    if(t>0 && a[0]==0){ seg++; if((long long)p==arr && ((t==1&&ex==0)||(t==2&&ex==1))){ loops++; if(len<minlen)minlen=len; } }
    prevsq=(t==0); t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; }
  printf("%lld: segments %lld, own-square loops %lld (min len %lld)\n",code,seg,loops,loops?minlen:0); return 0; }
