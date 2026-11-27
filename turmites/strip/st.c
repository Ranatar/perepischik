/* ./st LOG2N ROWS HALF > pgm : пространственно-временная картинка модели 95 (белый старт): строка — момент, столбец — узел a_i/b_i, муравей красный нет (серый 128 — не посещён) */
#include <stdio.h>
#include <stdlib.h>
#define M (1<<22)
int main(int argc,char**argv){ long long N=1LL<<atoi(argv[1]); int R=atoi(argv[2]),H=atoi(argv[3]);
  unsigned char*f=calloc(2*(size_t)M,1),*v=calloc(2*(size_t)M,1); int s=0,e=0; long long i=M/2; int W=4*H;
  printf("P5 %d %d 255\n",W,R); unsigned char*row=malloc(W); long long next=1,r=0;
  for(long long n=0;r<R;n++){ if(n==next||n==0){ for(int x=0;x<W;x++){ size_t p=2*(size_t)(M/2-H+x/2)+(x&1); row[x]= v[p]? (f[p]?20:235):128; }
      fwrite(row,1,W,stdout); r++; next=(long long)((double)N*(r+1)*(r+1)/((double)R*R)); if(next<=n)next=n+1; }
    size_t p=2*(size_t)i+s; v[p]=1; int c=f[p]; int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} } }
  return 0; }
