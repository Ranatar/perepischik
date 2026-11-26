// gimp2: ключ таблицы — пара (вход,выход); CLS=in|out — по чему ставить ёж (env CLS, по умолчанию in). TILT="a b" — квадратная геометрия (geo.h). ./gimpsq RULE T0 Q LOG2T1 SEED : общий переотпечаток. Прогон до T0 собирает таблицу W[x%10][y%10][d] = цвет, оставленный после входа
// с направлением d (проверка однозначности — conflicts). Затем для посещённых клеток: Q<0 — у клеток, вошедших снаружи (e·r̂<-0.3),
// с вер. |Q| ставится цвет допустимого входа изнутри (e·r̂>0.3) — ёж; Q>0 — наоборот. Дальше 2^LOG2T1 шагов: rms, ξ, рамка.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "geo.h"
#define N 4096
static uint8_t g[(long)N*N], ld[(long)N*N]; static double occ[N]; static uint32_t cnt[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x2545F4914F6CDD1DULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[2]);double Q=atof(a[3]);int K=atoi(a[4]); st^=atoll(a[5])*0x9E3779B97F4A7C15ULL; geo_init();
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 static int W[10][10][16]; for(int i=0;i<10;i++)for(int j=0;j<10;j++)for(int k=0;k<16;k++)W[i][j][k]=-1; int OUT=getenv("CLS")&&getenv("CLS")[0]=='o'; long conf=0;
 for(long i=0;i<(long)N*N;i++)ld[i]=255;
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y;
 for(long t=0;t<T0;t++){long p=(long)y*N+x; int e=s*2+g[p]; g[p]=wc[e]; int din=d;
  d=(d+tn[e])&3; ld[p]=din*4+d;
  int *w=&W[x%10][y%10][din*4+d]; if(*w<0)*w=g[p]; else if(*w!=g[p])conf++;
  s=ns[e];x+=DX[d];y+=DY[d]; if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0; int L0=x1-x0; long nch=0;
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){long p=(long)j*N+i; if(ld[p]==255)continue; double dx=i-cx,dy=j-cy,nx,ny,rr=geo(dx,dy,&nx,&ny); if(rr<2)continue;
   int dd_=OUT?(ld[p]&3):(ld[p]>>2); double o=DX[dd_]*nx+DY[dd_]*ny; int want=Q<0?(o<-0.3):(o>0.3); if(!want||rnd()>=fabs(Q))continue;
   int cand[16],nc=0; for(int k=0;k<16;k++){if(W[i%10][j%10][k]<0)continue; int kk=OUT?(k&3):(k>>2); double o2=DX[kk]*nx+DY[kk]*ny; if(Q<0?o2>0.3:o2<-0.3)cand[nc++]=k;}
   if(!nc)continue; int k=cand[(int)(rnd()*nc)]; if(g[p]!=W[i%10][j%10][k]){g[p]=W[i%10][j%10][k];nch++;} ld[p]=k;}
 double RM=0; for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){if(ld[(long)j*N+i]==255)continue; double nx,ny,rr=geo(i-cx,j-cy,&nx,&ny); if(rr>RM)RM=rr;}
 printf("# RM %.0f\n",RM);
 printf("# %d Q %.2f L0 %d conflicts %ld changed %ld\n",r,Q,L0,conf,nch); double s2=0; long n2=0;
 for(long t=1;t<=(1L<<K);t++){long p=(long)y*N+x; double nx_,ny_,rr=geo(x-cx,y-cy,&nx_,&ny_); occ[(int)rr]+=1; s2+=rr*rr;n2++; if(cnt[p]<4000000000u)cnt[p]++;
   int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;
   if(x<2||y<2||x>N-3||y>N-3){printf("край на %ld\n",t);break;}
   if(!(t&(t-1))&&__builtin_ctzl(t)>=16&&!(__builtin_ctzl(t)&1)){
     double S=0,Sx=0,Sy=0,Sxx=0,Sxy=0; for(int k=10;k<=RM-10;k++)if(occ[k]>0){double X=k+0.5,Y=log(occ[k]/((TA||TB?8:2*M_PI)*X));S++;Sx+=X;Sy+=Y;Sxx+=X*X;Sxy+=X*Y;}
     double sl=(S*Sxy-Sx*Sy)/(S*Sxx-Sx*Sx);
     printf("+2^%d rms %.1f xi %.2f L %d\n",__builtin_ctzl(t),sqrt(s2/n2),-1/sl,x1-x0); fflush(stdout); for(int k=0;k<N;k++)occ[k]=0; s2=0;n2=0;}
 } {long nv=0,nb=0; for(long i=0;i<(long)N*N;i++)if(cnt[i]){nv++; if(cnt[i]>1000)nb++;} printf("# посещено за прогон %ld клеток, из них >1000 раз %ld\n",nv,nb);}
 if(getenv("DUMPF")){FILE*f=fopen(getenv("DUMPF"),"wb"); int W=x1-x0+9,H=y1-y0+9; fprintf(f,"P6 %d %d 255\n",W,H);
  double mx=0; for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){double v=log1p(cnt[(long)j*N+i]); if(v>mx)mx=v;}
  for(int j=y0-4;j<=y1+4;j++)for(int i=x0-4;i<=x1+4;i++){long p=(long)j*N+i; double v=cnt[p]?log1p(cnt[p])/mx:0; int gg=g[p]?60:0;
    int R=(int)(255*fmin(1,1.5*v)), G=(int)(255*fmax(0,1.5*v-0.5)), B=gg+(int)(120*v); if(!cnt[p]){R=G=gg;B=gg;} if(!v&&!g[p]&&ld[p]==255){R=G=B=255;}
    fputc(R>255?255:R,f);fputc(G>255?255:G,f);fputc(B>255?255:B,f);} fclose(f);}
}
