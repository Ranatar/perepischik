// ./vdrift CODE E0 LOG2T0 LOG2W LAG : вант; после 2^T0 записываем позиции 2^W шагов; средний радиальный сдвиг за LAG вперёд и назад
// по бинам начального r (от центра масс посещённых), msd.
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
int main(int argc,char**argv){ setup(); long long code=atoll(argv[1]); int e=atoi(argv[2]); long long T0=1LL<<atoi(argv[3]), W=1LL<<atoi(argv[4]); int LAG=atoi(argv[5]); decode(code);
  unsigned char*f=calloc((size_t)L*L*NT,1); float*px=malloc(W*sizeof(float)),*py=malloc(W*sizeof(float));
  int t=getenv("VT_T")?atoi(getenv("VT_T")):0,i=L/2,j=L/2; long long tiles=0; double SX=0,SY=0;
  for(long long n=0;n<T0+W;n++){ size_t p=((size_t)j*L+i)*NT+t; int c=f[p]&1;
    double X=(i-L/2)*A1[0]+(j-L/2)*A2[0]+CEN[t][0],Y=(i-L/2)*A1[1]+(j-L/2)*A2[1]+CEN[t][1];
    if(!(f[p]&2)){f[p]|=2;tiles++;SX+=X;SY+=Y;} if(n>=T0){px[n-T0]=X;py[n-T0]=Y;}
    int ex=(e+OFF[t][c])%SIDES[t]; f[p]^=1; const int*a=ADJ[t][ex]; t=a[0]; i+=a[1]; j+=a[2]; e=a[3]; }
  double cx=SX/tiles,cy=SY/tiles; double F[40]={0},B[40]={0},M[40]={0},C[40]={0};
  for(long long k=LAG;k+LAG<W;k+=7){double dx=px[k]-cx,dy=py[k]-cy,r=hypot(dx,dy); if(r<1)continue; int b=(int)(r/3); if(b>=40)continue;
    double rf=hypot(px[k+LAG]-cx,py[k+LAG]-cy), rb=hypot(px[k-LAG]-cx,py[k-LAG]-cy);
    F[b]+=rf-r; B[b]+=rb-r; M[b]+=(px[k+LAG]-px[k])*(px[k+LAG]-px[k])+(py[k+LAG]-py[k])*(py[k+LAG]-py[k]); C[b]++;}
  printf("# %lld tiles %lld lag %d\n",code,tiles,LAG);
  for(int b=0;b<40;b++)if(C[b]>200)printf("r %3d n %8.0f fwd %+.2f bwd %+.2f msd/lag %.3f\n",3*b+1,C[b],F[b]/C[b],B[b]/C[b],M[b]/C[b]/LAG); }
