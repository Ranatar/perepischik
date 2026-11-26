// ./coarse RULE TAB T0 W LOG2T1 SEED : природное пятно до T0; затем каждая посещённая клетка разыгрывается заново:
// вход k1 с вероятностью = доле входов k1 среди клеток своего класса чётности в окне (2W+1)^2 (W=0 — без перемешивания, контроль;
// W<0 — полная перетасовка: доля по всему пятну). Квадраты 2x2 разбиваются. Дальше 2^LOG2T1 шагов: rms, ξ по профилю, рамка.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N], v[N*N], h[N*N]; static float pr[N*N]; static uint32_t stamp[N*N]; static long ndist=0; static long tdist=0,nkick=0; static uint32_t tw=1; static uint32_t tst[N*N]; static long tl[64]; static int tln=0; static uint32_t win=1; static double occ[N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x2545F4914F6CDD1DULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
int main(int c,char**a){int r=atoi(a[1]);long T0=atol(a[3]);int W=atoi(a[4]);int K=atoi(a[5]); st^=atoll(a[6])*0x9E3779B97F4A7C15ULL;
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 FILE*f=fopen(a[2],"r"); int n0; if(fscanf(f,"%d",&n0)!=1)return 1; int TX[16],TY[16],TD[16],TC[16],TS[16]; double TW[16];
 for(int i=0;i<n0;i++)if(fscanf(f,"%d %d %d %lf %d %d",&TX[i],&TY[i],&TD[i],&TW[i],&TC[i],&TS[i])!=6)return 1; fclose(f);
 int K1C[2][2]; for(int xp=0;xp<2;xp++)for(int yp=0;yp<2;yp++){int k1=-1;for(int q=0;q<n0;q++)if(TX[q]==xp&&TY[q]==yp){k1=q;break;} K1C[xp][yp]=TC[k1];}
 int x=N/2,y=N/2,d=0,s=0,x0=x,x1=x,y0=y,y1=y;
 for(long t=0;t<T0;t++){long p=(long)y*N+x;v[p]=1;int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 double cx=(x0+x1)/2.0,cy=(y0+y1)/2.0; int L0=x1-x0;
 // h = «вход k1» (по цвету)
 long nv=0; double tot[2][2]={{0}},cnt[2][2]={{0}};
 for(long i=0;i<(long)N*N;i++)if(v[i]){int xx=i%N,yy=i/N; h[i]=(g[i]==K1C[xx&1][yy&1]); tot[xx&1][yy&1]+=h[i];cnt[xx&1][yy&1]++;nv++;}
 int FIX=getenv("NOFIX")?0:1; long nfix=0;
 if(W!=0||getenv("FIX0")){
  for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){long p=(long)j*N+i; if(!v[p])continue; double S=0,n=0;
    if(W>0){for(int jj=j-W;jj<=j+W;jj++)for(int ii=i-W;ii<=i+W;ii++){if(((ii^i)&1)||((jj^j)&1))continue;long q=(long)jj*N+ii;if(!v[q])continue;S+=h[q];n++;}}
    else {S=tot[i&1][j&1];n=cnt[i&1][j&1];}
    pr[p]=S/n;}
  if(W!=0)for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){long p=(long)j*N+i; if(!v[p])continue; int k1=rnd()<pr[p]; g[p]=k1?K1C[i&1][j&1]:!K1C[i&1][j&1];}
  for(int it=0;it<20&&FIX;it++){int ch=0; for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){long p=(long)j*N+i;
    if(g[p]&&g[p+1]&&g[p+N]&&g[p+N+1]){long q=p+(rnd()<0.5?0:1)+(rnd()<0.5?0:N); g[q]=0; ch++;}} nfix+=ch; if(!ch)break;}
 }
 printf("# W %d L0 %d visited %ld fix %ld\n",W,L0,nv,nfix); double s2=0; long n2=0;
 for(long t=1;t<=(1L<<K);t++){long p=(long)y*N+x; double rr=hypot(x-cx,y-cy); occ[(int)rr]+=1; s2+=rr*rr;n2++; if(stamp[p]!=win){stamp[p]=win;ndist++;} if(tst[p]!=tw){tst[p]=tw;tdist++; if(tln<64)tl[tln++]=p;}
   if(getenv("KICK")&&!(t&16383)){ if(tdist<200){long q; int tries=0; do{q=tl[(int)(rnd()*tln)];}while(!g[q]&&++tries<100); g[q]=0; nkick++;} tdist=0; tln=0; tw++; }
   int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;
   if(getenv("DUMP")&&t>(1L<<K)-200)printf("%d %d d%d s%d\n",x-(int)cx,y-(int)cy,d,s);
   if(x<2||y<2||x>N-3||y>N-3){printf("край на %ld\n",t);break;}
   if(!(t&(t-1))&&__builtin_ctzl(t)>=14&&!(__builtin_ctzl(t)&1)){
     double S=0,Sx=0,Sy=0,Sxx=0,Sxy=0; for(int k=10;k<=L0/2-10;k++)if(occ[k]>0){double X=k+0.5,Y=log(occ[k]/(2*M_PI*X));S++;Sx+=X;Sy+=Y;Sxx+=X*X;Sxy+=X*Y;}
     double sl=(S*Sxy-Sx*Sy)/(S*Sxx-Sx*Sx);
     printf("+2^%d rms %.1f xi %.2f L %d cells %ld kicks %ld\n",__builtin_ctzl(t),sqrt(s2/n2),-1/sl,x1-x0,ndist,nkick); ndist=0; win++; fflush(stdout); for(int k=0;k<N;k++)occ[k]=0; s2=0;n2=0;}
 }
 if(getenv("DUMP")){for(int j=y-8;j<=y+8;j++){for(int i=x-8;i<=x+8;i++)putchar(i==x&&j==y?'@':g[(long)j*N+i]?'#':'.');putchar('\n');}}}
