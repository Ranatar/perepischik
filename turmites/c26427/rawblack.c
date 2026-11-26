/* 24-е: прямой муравей 26427 на плоскости 4.6.12 (как vt seq): печатает число чёрных плиток в шаги T из stdin (по возрастанию) */
#include <stdio.h>
#include <stdlib.h>
#include "../tile/t4612.h"
static int OFF[NT][2], NCL, CLS[NT], CLN[NT];
int main(){ NCL=0; for(int t=0;t<NT;t++){ int k=-1; for(int u=0;u<t;u++) if(SIDES[u]==SIDES[t]){k=CLS[u];break;} if(k<0){k=NCL++; CLN[k]=SIDES[t];} CLS[t]=k; }
  long long code=26427; int o[8][2]; for(int k=0;k<NCL;k++){o[k][0]=code%CLN[k]; code/=CLN[k]; o[k][1]=code%CLN[k]; code/=CLN[k];}
  for(int t=0;t<NT;t++){OFF[t][0]=o[CLS[t]][0]; OFF[t][1]=o[CLS[t]][1];}
  int L=1024; unsigned char*f=calloc((size_t)L*L*NT,1); int t=0,i=L/2,j=L/2,e=6; long long black=0,n=0,Q;
  while(scanf("%lld",&Q)==1){ for(;n<Q;n++){ size_t p=((size_t)j*L+i)*NT+t; int c=f[p]; int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; black+=c?-1:1;
      const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; if(i<1||j<1||i>=L-1||j>=L-1){printf("край\n");return 1;} }
    printf("T %lld black %lld\n",Q,black); fflush(stdout); } return 0; }
