/* ./msd LOG2N MODE SEED -> MSD(Δ) по положениям каждые 64 шага, во второй половине прогона: Δ <dx^2> <dx^2>/Δ */
#include <stdio.h>
#include <stdlib.h>
#define M (1<<24)
int main(int argc,char**argv){ long long N=1LL<<atoi(argv[1]); int mode=atoi(argv[2]); srand(atoi(argv[3])); long long ST=argc>4?atoll(argv[4]):64;
  unsigned char*f=calloc(2*(size_t)M,1); for(size_t k=0;k<2*(size_t)M;k++) f[k]=mode==2?rand()&1:0;
  long long K=N/ST; int*X=malloc(K*4); int s=0,e=0; long long i=M/2;
  for(long long n=0;n<N;n++){ if((n%ST)==0) X[n/ST]=(int)(i-M/2); size_t p=2*(size_t)i+s; int c=f[p]; int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} } }
  for(long long d=1;d<K/8;d*=2){ double S=0; long long c=0; for(long long a=K/2;a+d<K;a+=(d>64?d/64:1)){ double dx=X[a+d]-X[a]; S+=dx*dx; c++; }
    printf("%lld %.4g %.4g\n",d*ST,S/c,S/c/(d*ST)); } return 0; }
