// ./iidm2 RULE TAB DELTA TRIALS LAG : поле — карта последних входов по таблице TAB (xp yp d частота цвет s), вход по горизонтали с перекосом:
// вес E ×(1+DELTA), W ×(1−DELTA); муравей стартует в наблюдённом сочетании (xp,yp,d,s)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 512
static uint8_t g[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x9E3779B97F4A7C15ULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
int main(int c,char**a){int r=atoi(a[1]);double DL=atof(a[3]);int TR=atoi(a[4]);int LAG=atoi(a[5]);
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 FILE*f=fopen(a[2],"r"); int n0; fscanf(f,"%d",&n0); int TX[16],TY[16],TD[16],TC[16],TS[16]; double TW[16];
 for(int i=0;i<n0;i++)fscanf(f,"%d %d %d %lf %d %d",&TX[i],&TY[i],&TD[i],&TW[i],&TC[i],&TS[i]); fclose(f);
 double pb[2][2]; for(int xp=0;xp<2;xp++)for(int yp=0;yp<2;yp++){double W=0,B=0;for(int i=0;i<n0;i++)if(TX[i]==xp&&TY[i]==yp){double w=TW[i]*(TD[i]==1?1+DL:TD[i]==3?1-DL:1);W+=w;if(TC[i])B+=w;}pb[xp][yp]=B/W;}
 printf("p_black: 00 %.3f 10 %.3f 01 %.3f 11 %.3f\n",pb[0][0],pb[1][0],pb[0][1],pb[1][1]);
 double sx=0,sy=0,sxx=0; int n=0,trap=0;
 for(int tr=0;tr<TR;tr++){
  for(int y=0;y<N;y++)for(int x=0;x<N;x++)g[y*N+x]=rnd()<pb[x&1][y&1];
  int i=(int)(rnd()*n0); int x=N/2+TX[i],y=N/2+TY[i],d=TD[i],s=TS[i]; int x0=x,y0=y,ok=1; int hx[8],hy[8];
  for(int t=0;t<LAG;t++){long p=(long)y*N+x;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
    hx[t&7]=x;hy[t&7]=y; if(t>16){int per=1;for(int q=0;q<4;q++)if(hx[(t-q)&7]!=hx[(t-q-4)&7]||hy[(t-q)&7]!=hy[(t-q-4)&7])per=0; if(per){ok=0;break;}}
    if(x<2||y<2||x>N-3||y>N-3)break;}
  if(!ok){trap++;continue;} n++; double dx=x-x0,dy=y-y0; sx+=dx;sy+=dy;sxx+=dx*dx;}
 double m=sx/n; printf("delta %+.2f lag %d: n %d (заперто %d) <dx> %+.3f ± %.3f <dy> %+.3f\n",DL,LAG,n,trap,m,sqrt((sxx/n-m*m)/n),sy/n);}
