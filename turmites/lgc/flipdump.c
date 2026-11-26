// ./flipm RULE T0 SX SY T1 : гоним до T0, сдвигаем муравья на (SX,SY), дальше до T0+T1; печать в моменты T0+2^k: рамка, Mr (кольцо 0.2-0.7 R), r муравья
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int X0,X1,Y0,Y1;
static double mr(void){double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0,R=(X1-X0+Y1-Y0)/4.0,S=0;long n=0;
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy);if(rr<0.2*R||rr>0.7*R)continue;
  double sx=(i&1)?1:-1,sy=(j&1)?1:-1;S+=2*g[(long)j*N+i]*(-sx*dx/rr+sy*dy/rr);n++;}return S/n;}
static void prof(void){double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0;double S[40]={0},n[40]={0};
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy);int k=(int)(rr/8);if(k>=40||rr<1)continue;
  double sx=(i&1)?1:-1,sy=(j&1)?1:-1;S[k]+=2*g[(long)j*N+i]*(-sx*dx/rr+sy*dy/rr);n[k]++;}
 for(int k=0;k<40;k++)if(n[k])printf("  r %3d Mr %+.3f\n",8*k+4,S[k]/n[k]);}
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]);int SX=atoi(a[3]),SY=atoi(a[4]);long T1=atol(a[5]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0;X0=X1=x;Y0=Y1=y; long nxt=1;
 for(long t=0;t<=T0+T1;t++){
  if(t==T0){printf("T0: L %d Mr %+.3f\n",X1-X0,mr());x+=SX;y+=SY;}
  if(t>T0&&t-T0==nxt){printf("+2^%-2d L %3d Mr %+.3f  ant r %.0f\n",__builtin_ctzl(nxt),X1-X0,mr(),hypot(x-(X0+X1)/2.0,y-(Y0+Y1)/2.0));fflush(stdout);nxt*=2;}
  long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(y<Y0)Y0=y;if(y>Y1)Y1=y; if(t==T0+T1){prof(); FILE*f=fopen(a[6],"wb"); fprintf(f,"P5 %d %d 255\n",X1-X0+9,Y1-Y0+9); for(int j=Y0-4;j<=Y1+4;j++)for(int i=X0-4;i<=X1+4;i++)fputc(g[(long)j*N+i]?0:255,f); fclose(f); printf("origin %d %d\n",X0-4,Y0-4);} if(x<2||y<2||x>N-3||y>N-3){printf("edge t=%ld\n",t);return 0;}}}
