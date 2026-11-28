// Exact solver for Catch-Up on {1..N}.  V(R,d): value for player to move, who is behind by d>=0
// (d==0 only at the start of a turn).  Values: +1 win, 0 draw, -1 loss.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int N; static long long nodes;
// hash table: key = R | (d<<40); value stored with bounds (lower/upper) for alpha-beta
typedef struct { u64 key; signed char lo, hi; } ent;
static ent *H; static u64 HMASK;
static inline u64 hsh(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
static ent* lookup(u64 key){ u64 i=hsh(key)&HMASK; while(H[i].key && H[i].key!=key) i=(i+1)&HMASK; return &H[i]; }
static int sumR(u64 R){ int s=0; while(R){ s+=__builtin_ctzll(R)+1; R&=R-1;} return s; }
static int V(u64 R, int d, int alpha, int beta){
  nodes++;
  if(!R) return d==0?0:-1;
  int s=sumR(R);
  if(s<d) return -1;
  u64 key=(R|((u64)d<<40))+1;
  ent*e=lookup(key);
  if(e->key){ if(e->lo>=beta) return e->lo; if(e->hi<=alpha) return e->hi; if(e->lo==e->hi) return e->lo; if(e->lo>alpha) alpha=e->lo; if(e->hi<beta) beta=e->hi; }
  int a0=alpha, b0=beta; int best=-2;
  // move ordering: largest numbers first
  for(int x=N;x>=1 && best<beta;x--){ if(!((R>>(x-1))&1)) continue; u64 R2=R&~(1ULL<<(x-1)); int v;
    if(x>=d && !(d>0 && x<d)){ // turn ends (d==0 always ends after one pick)
      if(d==0 || x>=d) v=-V(R2, x-d, -beta, -(best>alpha?best:alpha));
      else v=0; }
    else v=V(R2, d-x, (best>alpha?best:alpha), beta);
    if(v>best) best=v; if(best>alpha) alpha=best; }
  // store bounds
  e=lookup(key); if(!e->key){ e->key=key; e->lo=-1; e->hi=1; }
  if(best<=a0){ if(best<e->hi) e->hi=best; }
  else if(best>=b0){ if(best>e->lo) e->lo=best; }
  else { e->lo=e->hi=best; }
  return best; }
int main(int argc,char**argv){ int n1=atoi(argv[1]), n2=atoi(argv[2]); int logsz=atoi(argv[3]);
  HMASK=(1ULL<<logsz)-1; H=calloc(HMASK+1,sizeof(ent));
  for(N=n1;N<=n2;N++){ memset(H,0,(HMASK+1)*sizeof(ent)); nodes=0; u64 ALLR=(N==64)?~0ULL:((1ULL<<N)-1);
    // first move: P1 takes exactly one x; then P2 is behind by x
    int best=-2, bestx=-1; int vals[65];
    for(int x=1;x<=N;x++){ int v=-V(ALLR&~(1ULL<<(x-1)), x, -1, 1); vals[x]=v; if(v>best){best=v;bestx=x;} }
    int T=N*(N+1)/2;
    printf("N=%2d T=%4d (%s) value for P1 = %s   [first moves:",N,T,(T%2==0)?"even":"odd ",best==1?"WIN":best==0?"DRAW":"LOSS");
    for(int x=1;x<=N;x++) printf(" %c",vals[x]==1?'W':vals[x]==0?'D':'L'); printf("] nodes=%lld\n",nodes); fflush(stdout); }
  return 0; }
