/* ./pass CODE LOG2N SEED -> проходы по конвейеру (прибытие из квадрата в другой треугольник): k тип i хэш(треугольники в окне) */
#include <stdio.h>
#include <stdlib.h>
#include "../tile/t33344.h"
int main(int argc,char**argv){ long long code=atoll(argv[1]); long long N=1LL<<atoi(argv[2]); long long M=1<<20; int seed=atoi(argv[3]);
  int OFF[3][2]; OFF[0][0]=code%4;OFF[0][1]=code/4%4;OFF[1][0]=OFF[2][0]=code/16%3;OFF[1][1]=OFF[2][1]=code/48;
  unsigned char*f=calloc((size_t)M*6,1); if(getenv("SQB")) for(size_t q=0;q<(size_t)M*6;q+=3) f[q]=1;
  if(seed) for(size_t q=0;q<(size_t)M*6;q++){ unsigned long long z=(q+1)*0x9E3779B97F4A7C15ULL^(unsigned long long)seed*0xBF58476D1CE4E5B9ULL; z^=z>>31; z*=0x94D049BB133111EBULL; z^=z>>29; if(q%3) f[q]=z&1; }
  long long i=M/2,lo=i,hi=i,k=0,dep=-1; int j=0,t=0,e=0,prevsq=0;
  for(long long n=0;n<N;n++){ size_t p=((size_t)i*2+j)*3+t; int c=f[p];
    if(t>0){ if(i<lo)lo=i; if(i>hi)hi=i;
      if(prevsq && (long long)p!=dep && dep>=0){ k++; unsigned long long h=1469598103934665603ULL;
        for(long long q=lo-1;q<=hi+1;q++){ h^=f[(q*2)*3+1]|f[(q*2)*3+2]<<1; h*=1099511628211ULL; }
        printf("%lld %d %lld %d %016llx\n",k,t,i-M/2,e,h); } }
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex];
    if(t>0 && a[0]==0) dep=(long long)p; prevsq=(t==0);
    t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; } return 0; }
