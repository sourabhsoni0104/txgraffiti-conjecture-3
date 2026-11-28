// Full value table V(R,d) for all R subset of {1..n}, 0<=d<=n. Print statistics to find a rule.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int n; static signed char *T; // T[R*(n+1)+d] : -1,0,1 ; 2 = unknown
static int sumR(unsigned R){int s=0;for(int x=1;x<=n;x++) if(R>>(x-1)&1) s+=x; return s;}
static int V(unsigned R,int d){ if(!R) return d==0?0:-1; int s=sumR(R); if(s<d) return -1;
  signed char*e=&T[(size_t)R*(n+1)+d]; if(*e!=2) return *e;
  int best=-2; for(int x=1;x<=n;x++) if(R>>(x-1)&1){ unsigned R2=R&~(1u<<(x-1)); int v = (x>=d)? -V(R2,x-d) : V(R2,d-x); if(v>best) best=v; }
  *e=best; return best; }
int main(int argc,char**argv){ n=atoi(argv[1]); size_t sz=((size_t)1<<n)*(n+1); T=malloc(sz); memset(T,2,sz);
  // statistics: for each (parity of s-d, d==0?) count outcomes
  long cnt[2][3]={{0}}; long mism=0;
  for(unsigned R=1;R<(1u<<n);R++) for(int d=0;d<=n;d++){ int s=sumR(R); if(s<d) continue; int v=V(R,d); cnt[(s-d)&1][v+1]++; }
  printf("n=%d: (s-d even): L=%ld D=%ld W=%ld | (s-d odd): L=%ld D=%ld W=%ld\n",n,cnt[0][0],cnt[0][1],cnt[0][2],cnt[1][0],cnt[1][1],cnt[1][2]);
  // print value for intervals R={1..m} and all d
  for(int m=1;m<=n;m++){ unsigned R=(1u<<m)-1; printf("R={1..%d}: ",m); for(int d=0;d<=m;d++){int v=V(R,d); printf("%c",v==1?'W':v==0?'D':'L');} printf("\n"); }
  return 0; }
