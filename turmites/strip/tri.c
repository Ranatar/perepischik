/* Сжатая модель полоски (ядро 95/83): узлы a_i, b_i, порты 0,1,2.
   a_i.2<->b_i.0, a_i.1<->b_{i+1}.2; конвейеры: выход a_i.0 -> вход a_{i+1}.0, выход b_i.1 -> вход b_{i-1}.1.
   На белом выход = вход+2, на чёрном вход+1 (mod 3), цвет меняется. ./tri LOG2N [new] -> моменты новых узлов (тип 1=a,2=b, i) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define M (1<<24)
int main(int argc,char**argv){ long long N=1LL<<atoi(argv[1]); int nw=argc>2;
  unsigned char*f=calloc(2*(size_t)M,1),*v=calloc(2*(size_t)M,1);
  /* старт как у 95/e0: муравей на квадрате (0,0,0), входит с ребра 0; первым треугольником будет ... ищем по факту ниже */
  int s=atoi(getenv("S0")?getenv("S0"):"0"); long long i=M/2+atoll(getenv("I0")?getenv("I0"):"0"); int e=atoi(getenv("E0")?getenv("E0"):"0");
  long long cnt=0;
  for(long long n=0;n<N;n++){ size_t p=2*(size_t)i+s; int c=f[p]; if(nw&&!v[p]){v[p]=1;cnt++;printf("%d %lld\n",s+1,i-M/2);}
    int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} }
  } return 0; }
