/* ./bent LOG2N -> блочная энтропия строки цветов (a_i b_i ...) внутри [lo+50, hi-50] после 2^LOG2N шагов модели 95, белый старт */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define M (1<<22)
int main(int argc,char**argv){ long long N=1LL<<atoi(argv[1]);
  unsigned char*f=calloc(2*(size_t)M,1); int s=0,e=0; long long i=M/2,lo=i,hi=i;
  for(long long n=0;n<N;n++){ size_t p=2*(size_t)i+s; int c=f[p]; int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} } if(i<lo)lo=i; if(i>hi)hi=i; }
  long long a=2*(lo+50),b=2*(hi-50); long long L=b-a; printf("# string length %lld\n",L);
  static long long C[1<<16];
  for(int k=1;k<=16;k++){ long long tot=0; for(int q=0;q<(1<<k);q++)C[q]=0; unsigned v=0;
    for(long long q=a;q<b;q++){ v=((v<<1)|f[q])&((1u<<k)-1); if(q-a>=k-1){C[v]++;tot++;} }
    double H=0; for(int q=0;q<(1<<k);q++) if(C[q]){double pp=(double)C[q]/tot; H-=pp*log2(pp);}
    printf("k=%d H=%.4f H/k=%.4f  (выборка %lld на %d слов)\n",k,H,H/k,tot,1<<k); } return 0; }
