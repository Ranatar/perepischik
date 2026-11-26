// ./motor RULE T0 OFFU SIDE NTR LAG : квадрат SIDE×SIDE ткани с центром (cx+OFFU*R, cy) на T0 замощает поле 2048²;
// в естественные моменты, когда муравей внутри квадрата, его (s,d) и положение по модулю SIDE переносят в центр мощёного поля; LAG шагов.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N], h[N*N], tile[256*256];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int wc[4],tn[4],ns[4];
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]);double OFF=atof(a[3]);int S=atoi(a[4]),NTR=atoi(a[5]);long LAG=atol(a[6]);
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y;
 for(long t=0;t<T0;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y;}
 double R=(X1-X0+Y1-Y0)/4.0; int tx=((int)((X0+X1)/2.0+OFF*R)-S/2)&~1, ty=((int)((Y0+Y1)/2.0)-S/2)&~1; // чётные начала
 for(int j=0;j<S;j++)for(int i=0;i<S;i++)tile[j*S+i]=g[(long)(ty+j)*N+tx+i];
 double sd=0; for(int i=0;i<S*S;i++)sd+=tile[i]; printf("tile at (%d,%d) rel (%+.0f,%+.0f), density %.3f\n",tx,ty,tx+S/2-(X0+X1)/2.0,ty+S/2-(Y0+Y1)/2.0,sd/S/S);
 int n=0; double sx=0,sy=0,sxx=0; long last=-1000000000, t=T0;
 int K=5; long marks[5]={100,1000,10000,100000,1000000}; double mx[5]={0},my[5]={0};
 while(n<NTR){ long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];t++;
  if(x>=tx+4&&x<tx+S-4&&y>=ty+4&&y<ty+S-4&&t-last>200000){ last=t; n++;
    for(int j=0;j<N;j++)for(int i=0;i<N;i++)h[(long)j*N+i]=tile[(j%S)*S+(i%S)];
    int ax=(N/2/S)*S+(x-tx), ay=(N/2/S)*S+(y-ty), ad=d, as=s; int bx=ax,by=ay; long k=0;
    for(int m=0;m<K;m++){ for(;k<marks[m]&&k<LAG;k++){long q=(long)ay*N+ax;int ee=as*2+h[q];h[q]=wc[ee];ad=(ad+tn[ee])&3;as=ns[ee];ax+=DX[ad];ay+=DY[ad];
        if(ax<2||ay<2||ax>N-3||ay>N-3)break;} mx[m]+=ax-bx; my[m]+=ay-by;}
  }}
 for(int m=0;m<K&&marks[m]<=LAG;m++)printf("после %7ld шагов: <dx> %+8.1f  <dy> %+8.1f   (на шаг %+.4f %+.4f)\n",marks[m],mx[m]/n,my[m]/n,mx[m]/n/marks[m],my[m]/n/marks[m]);}
