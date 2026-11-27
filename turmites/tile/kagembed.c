/* Переложить сохранение kagome3 в поле большего размера: ./kagembed IN L2 OUT (сдвиг чётный — чётности вершин сохраняются) */
#include <stdio.h>
#include <stdlib.h>
#define RB (1<<24)
int main(int argc,char**argv){ FILE*F=fopen(argv[1],"rb"); int L2=atoi(argv[2]); int L,v[7]; long long w[3];
  fread(&L,4,1,F); fread(v,4,7,F); fread(w,8,3,F); int o=(L2-L)/2; if(o&1)o--; if(o<0)return 1;
  unsigned char*f=malloc((size_t)L*L),*g=calloc((size_t)L2*L2,1),*s=malloc(RB); fread(f,1,(size_t)L*L,F); fread(s,1,RB,F); fclose(F);
  for(size_t j=0;j<(size_t)L;j++) for(size_t i=0;i<(size_t)L;i++) g[(j+o)*L2+i+o]=f[j*L+i];
  for(int k=1;k<7;k++) v[k]+=o;  /* d не трогаем; i,j,i0,i1,j0,j1 */
  FILE*G=fopen(argv[3],"wb"); fwrite(&L2,4,1,G); fwrite(v,4,7,G); fwrite(w,8,3,G); fwrite(g,1,(size_t)L2*L2,G); fwrite(s,1,RB,G); fclose(G);
  printf("L %d -> %d, offset %d, n=%lld\n",L,L2,o,w[0]); return 0; }
