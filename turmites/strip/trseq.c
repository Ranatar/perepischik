/* ./trseq CODE LOG2N -> хэш последовательности посещений треугольников (тип, i, вход) и их число; плюс сколько раз квадрат
   входили со стороны треугольника на чёрном */
#include <stdio.h>
#include <stdlib.h>
#include "../tile/t33344.h"
int main(int argc,char**argv){ long long code=atoll(argv[1]); long long N=1LL<<atoi(argv[2]); long long M=1<<22;
  int OFF[3][2]; OFF[0][0]=code%4;OFF[0][1]=code/4%4;OFF[1][0]=OFF[2][0]=code/16%3;OFF[1][1]=OFF[2][1]=code/48;
  unsigned char*f=calloc((size_t)M*6,1); long long i=M/2; int j=0,t=0,e=0; unsigned long long h=1469598103934665603ULL; long long nt=0,bl=0;
  for(long long n=0;nt<N/8;n++){ size_t p=((size_t)i*2+j)*3+t; int c=f[p];
    if(t>0){ h^=(unsigned long long)(t*7+e*131+(i-M/2)*1000003); h*=1099511628211ULL; nt++; }
    else if((j==0&&e==0)||(j==1&&e==2)) bl+=c;
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; }
  printf("%lld: tri visits %lld hash %016llx, square-from-triangle on black %lld\n",code,nt,h,bl); return 0; }
