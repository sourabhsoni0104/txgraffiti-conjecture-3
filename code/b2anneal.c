// Local search for unsatisfiable (3,B2)-SAT formulas (each literal exactly twice, 3 distinct vars per clause).
// Objective: number of satisfying assignments (bitsliced brute force, k<=24). Then compute deficit exactly
// by branch&bound over partial assignments: deficit = min (#unsat - #free) s.t. every free var has both
// literals in unsat clauses.   usage: b2search k iters seed restarts
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static unsigned long long rs; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static int k, mcl; static int cl[128][3];
static u64 *col[64]; static int W; // literal columns
static void build_cols(){ W = (k>=6)? (1<<(k-6)) : 1; for(int v=0;v<k;v++){ if(!col[2*v]){col[2*v]=malloc(8*W); col[2*v+1]=malloc(8*W);} for(int w=0;w<W;w++){ u64 x=0; for(int b=0;b<64;b++){ u64 a=((u64)w<<6)|b; if((a>>v)&1) x|=1ULL<<b; } if(k<6){ /* mask unused */ } col[2*v][w]=x; col[2*v+1][w]=~x; } } }
static long count_sat(){ static u64 acc[1<<18]; for(int w=0;w<W;w++) acc[w]=~0ULL; if(k<6){ acc[0]= (1ULL<<(1<<k))-1; }
  for(int c=0;c<mcl;c++){ u64*a=col[cl[c][0]],*b=col[cl[c][1]],*d=col[cl[c][2]]; for(int w=0;w<W;w++) acc[w]&= (a[w]|b[w]|d[w]); }
  long s=0; for(int w=0;w<W;w++) s+=__builtin_popcountll(acc[w]); return s; }
static int valid_clause(int c){ int a=cl[c][0]>>1,b=cl[c][1]>>1,d=cl[c][2]>>1; return a!=b&&a!=d&&b!=d; }
// ---- deficit via branch and bound ----
static int st[64]; static int best; static int occ[64][2]; // occurrences of literal l: clause indices
static void dfs(int v){
  // compute lower bound: clauses fully decided unsat so far etc. simple: evaluate at leaves with pruning on partial
  if(v==k){ int unsat=0; static int cov[128]; memset(cov,0,sizeof(int)*2*k);
    for(int c=0;c<mcl;c++){ int s=0; for(int j=0;j<3;j++){int l=cl[c][j], x=l>>1, ng=l&1; if(st[x]!=2 && st[x]!=ng){s=1;break;}} if(!s){unsat++; for(int j=0;j<3;j++) cov[cl[c][j]]=1;} }
    int fr=0; for(int x=0;x<k;x++) if(st[x]==2){fr++; if(!cov[2*x]||!cov[2*x+1]) return;}
    if(unsat-fr<best) best=unsat-fr; return; }
  if(best<=0) return;
  // prune: count clauses whose vars all < v and are unsat; free count so far f; remaining vars at most (k-v) more free
  int unsat=0, fr=0; for(int x=0;x<v;x++) if(st[x]==2) fr++;
  for(int c=0;c<mcl;c++){ int mx=0, s=0; for(int j=0;j<3;j++){int l=cl[c][j],x=l>>1,ng=l&1; if(x>=v){mx=1;continue;} if(st[x]!=2&&st[x]!=ng){s=1;break;}} if(!s&&!mx) unsat++; }
  if(unsat-fr-(k-v) >= best) return;
  for(int s=0;s<3;s++){ st[v]=s; dfs(v+1); if(best<=0) return; }
}
int main(int argc,char**argv){ k=atoi(argv[1]); long iters=atol(argv[2]); rs=0xABCDEF12345ULL^(atol(argv[3])*0x9E3779B97F4A7C15ULL); int restarts=atoi(argv[4]);
  mcl=4*k/3; build_cols(); int found=0;
  for(int rr=0; rr<restarts; rr++){
    // random valid formula
    while(1){ int slots[256],ns=0; for(int l=0;l<2*k;l++){slots[ns++]=l;slots[ns++]=l;} for(int i=ns-1;i>0;i--){int j=xr()%(i+1);int t=slots[i];slots[i]=slots[j];slots[j]=t;}
      int ok=1; for(int c=0;c<mcl;c++){ for(int j=0;j<3;j++) cl[c][j]=slots[3*c+j]; if(!valid_clause(c)){ok=0;break;} } if(ok) break; }
    long cur=count_sat();
    for(long it=0; it<iters && cur>0; it++){
      int c1=xr()%mcl, c2=xr()%mcl; if(c1==c2) continue; int j1=xr()%3, j2=xr()%3;
      int t=cl[c1][j1]; cl[c1][j1]=cl[c2][j2]; cl[c2][j2]=t;
      if(!valid_clause(c1)||!valid_clause(c2)){ t=cl[c1][j1]; cl[c1][j1]=cl[c2][j2]; cl[c2][j2]=t; continue; }
      long nw=count_sat();
      double T=0.3+2.0*(1.0-(double)it/iters); double pr=(nw<=cur)?1.0:__builtin_exp(-(double)(nw-cur)/T); if((xr()%1000000)/1e6<pr){ cur=nw; } else { t=cl[c1][j1]; cl[c1][j1]=cl[c2][j2]; cl[c2][j2]=t; }
    }
    if(cur==0){ found++; best=999; dfs(0);
      printf("UNSAT formula (restart %d) deficit=%d :",rr,best); for(int c=0;c<mcl;c++) printf(" (%s%d %s%d %s%d)",(cl[c][0]&1)?"-":"",(cl[c][0]>>1)+1,(cl[c][1]&1)?"-":"",(cl[c][1]>>1)+1,(cl[c][2]&1)?"-":"",(cl[c][2]>>1)+1); printf("\n"); fflush(stdout);
      if(best>=1){ printf("*** COUNTEREXAMPLE CANDIDATE ***\n"); }
    } else { printf("restart %d: min #SAT reached %ld\n",rr,cur); fflush(stdout);} }
  printf("done k=%d unsat found=%d\n",k,found);
}
