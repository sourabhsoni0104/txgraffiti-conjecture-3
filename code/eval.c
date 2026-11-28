// Read graphs as lines: n m u1 v1 u2 v2 ... ; print n, regularity, i(G), mu*(G)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
typedef struct { u64 w[2]; } bs; // up to 128 vertices
static int N; static bs ADJ[128]; static bs ALLB; static int found, limit;
static inline int bs_eq(bs a,bs b){return a.w[0]==b.w[0]&&a.w[1]==b.w[1];}
static inline bs bs_or(bs a,bs b){bs r={{a.w[0]|b.w[0],a.w[1]|b.w[1]}};return r;}
static inline bs bs_andnot(bs a,bs b){bs r={{a.w[0]&~b.w[0],a.w[1]&~b.w[1]}};return r;}
static inline bs bs_and(bs a,bs b){bs r={{a.w[0]&b.w[0],a.w[1]&b.w[1]}};return r;}
static inline int bs_pc(bs a){return __builtin_popcountll(a.w[0])+__builtin_popcountll(a.w[1]);}
static inline bs bs_bit(int v){bs r={{0,0}}; r.w[v>>6]|=1ULL<<(v&63); return r;}
static void rec(bs dom,int size){ if(found)return; if(bs_eq(dom,ALLB)){found=1;return;} if(size>=limit)return;
  bs und=bs_andnot(ALLB,dom); int bc=999,bv=-1; int maxd=0;
  for(int h=0;h<2;h++) for(u64 t=und.w[h];t;t&=t-1){int v=h*64+__builtin_ctzll(t); bs c=bs_and(bs_or(ADJ[v],bs_bit(v)),und); int pc=bs_pc(c); if(pc>maxd)maxd=pc; if(pc<bc){bc=pc;bv=v;}}
  // lower bound: need at least ceil(|und|/maxd) more
  int nu=bs_pc(und); if(size+(nu+maxd-1)/maxd>limit) return;
  bs c=bs_and(bs_or(ADJ[bv],bs_bit(bv)),und);
  for(int h=0;h<2;h++) for(u64 t=c.w[h];t;t&=t-1){int w=h*64+__builtin_ctzll(t); rec(bs_or(dom,bs_or(ADJ[w],bs_bit(w))),size+1); if(found)return;} }
static int min_ids(int n, bs*adj, int lo){ N=n; memcpy(ADJ,adj,sizeof(bs)*n); memset(&ALLB,0,sizeof ALLB); for(int v=0;v<n;v++) ALLB=bs_or(ALLB,bs_bit(v)); int k=lo; while(1){found=0;limit=k;rec(ALLB.w[0]==0&&ALLB.w[1]==0?ALLB:(bs){{0,0}},0); if(found)return k; k++;} }
int main(){ int n,m; while(scanf("%d %d",&n,&m)==2){ int eu[1024],ev[1024]; bs adj[128]; memset(adj,0,sizeof adj); int deg[128]={0};
  for(int i=0;i<m;i++){scanf("%d %d",&eu[i],&ev[i]); adj[eu[i]]=bs_or(adj[eu[i]],bs_bit(ev[i])); adj[ev[i]]=bs_or(adj[ev[i]],bs_bit(eu[i])); deg[eu[i]]++; deg[ev[i]]++;}
  int mn=999,mx=0; for(int v=0;v<n;v++){if(deg[v]<mn)mn=deg[v]; if(deg[v]>mx)mx=deg[v];}
  if(m>128){printf("too many edges\n");continue;}
  bs ladj[128]; memset(ladj,0,sizeof ladj);
  for(int a=0;a<m;a++)for(int b=a+1;b<m;b++) if(eu[a]==eu[b]||eu[a]==ev[b]||ev[a]==eu[b]||ev[a]==ev[b]){ladj[a]=bs_or(ladj[a],bs_bit(b)); ladj[b]=bs_or(ladj[b],bs_bit(a));}
  int ms=min_ids(m,ladj,1); int ig=min_ids(n,adj,1);
  printf("n=%d m=%d deg[%d,%d] i=%d mu*=%d %s\n",n,m,mn,mx,ig,ms, ig>ms?"COUNTEREXAMPLE":""); fflush(stdout);} }
