// ./vprof CODE E0 LOG2N : вант на паркете (TILING), старт VT_T; пребывание за окна [2^k,2^{k+1}) по расстоянию от центра масс посещённых
// плиток (бины 2 ед.), подгонка exp(-r/ξ) по r от 4 до 0,7 rmax; число плиток. Для сравнения с ямой 8827.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include TILING
static int OFF[NT][2], NCL, CLS[NT], CLN[NT];
static void setup(void){ NCL=0; for(int t=0;t<NT;t++){ int k=-1; for(int u=0;u<t;u++) if(SIDES[u]==SIDES[t]){k=CLS[u];break;}
  if(k<0){k=NCL++; CLN[k]=SIDES[t];} CLS[t]=k; } }
static void decode(long long code){ int o[8][2]; for(int k=0;k<NCL;k++){o[k][0]=code%CLN[k]; code/=CLN[k]; o[k][1]=code%CLN[k]; code/=CLN[k];}
  for(int t=0;t<NT;t++){OFF[t][0]=o[CLS[t]][0]; OFF[t][1]=o[CLS[t]][1];} }
#define L 2048
int main(int argc,char**argv){ setup(); long long code=atoll(argv[1]); int e=atoi(argv[2]); int K=atoi(argv[3]); decode(code);
  unsigned char*f=calloc((size_t)L*L*NT,1); unsigned *cn=calloc((size_t)L*L*NT,sizeof(unsigned));
  int t=getenv("VT_T")?atoi(getenv("VT_T")):0,i=L/2,j=L/2; long long tiles=0; double SX=0,SY=0;
  for(long long n=1;n<=(1LL<<K);n++){ size_t p=((size_t)j*L+i)*NT+t; int c=f[p]&1;
    if(!(f[p]&2)){f[p]|=2;tiles++; double X=(i-L/2)*A1[0]+(j-L/2)*A2[0]+CEN[t][0],Y=(i-L/2)*A1[1]+(j-L/2)*A2[1]+CEN[t][1]; SX+=X;SY+=Y;}
    cn[p]++; int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3];
    if(i<2||j<2||i>=L-2||j>=L-2){printf("edge %lld\n",n);return 0;}
    if((n&(n-1))==0 && n>=(1<<14)){ double cx=SX/tiles,cy=SY/tiles; static double occ[4000],area[4000]; memset(occ,0,sizeof occ); memset(area,0,sizeof area); double rm=0;
      for(int jj=0;jj<L;jj++)for(int ii=0;ii<L;ii++)for(int tt=0;tt<NT;tt++){size_t q=((size_t)jj*L+ii)*NT+tt; if(!(f[q]&2))continue;
        double X=(ii-L/2)*A1[0]+(jj-L/2)*A2[0]+CEN[tt][0]-cx,Y=(ii-L/2)*A1[1]+(jj-L/2)*A2[1]+CEN[tt][1]-cy; double r=hypot(X,Y); int b=(int)(r/2); if(b>=4000)continue;
        occ[b]+=cn[q]; area[b]+=1; if(r>rm)rm=r; cn[q]=0;}
      double S=0,Sx=0,Sy=0,Sxx=0,Sxy=0; for(int b=2;b<0.35*rm;b++)if(occ[b]>0&&area[b]>0){double x=2*b+1,y=log(occ[b]/area[b]);S++;Sx+=x;Sy+=y;Sxx+=x*x;Sxy+=x*y;}
      double sl=(S*Sxy-Sx*Sy)/(S*Sxx-Sx*Sx); double in=0,tot=0; for(int b=0;b<4000;b++){tot+=occ[b]; if(2*b<0.5*rm)in+=occ[b];}
      if(getenv("PROF")&&__builtin_ctzll(n)==atoi(getenv("PROF")))for(int b=0;b<rm/2+1;b++)if(area[b]>0)printf("  r %d dens %.3e area %.0f\n",2*b+1,occ[b]/area[b]/(double)n,area[b]);
      printf("2^%d tiles %lld rmax %.0f xi %.2f inner-half-share %.3f\n",__builtin_ctzll(n),tiles,rm,-1/sl,in/tot); fflush(stdout);} }
  return 0; }
