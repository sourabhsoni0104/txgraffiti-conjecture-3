// For every maximal matching M of an r-regular graph, test whether V(M) contains an
// independent dominating set of G (=> i(G) <= |M|).  Usage: vm n k file.scd [maxgraphs]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int n,k,m; static u64 adj[64]; static int eu[256],ev[256]; static u64 ALL;
static long nMM, nFail; static int found; static u64 allowed;
// search independent set J subset of 'allowed' dominating ALL
static void rec(u64 dom){
  if(found) return;
  if(dom==ALL){found=1;return;}
  u64 und=ALL&~dom; int bestc=999,bv=-1;
  for(u64 t=und;t;t&=t-1){int v=__builtin_ctzll(t); u64 c=(adj[v]|(1ULL<<v))&und&allowed; int pc=__builtin_popcountll(c); if(pc<bestc){bestc=pc;bv=v; if(pc==0) return;}}
  u64 c=(adj[bv]|(1ULL<<bv))&und&allowed;
  for(;c;c&=c-1){int w=__builtin_ctzll(c); rec(dom|adj[w]|(1ULL<<w)); if(found)return;}
}
static long gcount; static int printed;
static int MINSZ; static long nMinMM, nMinFail;
static void check_matching(u64 covered, int size, int*sel){
  if(size!=MINSZ) return; nMinMM++;
  nMM++;
  allowed=covered; found=0; rec(0);
  if(!found){ nFail++; nMinFail++; if(printed<0){printed++; printf("  FAIL graph#%ld |M|=%d M:",gcount,size); for(int t=0;t<size;t++) printf(" %d-%d",eu[sel[t]],ev[sel[t]]); printf(" | G:"); for(int a=0;a<m;a++) printf(" %d-%d",eu[a],ev[a]); printf("\n");} }
}
// enumerate maximal matchings: process edges in order, include/exclude; excluded edge must end up covered
static int sel[64]; static int sizepass;
static void enum_mm(int idx, u64 covered, int size){
  if(idx==m){ // maximality: every edge has a covered endpoint
    for(int a=0;a<m;a++) if(!((covered>>eu[a])&1) && !((covered>>ev[a])&1)) return;
    if(sizepass){ if(size<MINSZ) MINSZ=size; return;} check_matching(covered,size,sel); return; }
  int a=idx; int fu=(covered>>eu[a])&1, fv=(covered>>ev[a])&1;
  if(!fu && !fv){ sel[size]=a; enum_mm(idx+1, covered|(1ULL<<eu[a])|(1ULL<<ev[a]), size+1); }
  // exclude
  enum_mm(idx+1, covered, size);
}
int main(int argc,char**argv){
  n=atoi(argv[1]); k=atoi(argv[2]); FILE*f=fopen(argv[3],"rb"); long maxg=argc>4?atol(argv[4]):-1;
  int L=n*k/2; unsigned char code[4096]; int s; ALL=(1ULL<<n)-1;
  long failGraphs=0; long allFail=0;
  while((s=fgetc(f))!=EOF){
    if(fread(code+s,1,L-s,f)!=(size_t)(L-s)) break;
    int deg[64]={0}; m=0; int v=0; memset(adj,0,sizeof adj);
    for(int t=0;t<L;t++){int w=code[t]-1; while(deg[v]>=k) v++; eu[m]=v; ev[m]=w; m++; deg[v]++; deg[w]++; adj[v]|=1ULL<<w; adj[w]|=1ULL<<v;}
    gcount++; long before=nFail; long beforeMM=nMinMM; MINSZ=999; sizepass=1; enum_mm(0,0,0); sizepass=0; enum_mm(0,0,0); if(nFail>before) failGraphs++; if(nFail>before && (nFail-before)==(nMinMM-beforeMM)){ allFail++; printf("  ALL min-MMs fail in graph#%ld (%ld of them)\n",gcount,nMinMM-beforeMM);} 
    if(maxg>0 && gcount>=maxg) break;
  }
  printf("n=%d k=%d graphs=%ld min-maximal matchings=%ld fails=%ld graphsWithFailingMinMM=%ld graphsWhereAllMinMMfail=%ld\n",n,k,gcount,nMinMM,nMinFail,failGraphs,allFail);
}
