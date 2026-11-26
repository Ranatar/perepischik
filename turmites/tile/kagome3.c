/* Лэнгтон на кагоме, долгий счёт с сохранением (по kagome2.c). ./kagome3 D0 LOG2N L CKFILE
   переходы — таблица T[d][c][i&1][j&1]; сохранение каждые 2^31 шагов в CKFILE (поле, буфер, состояние); продолжает, если CKFILE есть */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const int DI[6]={1,0,-1,-1,0,1},DJ[6]={0,1,1,0,-1,-1};
#define RB (1<<24)
int main(int argc,char**argv){
  int d=atoi(argv[1]); long long N=1LL<<atoi(argv[2]); int L=atoi(argv[3]); const char*ck=argv[4];
  signed char T[6][2][2][2]; for(int dd=0;dd<6;dd++)for(int c=0;c<2;c++)for(int a=0;a<2;a++)for(int b=0;b<2;b++){T[dd][c][a][b]=-1;
    /* i,j — чётности текущей вершины; соседняя (ni,nj) не должна быть (нечёт,нечёт) */
    for(int k=1;k<=2;k++){int q=(dd+(c?6-k:k))%6; int ni=a+DI[q],nj=b+DJ[q]; if(!((ni&1)&&(nj&1))&&q%3!=dd%3){T[dd][c][a][b]=q;break;}}}
  unsigned char*f=calloc((size_t)L*L,1),*s=malloc(RB); int i=L/2,j=L/2; long long n=0,E=-1,cells=0; int i0=i,i1=i,j0=j,j1=j;
  long long next=1024; int CK=getenv("CKLOG")?atoi(getenv("CKLOG")):31;
  FILE*F=fopen(ck,"rb"); if(F){int LL; if(fread(&LL,4,1,F)!=1||LL!=L){fprintf(stderr,"bad ck\n");return 1;}
    fread(&d,4,1,F);fread(&i,4,1,F);fread(&j,4,1,F);fread(&i0,4,1,F);fread(&i1,4,1,F);fread(&j0,4,1,F);fread(&j1,4,1,F);
    fread(&n,8,1,F);fread(&cells,8,1,F);fread(&next,8,1,F);fread(f,1,(size_t)L*L,F);fread(s,1,RB,F);fclose(F);
    printf("resume n=%lld\n",n);fflush(stdout);}
  for(;n<N;n++){ size_t p=(size_t)j*L+i; int c=f[p]&1; if(!(f[p]&2)){f[p]|=2;cells++;} f[p]^=1;
    int nd=T[d][c][i&1][j&1]; s[n&(RB-1)]=nd|c<<3; d=nd; i+=DI[d]; j+=DJ[d];
    if(i<i0)i0=i; if(i>i1)i1=i; if(j<j0)j0=j; if(j>j1)j1=j;
    if(i<2||j<2||i>L-3||j>L-3){E=n+1;break;}
    if(n+1==next){printf("t=%lld cells=%lld box %d x %d\n",next,cells,i1-i0,j1-j0);fflush(stdout);next*=2;}
    if(((n+1)&((1LL<<CK)-1))==0){ n++; char tmp[4096]; snprintf(tmp,sizeof tmp,"%s.tmp",ck); FILE*G=fopen(tmp,"wb");
      fwrite(&L,4,1,G);fwrite(&d,4,1,G);fwrite(&i,4,1,G);fwrite(&j,4,1,G);fwrite(&i0,4,1,G);fwrite(&i1,4,1,G);fwrite(&j0,4,1,G);fwrite(&j1,4,1,G);
      fwrite(&n,8,1,G);fwrite(&cells,8,1,G);fwrite(&next,8,1,G);fwrite(f,1,(size_t)L*L,G);fwrite(s,1,RB,G);fclose(G);rename(tmp,ck);
      printf("ck %lld\n",n);fflush(stdout); n--; } }
  if(E<0){printf("no edge by %lld, cells %lld\n",N,cells);return 0;}
  long long lo=E>RB?E-RB:0;
  for(long long q=1;q<RB/8;q++){ long long W=4*q<2000?2000:4*q; if(E-W<lo)break; int ok=1;
    for(long long k=E-W;k<E-q;k++) if(s[k&(RB-1)]!=s[(k+q)&(RB-1)]){ok=0;break;}
    if(ok){ long long on=E-q; while(on-1>=lo&&s[(on-1)&(RB-1)]==s[(on-1+q)&(RB-1)])on--; printf("edge %lld period %lld onset %lld%s cells %lld\n",E,q,on,on==lo?" (граница буфера)":"",cells); return 0;} }
  printf("edge %lld no period, cells %lld\n",E,cells);
}
