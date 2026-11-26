// ./box RULE TAB R LOG2T SEED [BIAS] : внутри круга радиуса R — случайная карта входов (веса по чётности из TAB, без ежа;
// BIAS>0: доля входов изнутри сдвинута на BIAS — готовый ёж; <0 — анти-ёж), снаружи белое. Муравей в центре, d=0 s=0.
// В моменты 2^k: rms r, max r, посещено клеток вне круга; профиль пребывания за (2^{k-1},2^k] (ксi по r 4..R-4) и Mr по кольцам.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define N 2048
static uint8_t g[N*N], v[N*N]; static double occ[N]; static uint32_t stamp[N*N]; static uint32_t win=1; static long ndist=0;
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static uint64_t st=0x2545F4914F6CDD1DULL; static double rnd(){st^=st<<13;st^=st>>7;st^=st<<17;return (st>>11)*(1.0/9007199254740992.0);}
int main(int c,char**a){int r=atoi(a[1]);double R=atof(a[3]);int K=atoi(a[4]); st^=atoll(a[5])*0x9E3779B97F4A7C15ULL; double bias=c>6?atof(a[6]):0;
 int wc[4],tn[4],ns[4]; for(int e=0;e<4;e++){int b=(r>>(4*e))&15;wc[e]=b&1;tn[e]=(b>>1)&3;ns[e]=(b>>3)&1;}
 FILE*f=fopen(a[2],"r"); int n0; if(fscanf(f,"%d",&n0)!=1)return 1; int TX[16],TY[16],TD[16],TC[16],TS[16]; double TW[16];
 for(int i=0;i<n0;i++)if(fscanf(f,"%d %d %d %lf %d %d",&TX[i],&TY[i],&TD[i],&TW[i],&TC[i],&TS[i])!=6)return 1; fclose(f);
 int cx=N/2,cy=N/2;
 for(int j=0;j<N;j++)for(int i=0;i<N;i++){double dx=i-cx,dy=j-cy,rr=hypot(dx,dy); if(rr>R)continue;
   // два допустимых направления входа для этой чётности
   int k1=-1,k2=-1; for(int q=0;q<n0;q++)if(TX[q]==(i&1)&&TY[q]==(j&1)){if(k1<0)k1=q;else k2=q;}
   double p1=TW[k1]/(TW[k1]+TW[k2]);
   if(bias!=0&&rr>0.5){ // направление движения при входе d: смещение DX,DY; «изнутри» = движение наружу, (DX,DY)·r̂>0
     double o1=(DX[TD[k1]]*dx+DY[TD[k1]]*dy)/rr, o2=(DX[TD[k2]]*dx+DY[TD[k2]]*dy)/rr; p1+=bias*(o1-o2)/2; if(p1<0)p1=0;if(p1>1)p1=1;}
   int q=rnd()<p1?k1:k2; g[(long)j*N+i]=TC[q];}
 long nfix=0; for(int it=0;it<20;it++){int ch=0; for(int j=1;j<N-1;j++)for(int i=1;i<N-1;i++){long p=(long)j*N+i;
   if(g[p]&&g[p+1]&&g[p+N]&&g[p+N+1]){long q=p+(rnd()<0.5?0:1)+(rnd()<0.5?0:N); g[q]=0; ch++;}} nfix+=ch; if(!ch)break;}
 int x=cx,y=cy,d=0,s=0; double rmax=0; long nout=0; double s2=0; long ns2=0;
 printf("# R %.0f bias %.2f fixed2x2 %ld\n",R,bias,nfix);
 for(long t=1;t<=(1L<<K);t++){long p=(long)y*N+x; double rr=hypot(x-cx,y-cy); if(rr>rmax)rmax=rr; if(rr>R&&!v[p]){v[p]=1;nout++;}
   occ[(int)rr]+=1; if(stamp[p]!=win){stamp[p]=win;ndist++;} s2+=rr*rr; ns2++;
   int e=s*2+g[p];g[p]=wc[e];d=(d+tn[e])&3;s=ns[e];x+=DX[d];y+=DY[d];
   if(x<2||y<2||x>N-3||y>N-3){printf("край на %ld\n",t);break;}
   if(!(t&(t-1))&&__builtin_ctzl(t)>=14&&!(__builtin_ctzl(t)&1)){
     // xi: МНК log(occ/(2 pi r)) на r 4..R-4
     double S=0,Sx=0,Sy=0,Sxx=0,Sxy=0; for(int k=4;k<=R-4;k++)if(occ[k]>0){double X=k+0.5,Y=log(occ[k]/(2*M_PI*X));S++;Sx+=X;Sy+=Y;Sxx+=X*X;Sxy+=X*Y;}
     double sl=(S*Sxy-Sx*Sy)/(S*Sxx-Sx*Sx);
     double xo=0; if(getenv("OUTFIT")){int r1=(int)rmax-atoi(getenv("OUTFIT")); S=Sx=Sy=Sxx=Sxy=0; for(int k=R+6;k<=r1;k++)if(occ[k]>0){double X=k+0.5,Y=log(occ[k]/(2*M_PI*X));S++;Sx+=X;Sy+=Y;Sxx+=X*X;Sxy+=X*Y;} xo=-(S*Sxx-Sx*Sx)/(S*Sxy-Sx*Sy);}
     if(getenv("OUTFIT"))printf("[xi_out %.2f] ",xo);
     // Mr по кольцам 0-8,8-16,...
     double mr[16]={0},mn[16]={0}; for(int j=cy-R-40;j<=cy+R+40;j++)for(int i=cx-R-40;i<=cx+R+40;i++){double dx=i-cx,dy=j-cy,r2=hypot(dx,dy);int kk=(int)(r2/8);if(kk>=16||r2<1)continue;
       double vv=g[(long)j*N+i],sx=(i&1)?1:-1,sy=(j&1)?1:-1; mr[kk]+=2*vv*(-sx*dx/r2+sy*dy/r2); mn[kk]++;}
     printf("2^%d rms %.1f max %.0f out %ld xi %.2f cells %ld Mr:",__builtin_ctzl(t),sqrt(s2/ns2),rmax,nout,-1/sl,ndist); ndist=0; win++;
     for(int kk=0;kk<(R+16)/8&&kk<16;kk++)printf(" %+.3f",mr[kk]/mn[kk]); printf("\n"); fflush(stdout);
     for(int k=0;k<N;k++)occ[k]=0; s2=0;ns2=0;}
 }}
