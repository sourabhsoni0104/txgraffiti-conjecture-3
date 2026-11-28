// Catch-Up exact solver v2: bounded-probe transposition table with replacement, null-window tests.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
typedef uint64_t u64;
static int N; static long long nodes;
typedef struct { u64 key; signed char lo, hi; unsigned char age; unsigned char pad; } ent;
static ent *H; static u64 HMASK; static unsigned char AGE;
static inline u64 hsh(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
#define PROBE 8
static ent* find(u64 key){ u64 i=hsh(key)&HMASK; for(int p=0;p<PROBE;p++){ ent*e=&H[(i+p)&HMASK]; if(e->key==key) return e; } return NULL; }
static void store(u64 key,int lo,int hi){ u64 i=hsh(key)&HMASK; ent*victim=NULL;
  for(int p=0;p<PROBE;p++){ ent*e=&H[(i+p)&HMASK]; if(e->key==key){ victim=e; break; } if(!e->key){ if(!victim) victim=e; } }
  if(!victim){ // replace: prefer entry with old age, else first slot
    for(int p=0;p<PROBE;p++){ ent*e=&H[(i+p)&HMASK]; if(e->age!=AGE){ victim=e; break; } }
    if(!victim) victim=&H[(i+(nodes&7))&HMASK]; victim->key=0; }
  if(victim->key!=key){ victim->key=key; victim->lo=-1; victim->hi=1; }
  if(lo>victim->lo) victim->lo=lo; if(hi<victim->hi) victim->hi=hi; victim->age=AGE; }
static int SUM[1<<16];
static inline int sumR(u64 R){ return SUM[R&0xFFFF]+SUM[(R>>16)&0xFFFF]+ (int)( ((R>>16)&0xFFFF)? 0:0 ) + 0; }
static int sumR_full(u64 R){ int s=0; while(R){ s+=__builtin_ctzll(R)+1; R&=R-1;} return s; }
static int V(u64 R, int s, int d, int alpha, int beta){ // s = sum(R)
  nodes++;
  if(!R) return d==0?0:-1;
  if(s<d) return -1;
  if(s==d) { /* must take everything -> tie, then opponent faces empty with d=0 -> draw */ return 0; }
  u64 key=(R|((u64)d<<40))+1;
  ent*e=find(key);
  if(e){ if(e->lo>=beta) return e->lo; if(e->hi<=alpha) return e->hi; if(e->lo==e->hi) return e->lo; if(e->lo>alpha) alpha=e->lo; if(e->hi<beta) beta=e->hi; }
  int a0=alpha, b0=beta; int best=-2;
  for(int x=N;x>=1;x--){ if(!((R>>(x-1))&1)) continue; u64 R2=R&~(1ULL<<(x-1)); int v;
    if(x>=d) v=-V(R2, s-x, x-d, -beta, -alpha);
    else v=V(R2, s-x, d-x, alpha, beta);
    if(v>best){ best=v; if(best>alpha) alpha=best; if(alpha>=beta) break; } }
  if(best<=a0) store(key,-1,best); else if(best>=b0) store(key,best,1); else store(key,best,best);
  return best; }
int main(int argc,char**argv){ int n1=atoi(argv[1]), n2=atoi(argv[2]); int logsz=atoi(argv[3]);
  HMASK=(1ULL<<logsz)-1; H=calloc(HMASK+1,sizeof(ent)); if(!H){printf("alloc fail\n");return 1;}
  for(N=n1;N<=n2;N++){ AGE++; nodes=0; clock_t t0=clock(); u64 ALLR=(1ULL<<N)-1; int T=N*(N+1)/2;
    int best=-2; char fm[70]; 
    for(int x=1;x<=N;x++){ int v=-V(ALLR&~(1ULL<<(x-1)), T-x, x, -1, 1); fm[x-1]= v==1?'W':v==0?'D':'L'; if(v>best)best=v; }
    fm[N]=0;
    printf("N=%2d T=%4d (%s) value(P1)=%s first-moves=%s nodes=%lld time=%.1fs\n",N,T,(T%2==0)?"even":"odd ",best==1?"WIN":best==0?"DRAW":"LOSS",fm,nodes,(double)(clock()-t0)/CLOCKS_PER_SEC); fflush(stdout); }
  return 0; }
