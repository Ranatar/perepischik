// ./iidm RULE DELTA TRIALS LAG : случайное поле — карта входов с перекосом к +x: p_black = P0 + DELTA·(чётный x ? +1 : −1) (для 8827 E — вход в s0 при чётном x);
// муравей в согласованной фазе (s = τ(d, чётность вдоль хода)); средний сдвиг за LAG без запертых
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 512
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x9E3779B97F4A7C15ULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
static int tau(int d,int x,int y){ // 8827: s0 iff N&y even | E&x even | S&y odd | W&x odd
  int s0 = (d==0&&!(y&1))||(d==1&&!(x&1))||(d==2&&(y&1))||(d==3&&(x&1)); return s0?0:1;}
int main(int c,char**a){int r=atoi(a[1]);double DL=atof(a[2]);int TR=atoi(a[3]);int LAG=atoi(a[4]);double P0=a[5]?atof(a[5]):0.75;
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 double sx=0,sy=0,sxx=0; int n=0,trap=0,bad=0;
 for(int tr=0;tr<TR;tr++){
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){double p=P0+DL*((x&1)?-1:1); g[y*N+x]=rnd()<p;}
  int d=(int)(rnd()*4),x=N/2+(int)(rnd()*2),y=N/2; if((x+y+d)&1)y++; int s=tau(d,x,y);
  int x0=x,y0=y; int hx[8],hy[8]; int ok=1;
  for(int t=0;t<LAG;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
    if(s!=tau(d,x,y))bad++;
    hx[t&7]=x;hy[t&7]=y; if(t>16&&hx[t&7]==hx[(t-4)&7]&&hy[t&7]==hy[(t-4)&7]&&hx[(t-1)&7]==hx[(t-5)&7]&&hy[(t-1)&7]==hy[(t-5)&7]&&hx[(t-2)&7]==hx[(t-6)&7]&&hx[(t-3)&7]==hx[(t-7)&7]){ok=0;break;}
    if(x<2||y<2||x>N-3||y>N-3)break;}
  if(!ok){trap++;continue;} n++; double dx=x-x0,dy=y-y0; sx+=dx;sy+=dy;sxx+=dx*dx;}
 double m=sx/n; printf("delta %+.3f P0 %.2f lag %d: n %d (заперто %d) <dx> %+.3f ± %.3f <dy> %+.3f  сбоев разметки %d\n",DL,P0,LAG,n,trap,m,sqrt((sxx/n-m*m)/n),sy/n,bad);}
