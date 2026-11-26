// ./bbox RULE TMAX : моменты расширения рамки (bbox) муравья; печать t side xmin xmax ymin ymax ones
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define N 4096
static uint8_t g[(long)N*N];
static const int DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
int main(int argc,char**argv){
  int rule=atoi(argv[1]); long T=atol(argv[2]);
  int wc[4],tn[4],ns[4];
  for(int e=0;e<4;e++){int b=(rule>>(4*e))&15; wc[e]=b&1; tn[e]=(b>>1)&3; ns[e]=(b>>3)&1;}
  int x=N/2,y=N/2,d=0,s=0; int x0=x,x1=x,y0=y,y1=y; long ones=0;
  for(long t=0;t<T;t++){
    uint8_t*c=&g[(long)y*N+x]; int e=s*2+*c;
    ones+= wc[e]-*c; *c=wc[e];
    d=(d+tn[e])&3; s=ns[e]; x+=DX[d]; y+=DY[d];
    int side=0;
    if(x<x0){x0=x;side=1;} else if(x>x1){x1=x;side=2;} else if(y<y0){y0=y;side=3;} else if(y>y1){y1=y;side=4;}
    if(side){printf("%ld %d %d %d %d %d %ld %d\n",t+1,side,x0-N/2,x1-N/2,y0-N/2,y1-N/2,ones,s); fflush(stdout);}
    if(x<2||y<2||x>N-3||y>N-3){printf("edge %ld\n",t);return 0;}
  }
  printf("end %ld ones %ld\n",T,ones); return 0;
}
