// For regular graphs and every maximal matching M: among all maximal independent sets I,
// take those maximizing |I∩C| (C=V(M)); among those minimizing |I∩U|. Check |I| <= |M|.
// Also report whether EVERY IDS maximizing |I∩C| satisfies |I|<=|M|.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int n,k,m; static u64 adj[64]; static int eu[256],ev[256]; static u64 ALL;
static u64 C; static int bestC, bestU_at_bestC, worstSize_at_bestC;
// enumerate all maximal independent sets (Bron-Kerbosch style on complement: simple recursion)
static void mis(u64 I, u64 cand, u64 excl){
  if(!cand && !excl){ // I maximal independent
    int c=__builtin_popcountll(I&C), u=__builtin_popcountll(I&~C);
    if(c>bestC){bestC=c; bestU_at_bestC=u; worstSize_at_bestC=c+u;}
    else if(c==bestC){ if(u<bestU_at_bestC) bestU_at_bestC=u; if(c+u>worstSize_at_bestC) worstSize_at_bestC=c+u; }
    return; }
  if(!cand) return;
  // pivot
  u64 P=cand|excl; int piv=__builtin_ctzll(P); u64 ext=cand & (adj[piv]|(1ULL<<piv));
  for(u64 t=ext;t;t&=t-1){int v=__builtin_ctzll(t); if(!((cand>>v)&1)) continue;
    u64 nb=adj[v]|(1ULL<<v);
    mis(I|(1ULL<<v), cand&~nb, excl&~nb);
    cand&=~(1ULL<<v); excl|=1ULL<<v; }
}
static long nMM, failLex, failAll; static int sel[64];
static void enum_mm(int idx,u64 cov,int size){
  if(idx==m){ for(int a=0;a<m;a++) if(!((cov>>eu[a])&1)&&!((cov>>ev[a])&1)) return;
    nMM++; C=cov; bestC=-1; bestU_at_bestC=999; worstSize_at_bestC=0; mis(0,ALL,0);
    if(bestC+bestU_at_bestC>size){ failLex++; if(failLex<=3){printf("  LEXFAIL |M|=%d bestC=%d U=%d M:",size,bestC,bestU_at_bestC); for(int t=0;t<size;t++)printf(" %d-%d",eu[sel[t]],ev[sel[t]]); printf("\n");}}
    if(worstSize_at_bestC>size) failAll++;
    return; }
  int a=idx; if(!((cov>>eu[a])&1)&&!((cov>>ev[a])&1)){ sel[size]=a; enum_mm(idx+1,cov|(1ULL<<eu[a])|(1ULL<<ev[a]),size+1);} 
  enum_mm(idx+1,cov,size);
}
int main(int argc,char**argv){
  n=atoi(argv[1]); k=atoi(argv[2]); FILE*f=fopen(argv[3],"rb"); int L=n*k/2; unsigned char code[4096]; int s; ALL=(1ULL<<n)-1; long g=0;
  while((s=fgetc(f))!=EOF){ if(fread(code+s,1,L-s,f)!=(size_t)(L-s)) break;
    int deg[64]={0}; m=0; int v=0; memset(adj,0,sizeof adj);
    for(int t=0;t<L;t++){int w=code[t]-1; while(deg[v]>=k) v++; eu[m]=v; ev[m]=w; m++; deg[v]++; deg[w]++; adj[v]|=1ULL<<w; adj[w]|=1ULL<<v;}
    g++; enum_mm(0,0,0); }
  printf("n=%d r=%d graphs=%ld maxmatchings=%ld lexFail=%ld (some IDS maximizing |I∩C| too big)=%ld\n",n,k,g,nMM,failLex,failAll);
}
