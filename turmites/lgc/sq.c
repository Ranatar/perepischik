// ./sq RULE T : чёрные квадраты 2x2 в природной ткани по выравниванию (x mod 2, y mod 2 левого верхнего)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define N 2048
static uint8_t g[N*N],v[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0; long cnt[2][2]={{0}}; int seen[2][2][4][2]={{{{0}}}};
 for(long t=0;t<T;t++){long p=(long)y*N+x;v[p]=1;seen[x&1][y&1][d][s]=1;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];}
 for(int j=1;j<N-1;j++)for(int i=1;i<N-1;i++){long p=(long)j*N+i;if(g[p]&&g[p+1]&&g[p+N]&&g[p+N+1])cnt[i&1][j&1]++;}
 for(int i=0;i<2;i++)for(int j=0;j<2;j++)printf("align %d %d: %ld\n",i,j,cnt[i][j]);
 printf("(x&1,y&1,d) -> s seen at moves:\n");for(int i=0;i<2;i++)for(int j=0;j<2;j++)for(int dd=0;dd<4;dd++)printf("%d%d d%d: %s%s\n",i,j,dd,seen[i][j][dd][0]?"s0 ":"",seen[i][j][dd][1]?"s1":"");}
