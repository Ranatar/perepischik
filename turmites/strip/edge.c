/* Вход в белое полуполе i>=0 слева: ./edge  -> для входов b_0.2 и a_0.0: число шагов до выхода влево, новых узлов, порт выхода, раскраска */
#include <stdio.h>
#include <stdlib.h>
#define M 4096
int main(){ for(int w=0;w<2;w++){ unsigned char f[2*M]={0},v[2*M]={0}; int s=w?0:1,e=w?0:2; long long i=0,n,nv=0;
  for(n=0;n<1000000;n++){ if(i<0||(i==0&&s==1&&0)) break; size_t p=2*i+s; if(!v[p]){v[p]=1;nv++;} int c=f[p]; int ex=(e+(c?1:2))%3; f[p]^=1;
    if(s==0){ if(ex==2){s=1;e=0;} else if(ex==1){s=1;i++;e=2;} else {i++;e=0;} }
    else    { if(ex==0){s=0;e=2;} else if(ex==2){s=0;i--;e=1;} else {i--;e=1;} }
    if(i<0) {n++;break;} }
  printf("entry %s: steps %lld new %lld, exit to %s(-1) port %d; colors:",w?"a_0.0":"b_0.2",n,nv,s?"b":"a",e);
  for(int k=0;k<8;k++) printf(" %d%d",f[2*k],f[2*k+1]); printf("\n"); } return 0; }
