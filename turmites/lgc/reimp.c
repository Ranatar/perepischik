// ./reimp RULE TAB T0 Q LOG2T1 SEED : природное пятно до T0; чёрные клетки, у которых «чёрный» вход направлен наружу (вошли изнутри),
// с вероятностью Q перекрашиваются в белое (вход снаружи) — ёж ослаблен, корреляции почти целы. Q<0: наоборот, белые «вошли снаружи»
// -> чёрные с вер. |Q| (усиление; может создать ловушки). Дальше 2^LOG2T1 шагов: rms, ξ, рамка, разных клеток за окно.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N], v[N*N]; static double occ[N]; static uint32_t stamp[N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x2545F4914F6CDD1DULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[3]);double Q=atof(a[4]);int K=atoi(a[5]); st^=atoll(a[6])*0x9E3779B97F4A7C15ULL;
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 FILE*f=fopen(a[2],"r"); int n0; if(fscanf(f,"%d",&n0)!=1)return 1; int TX[16],TY[16],TD[16],TC[16],TS[16]; double TW[16];
 for(int i=0;i<n0;i++)if(fscanf(f,"%d %d %d %lf %d %d",&TX[i],&TY[i],&TD[i],&TW[i],&TC[i],&TS[i])!=6)return 1; fclose(f);
 int DB[2][2],DWh[2][2]; for(int q=0;q<n0;q++){if(TC[q])DB[TX[q]][TY[q]]=TD[q]; else DWh[TX[q]][TY[q]]=TD[q];}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y;
 for(long t=0;t<T0;t++){long p=(long)y*N+x;v[p]=1;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0; int L0=x1-x0; long nch=0;
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){long p=(long)j*N+i; if(!v[p])continue; double dx=i-cx,dy=j-cy,rr=hypot(dx,dy); if(rr<2)continue;
   if(Q>0&&g[p]){int D=DB[i&1][j&1]; double o=(DX[D]*dx+DY[D]*dy)/rr; if(o>0.3&&rnd()<Q){g[p]=0;nch++;}}
   if(Q<0&&!g[p]){int D=DWh[i&1][j&1]; double o=(DX[D]*dx+DY[D]*dy)/rr; if(o<-0.3&&rnd()<-Q){g[p]=1;nch++;}}}
 printf("# Q %.2f L0 %d changed %ld\n",Q,L0,nch); double s2=0; long n2=0,nd=0; uint32_t win=1;
 for(long t=1;t<=(1L<<K);t++){long p=(long)y*N+x; double rr=hypot(x-cx,y-cy); occ[(int)rr]+=1; s2+=rr*rr;n2++; if(stamp[p]!=win){stamp[p]=win;nd++;}
   int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;
   if(x<2||y<2||x>N-3||y>N-3){printf("край на %ld\n",t);break;}
   if(!(t&(t-1))&&__builtin_ctzl(t)>=14&&!(__builtin_ctzl(t)&1)){
     double S=0,Sx=0,Sy=0,Sxx=0,Sxy=0; for(int k=10;k<=L0/2-10;k++)if(occ[k]>0){double X=k+0.5,Y=log(occ[k]/(2*M_PI*X));S++;Sx+=X;Sy+=Y;Sxx+=X*X;Sxy+=X*Y;}
     double sl=(S*Sxy-Sx*Sy)/(S*Sxx-Sx*Sx);
     double xo=0; {int r0=L0/2+4, r1=(x1-x0)/2-8; double S2=0,X2=0,Y2=0,XX=0,XY=0; for(int k=r0;k<=r1;k++)if(occ[k]>0){double X=k+0.5,Y=log(occ[k]/(2*M_PI*X));S2++;X2+=X;Y2+=Y;XX+=X*X;XY+=X*Y;} if(S2>3)xo=-(S2*XX-X2*X2)/(S2*XY-X2*Y2);}
     printf("+2^%d rms %.1f xi %.2f xi_out %.2f L %d cells %ld\n",__builtin_ctzl(t),sqrt(s2/n2),-1/sl,xo,x1-x0,nd); fflush(stdout); for(int k=0;k<N;k++)occ[k]=0; s2=0;n2=0;nd=0;win++;}
 }}
