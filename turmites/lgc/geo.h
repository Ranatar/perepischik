// геометрия «радиуса»: TA,TB=0 — круг; иначе квадрат с ребром вдоль (TA,TB) и (-TB,TA): rr — L∞ в повёрнутых осях, n — нормаль грани
static int TA=0,TB=0;
static void geo_init(void){char*s=getenv("TILT"); if(s) sscanf(s,"%d %d",&TA,&TB);}
static double geo(double dx,double dy,double*nx,double*ny){
 if(!TA&&!TB){double rr=hypot(dx,dy); if(rr>0){*nx=dx/rr;*ny=dy/rr;} else *nx=*ny=0; return rr;}
 double L=hypot(TA,TB), ux=TA/L,uy=TB/L, vx=-TB/L,vy=TA/L; double u=dx*ux+dy*uy, v=dx*vx+dy*vy;
 if(fabs(u)>=fabs(v)){double sg=u>0?1:-1; *nx=sg*ux;*ny=sg*uy; return fabs(u);} else {double sg=v>0?1:-1; *nx=sg*vx;*ny=sg*vy; return fabs(v);} }
