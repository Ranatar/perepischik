/* ./prof LOG2N BIN -> профиль посещений по столбцам i (сумма a_i,b_i) бинами; затем доля чёрных и автокорреляция цвета a_i */
#include <stdio.h>
#include <stdlib.h>
#define M (1<<22)
int main(int argc,char**argv){ long long N=1LL<<atoi(argv[1]); int B=atoi(argv[2]);
  unsigned char*f=calloc(2*(size_t)M,1); long long*h=calloc(M,8); int s=0,e=0; long long i=M/2,lo=i,hi=i,ret=0;
  for(long long n=0;n<N;n++){ size_t p=2*(size_t)i+s; int c=f[p]; h[i]++; if(i==M/2&&s==0)ret++;
    int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} }
    if(i<lo)lo=i; if(i>hi)hi=i; }
  printf("# range %lld..%lld (W %lld), visits to a_0: %lld, ant at %lld\n",lo-M/2,hi-M/2,hi-lo,ret,i-M/2);
  for(long long k=lo;k<=hi;k+=B){ long long s2=0; for(long long q=k;q<k+B&&q<=hi;q++) s2+=h[q]; printf("%lld %.4g\n",k-M/2,(double)s2/B);}
  long long nb[2]={0,0}; double cc[6]={0}; long long nc=0;
  for(long long k=lo+10;k<=hi-10;k++){ for(int t=0;t<2;t++) nb[t]+=f[2*k+t]; for(int d=0;d<6;d++) cc[d]+=(2*f[2*k]-1)*(2*f[2*(k+d)]-1); nc++; }
  printf("# black a %.4f b %.4f; corr a_i a_{i+d}:",(double)nb[0]/nc,(double)nb[1]/nc); for(int d=0;d<6;d++) printf(" %.3f",cc[d]/nc); printf("\n");
  return 0; }
