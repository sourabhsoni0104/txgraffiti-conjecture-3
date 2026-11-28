// Test whether a fixed simple strategy guarantees >= draw for P1 (with a chosen first move) or P2, vs all opponent play.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n; static int STRAT;
// choose move for strategy player at state (R,d)
static int pick(u64 R,int d){
  int smallest_ge=-1, largest=-1, smallest=-1;
  for(int x=1;x<=n;x++) if(R>>(x-1)&1){ if(smallest<0) smallest=x; largest=x; if(x>=d && smallest_ge<0) smallest_ge=x; }
  switch(STRAT){
    case 1: return smallest_ge>0? smallest_ge : largest;               // minimal overshoot, else largest
    case 2: return largest;                                             // always largest
    case 3: if(d==0) return smallest; return smallest_ge>0? smallest_ge: largest;
    case 4: { // exact tie if possible; else minimal overshoot; else largest
      if(d>0 && (R>>(d-1)&1)) return d; return smallest_ge>0? smallest_ge: largest; }
    case 5: return smallest_ge>0? smallest_ge : smallest;              // minimal overshoot, else smallest
  }
  return largest; }
// W(R,d,me): worst-case value (for the strategy player) ; me=1 if strategy player to move
typedef struct{u64 key; signed char v;} ent; static ent*H; static u64 HM;
static inline u64 hh(u64 k){k^=k>>33;k*=0xff51afd7ed558ccdULL;k^=k>>33;k*=0xc4ceb9fe1a85ec53ULL;k^=k>>33;return k;}
static int sumR(u64 R){int s=0; while(R){s+=__builtin_ctzll(R)+1;R&=R-1;} return s;}
static int W(u64 R,int d,int me){ // value from strategy player's perspective
  if(!R) return (d==0)?0:(me?-1:1);
  int s=sumR(R); if(s<d) return me?-1:1;
  u64 key=((R|((u64)d<<40))<<1|me)+1; u64 i=hh(key)&HM; while(H[i].key&&H[i].key!=key) i=(i+1)&HM; if(H[i].key) return H[i].v;
  int res;
  if(me){ int x=pick(R,d); u64 R2=R&~(1ULL<<(x-1)); res = (x>=d)? W(R2,x-d,0) : W(R2,d-x,1); }
  else { res=2; for(int x=1;x<=n;x++) if(R>>(x-1)&1){ u64 R2=R&~(1ULL<<(x-1)); int v=(x>=d)? W(R2,x-d,1): W(R2,d-x,0); if(v<res) res=v; } }
  H[i].key=key; H[i].v=res; return res; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); HM=(1ULL<<26)-1; H=calloc(HM+1,sizeof(ent));
  for(STRAT=1;STRAT<=5;STRAT++){ printf("strategy %d:\n",STRAT);
    for(n=n1;n<=n2;n++){ int T=n*(n+1)/2; if(T%2) continue; memset(H,0,(HM+1)*sizeof(ent)); u64 ALL=(1ULL<<n)-1;
      // P2 uses strategy: P1 first move x arbitrary
      int p2=2; for(int x=1;x<=n;x++){ int v=W(ALL&~(1ULL<<(x-1)),x,1); if(v<p2) p2=v; }
      // P1 uses strategy incl. first move: try each first move, report best guaranteed
      int p1best=-2,bx=-1; for(int x=1;x<=n;x++){ int v=W(ALL&~(1ULL<<(x-1)),x,0); if(v>p1best){p1best=v;bx=x;} }
      printf("  N=%2d: P2-with-strategy guarantees %s ; P1-with-strategy (best first move %d) guarantees %s\n",n,p2==1?"WIN":p2==0?"DRAW":"LOSS",bx,p1best==1?"WIN":p1best==0?"DRAW":"LOSS"); fflush(stdout);} }
  return 0; }
