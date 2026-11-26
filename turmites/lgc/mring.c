// ./mring RULE T : радиальная проекция поляризации подрешёток Mr = <-mx cos + my sin> по кольцам r (абсолютные клетки, бины 8)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y;
 for(long t=0;t<T;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0; double sr[40]={0},st[40]={0},dn[40]={0},n[40]={0};
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy); int k=(int)(rr/8); if(k>=40||rr<1)continue;
   double v=g[(long)j*N+i]; double sx=(i&1)?1:-1, sy=(j&1)?1:-1; // (-1)^x-like weights: mx = 2<v*sx>, my = 2<v*sy>
   double cs=dx/rr, sn=dy/rr; sr[k]+=2*v*(-sx*cs+sy*sn); st[k]+=2*v*(sx*sn+sy*cs); dn[k]+=v; n[k]++;}
 printf("# L %d   r  Mr  Mt  density\n",x1-x0);
 for(int k=0;k<40;k++)if(n[k])printf("%3d %+.3f %+.3f %.3f\n",8*k+4,sr[k]/n[k],st[k]/n[k],dn[k]/n[k]);}
