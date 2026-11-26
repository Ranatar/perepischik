// ./rnd RULE P SEEDS TMAX : муравей на случайном поле (доля чёрных P), msd от старта и число различных посещённых клеток в моменты 2^k
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define N 4096
static uint8_t g[N*N], v[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=88172645463325252ULL; static uint64_t xr(){st^=st<<13;st^=st>>7;st^=st<<17;return st;}
int main(int argc,char**argv){int rule=atoi(argv[1]);double P=atof(argv[2]);int S=atoi(argv[3]);int K=atoi(argv[4]);
  int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(rule>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
  double m2[40]={0},vis[40]={0}; int ok[40]={0};
  for(int sd=0;sd<S;sd++){ uint64_t thr=(uint64_t)(P*18446744073709551615.0);
    for(long i=0;i<(long)N*N;i++){g[i]=xr()<thr;v[i]=0;}
    int x=N/2,y=N/2,d=xr()&3,s=0; long nv=0;
    for(long t=1;t<=(1L<<K);t++){uint8_t*c=&g[y*N+x];if(!v[y*N+x]){v[y*N+x]=1;nv++;}int e=s*2+*c;*c=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
      if(x<1||y<1||x>N-2||y>N-2)break;
      if(!(t&(t-1))){if(t==(1L<<K))printf("seed %d v %ld\n",sd,nv);int k=__builtin_ctzl(t);double dx=x-N/2,dy=y-N/2;m2[k]+=dx*dx+dy*dy;vis[k]+=nv;ok[k]++;}}
  }
  for(int k=4;k<=K;k++)if(ok[k])printf("2^%d n %d msd %.1f visited %.0f msd/t %.4f\n",k,ok[k],m2[k]/ok[k],vis[k]/ok[k],m2[k]/ok[k]/(double)(1L<<k));
}
