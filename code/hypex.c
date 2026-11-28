// Exhaustive test of hypothesis H on all labeled graphs with n vertices and all maximal matchings.
// H: if for every unmatched u and neighbor x: dU(x) <= d(u)-1 (and d(u)>=1), then i(G) <= |M|.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int n; static u64 adj[64], ALL; static int found, limit;
static void rec(u64 dom,int size){ if(found)return; if(dom==ALL){found=1;return;} if(size>=limit)return;
  u64 und=ALL&~dom; int bc=999,bv=-1; for(u64 t=und;t;t&=t-1){int v=__builtin_ctzll(t); int pc=__builtin_popcountll((adj[v]|(1ULL<<v))&und); if(pc<bc){bc=pc;bv=v;}}
  for(u64 c=(adj[bv]|(1ULL<<bv))&und;c;c&=c-1){int w=__builtin_ctzll(c); rec(dom|adj[w]|(1ULL<<w),size+1); if(found)return;} }
static int eu[64],ev[64],m; static int iG; static long tested,bad;
static int sel[64];
static void enum_mm(int idx,u64 cov,int size){
  if(size>=iG) { /* any maximal matching with size>=i(G) is fine; prune: but still must be maximal; skip */ return; }
  if(idx==m){ for(int a=0;a<m;a++) if(!((cov>>eu[a])&1)&&!((cov>>ev[a])&1)) return;
    u64 U=ALL&~cov; int ok=1;
    for(u64 tu=U;tu&&ok;tu&=tu-1){int u=__builtin_ctzll(tu); int du=__builtin_popcountll(adj[u]); if(du==0){ok=0;break;} for(u64 c=adj[u];c;c&=c-1){int x=__builtin_ctzll(c); if(__builtin_popcountll(adj[x]&U)>du-1){ok=0;break;}}}
    if(!ok) return; tested++; bad++; // size < iG means counterexample
    if(bad<=10){ printf("H-counterexample n=%d i=%d |M|=%d edges:",n,iG,size); for(int a=0;a<m;a++) printf(" %d-%d",eu[a],ev[a]); printf(" | M:"); for(int t=0;t<size;t++) printf(" %d-%d",eu[sel[t]],ev[sel[t]]); printf("\n"); }
    return; }
  int a=idx; if(!((cov>>eu[a])&1)&&!((cov>>ev[a])&1)){ sel[size]=a; enum_mm(idx+1,cov|(1ULL<<eu[a])|(1ULL<<ev[a]),size+1);} 
  enum_mm(idx+1,cov,size);
}
int main(int argc,char**argv){
  n=atoi(argv[1]); ALL=(1ULL<<n)-1; int np=n*(n-1)/2; int pu[64],pv[64],t=0; for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){pu[t]=a;pv[t]=b;t++;}
  long graphs=0;
  for(u64 mask=0; mask < (1ULL<<np); mask++){
    // canonical-ish pruning: require vertex 0 to have max degree? skip; brute force
    memset(adj,0,sizeof adj); m=0; for(int e=0;e<np;e++) if(mask>>e&1){adj[pu[e]]|=1ULL<<pv[e]; adj[pv[e]]|=1ULL<<pu[e]; eu[m]=pu[e]; ev[m]=pv[e]; m++;}
    graphs++;
    // i(G)
    int k=1; while(1){found=0;limit=k;rec(0,0); if(found)break; k++;} iG=k;
    enum_mm(0,0,0);
  }
  printf("n=%d graphs=%ld counterexample-matchings=%ld\n",n,graphs,bad);
}
