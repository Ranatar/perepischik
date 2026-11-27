/* ./sync A B LOG2N : гоним правило A до первого прохода по конвейеру; снимок треугольников и муравья; с него гоним B (квадраты белые)
   и A дальше; сравниваем проходы (место, порт, хэш треугольников) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../tile/t33344.h"
#define M (1<<20)
typedef struct { unsigned char*f; long long i,lo,hi,dep; int j,t,e,prevsq; int OFF[3][2]; } S;
static void init(S*s,long long code){ s->f=calloc((size_t)M*6,1); s->i=s->lo=s->hi=M/2; s->j=s->t=s->e=0; s->dep=-1; s->prevsq=0;
  s->OFF[0][0]=code%4;s->OFF[0][1]=code/4%4;s->OFF[1][0]=s->OFF[2][0]=code/16%3;s->OFF[1][1]=s->OFF[2][1]=code/48; }
/* шаг; возвращает 1, если этот шаг — прибытие-проход (до шага муравей в треугольнике, только что из квадрата, не туда, откуда ушёл) */
static int step(S*s,unsigned long long*h){ size_t p=((size_t)s->i*2+s->j)*3+s->t; int c=s->f[p]; int r=0;
  if(s->t>0){ if(s->i<s->lo)s->lo=s->i; if(s->i>s->hi)s->hi=s->i;
    if(s->prevsq && (long long)p!=s->dep && s->dep>=0){ r=1; unsigned long long H=1469598103934665603ULL;
      for(long long q=s->lo-1;q<=s->hi+1;q++){ H^=s->f[(q*2)*3+1]|s->f[(q*2)*3+2]<<1; H*=1099511628211ULL; } H^=s->i*7+s->t*3+s->e; *h=H; } }
  int ex=(s->e+s->OFF[s->t][c])%SIDES[s->t]; s->f[p]^=1; const int*a=ADJ[s->t][ex];
  if(s->t>0 && a[0]==0) s->dep=(long long)p; s->prevsq=(s->t==0); s->t=a[0]; s->i+=a[1]; s->j+=a[2]; s->e=a[3]; return r; }
int main(int argc,char**argv){ S A,B; init(&A,atoll(argv[1])); init(&B,atoll(argv[2])); long long N=1LL<<atoi(argv[3]); unsigned long long h;
  long long n=0; while(!step(&A,&h)) n++;
  /* A сейчас стоит на прибытии (шаг уже сделан из треугольника); откатить проще: снимок перед следующим шагом не нужен —
     берём состояние A после прибытия-шага? Нет: step сделал ход. Поэтому повторим: */
  init(&A,atoll(argv[1])); for(long long q=0;q<n;q++) step(&A,&h);
  for(size_t q=0;q<(size_t)M*6;q++) B.f[q]= (q%3)? A.f[q] : 0;
  B.i=A.i;B.j=A.j;B.t=A.t;B.e=A.e;B.lo=A.lo;B.hi=A.hi;B.prevsq=1;B.dep=0; /* первый шаг B — тоже прибытие */
  printf("sync at step %lld: tri %d i %lld e %d\n",n,A.t,A.i-M/2,A.e);
  long long ka=0,kb=0,eq=0,ma=0; unsigned long long ha=0,hb=0;
  for(long long q=0;q<N;q++){ if(step(&A,&ha)){ ka++; while(!step(&B,&hb)); kb++; if(ha==hb) eq++; else if(!ma) ma=ka; } }
  printf("passages %lld, equal %lld, first mismatch %lld\n",ka,eq,ma); return 0; }
