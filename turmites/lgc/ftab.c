// ./ftab RULE T : однозначен ли цвет, оставленный проходом, как функция (x%10,y%10, X), X = вход | выход | (вход,выход). Считает конфликты.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define N 4096
static uint8_t g[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 static int W[3][10][10][16]; for(int m=0;m<3;m++)for(int i=0;i<10;i++)for(int j=0;j<10;j++)for(int k=0;k<16;k++)W[m][i][j][k]=-1; long cf[3]={0};
 int x=N/2,y=N/2,d=0,s=0;
 for(long t=0;t<T;t++){long p=(long)y*N+x; int e=s*2+g[p]; int din=d; g[p]=wc[e]; d=(d+tn[e])&3; s=ns[e];
  int key[3]={din,d,din*4+d}; for(int m=0;m<3;m++){int*w=&W[m][x%10][y%10][key[m]]; if(*w<0)*w=g[p]; else if(*w!=g[p])cf[m]++;}
  x+=DX[d];y+=DY[d];}
 printf("%d T %ld конфликты: вход %ld, выход %ld, (вход,выход) %ld\n",r,T,cf[0],cf[1],cf[2]);}
