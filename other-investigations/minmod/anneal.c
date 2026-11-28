// Simulated annealing: find an n-subset A of Z_N whose "collision count" c(A) = (#size-n multisets with sum == sum(A)) - 1 is 0.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int n,N; static int A[32];
static unsigned long long rs=88172645463325252ULL; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static double f[33][4096], g[33][4096];
static double cost(){ int S=0; for(int i=0;i<n;i++) S=(S+A[i])%N;
  for(int j=0;j<=n;j++) for(int s=0;s<N;s++) f[j][s]=0; f[0][0]=1;
  for(int i=0;i<n;i++){ for(int j=0;j<=n;j++) for(int s=0;s<N;s++) g[j][s]=0;
    for(int j=0;j<=n;j++) for(int s=0;s<N;s++) if(f[j][s]!=0){ double v=f[j][s]; int ss=s; for(int m=0;j+m<=n;m++){ g[j+m][ss]+=v; ss+=A[i]; if(ss>=N) ss-=N; } }
    for(int j=0;j<=n;j++) for(int s=0;s<N;s++) f[j][s]=g[j][s]; }
  return f[n][S]-1.0; }
static int inA(int v,int skip){ for(int i=0;i<n;i++) if(i!=skip && A[i]==v) return 1; return 0; }
int main(int argc,char**argv){ n=atoi(argv[1]); N=atoi(argv[2]); long iters=atol(argv[3]); rs^=atol(argv[4])*0x9E3779B97F4A7C15ULL; int restarts=atoi(argv[5]);
  double best_overall=1e18;
  for(int r=0;r<restarts;r++){
    for(int i=0;i<n;i++){ int v; do{ v=xr()%N; }while(inA(v,i)); A[i]=v; }
    double c=cost(), best=c;
    for(long it=0; it<iters && c>0; it++){
      double T=2.0*(1.0-(double)it/iters)+0.05;
      int i=xr()%n; int old=A[i]; int v; do{ v=xr()%N; }while(inA(v,i));
      A[i]=v; double c2=cost();
      if(c2<=c || (double)(xr()%1000000)/1e6 < exp(-(c2-c)/T)){ c=c2; if(c<best)best=c; } else A[i]=old;
    }
    if(best<best_overall) best_overall=best;
    if(c==0){ printf("VALID SET FOUND n=%d N=%d :",n,N); for(int i=0;i<n;i++) printf(" %d",A[i]); printf("\n"); return 0; }
  }
  int lg=0; while((1<<(lg+1))<=n) lg++;
  printf("n=%d N=%d (conjectured min %d): no valid set found; best collision count %.0f\n",n,N,(1<<n)-(1<<lg),best_overall); return 0; }
