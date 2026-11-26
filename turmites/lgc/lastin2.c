// ./lastin RULE T : для каждой клетки — направление последнего входа и состояние при входе; проверка «цвет = (s при последнем входе == 0)»,
// «s при входе = функция (направление, чётность)», и радиальный профиль <e_last · r̂>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N], ld[N*N], ls[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int c,char**a){int r=atoi(a[1]);long T=atol(a[2]);int wc[4],tn[4],ns[4];
 for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 int x=N/2,y=N/2,d=0,s=0,X0=x,X1=x,Y0=y,Y1=y; long tab[4][2][2]={{{0}}};
 for(long i=0;i<(long)N*N;i++)ld[i]=255;
 for(long t=0;t<T;t++){long p=(long)y*N+x; if(t>0){ld[p]=d;ls[p]=s; int par=(d&1)?(x&1):(y&1); tab[d][par][s]++;}
  int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<X0)X0=x;if(x>X1)X1=x;if(Y0>y)Y0=y;if(y>Y1)Y1=y;}
 printf("s при входе по (направление, чётность координаты вдоль хода):\n");
 for(int dd=0;dd<4;dd++)for(int pp=0;pp<2;pp++)printf("  d%d par%d: s0 %ld s1 %ld\n",dd,pp,tab[dd][pp][0],tab[dd][pp][1]);
 long bad=0,tot=0; double cx=(X0+X1)/2.0,cy=(Y0+Y1)/2.0; double S[40]={0},Q[40]={0},n[40]={0};
 for(int j=Y0;j<=Y1;j++)for(int i=X0;i<=X1;i++){long p=(long)j*N+i; if(ld[p]==255)continue; tot++; if(g[p]!=(ls[p]==0))bad++;
   double dx=i-cx,dy=j-cy,rr=hypot(dx,dy); int k=(int)(rr/8); if(k<40&&rr>0){S[k]+=(DX[ld[p]]*dx+DY[ld[p]]*dy)/rr; Q[k]+=(dx*DY[ld[p]]-dy*DX[ld[p]])/rr; n[k]++;}}
 printf("цвет != [последний вход в s0]: %ld из %ld\n<e_last·r^> по кольцам (8 клеток):",bad,tot);
 for(int k=0;k<40;k++)if(n[k]>50)printf(" %d:%+.3f/%+.3f",8*k+4,S[k]/n[k],Q[k]/n[k]); printf("\n");}
