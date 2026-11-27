/* как tri, но с начальной раскраской: ./tri2 LOG2N MODE SEED ; MODE 0 белое, 1 чёрное, 2 случайное, 3 период "a чёрн, b бел", 4 "a бел, b чёрн"
   печатает W t t/W^2 при W=2^k; в конце — смещение муравья */
#include <stdio.h>
#include <stdlib.h>
#define M (1<<24)
int main(int argc,char**argv){ long long N=1LL<<atoi(argv[1]); int mode=atoi(argv[2]); srand(atoi(argv[3]));
  unsigned char*f=calloc(2*(size_t)M,1);
  for(size_t k=0;k<2*(size_t)M;k++) f[k]= mode==1?1: mode==2?rand()&1: mode==3?!(k&1): mode==4?(k&1): mode==5?((llabs((long long)(k/2)-M/2)<1000)?rand()&1:0): mode==6?((llabs((long long)(k/2)-M/2)<1000)?0:rand()&1):0;
  int s=0,e=0; long long i=M/2,lo=i,hi=i,nx=16;
  for(long long n=0;n<N;n++){ size_t p=2*(size_t)i+s; int c=f[p]; int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} }
    if(i<lo)lo=i; if(i>hi)hi=i; if(hi-lo>=nx){printf("%lld %lld %.3f\n",nx,n+1,(double)(n+1)/nx/nx);nx*=2;}
    if(i<2||i>M-3){printf("edge at %lld\n",n+1);return 0;} }
  printf("end W %lld x %lld\n",hi-lo,i-M/2); return 0; }
