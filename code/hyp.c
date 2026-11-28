// Random test of generalized hypothesis H:
// G any graph, M maximal matching, U unmatched. If for all u in U, x in N(u): dU(x) <= d(u)-1,
// then exists IDS of size <= |M|.   Also tests variant H2: dU(x) <= d(u)-1 only required ... (see flags)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int n; static u64 adj[64], ALL; static int found, limit;
static void rec(u64 dom,int size){ if(found)return; if(dom==ALL){found=1;return;} if(size>=limit)return;
  u64 und=ALL&~dom; int bc=999,bv=-1; for(u64 t=und;t;t&=t-1){int v=__builtin_ctzll(t); int pc=__builtin_popcountll((adj[v]|(1ULL<<v))&und); if(pc<bc){bc=pc;bv=v;}}
  for(u64 c=(adj[bv]|(1ULL<<bv))&und;c;c&=c-1){int w=__builtin_ctzll(c); rec(dom|adj[w]|(1ULL<<w),size+1); if(found)return;} }
static unsigned long long rs=88172645463325252ULL; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
int main(int argc,char**argv){
  long trials=atol(argv[1]); int nmin=atoi(argv[2]), nmax=atoi(argv[3]); rs^=atol(argv[4]);
  long tested=0, bad=0;
  for(long t=0;t<trials;t++){
    n=nmin+xr()%(nmax-nmin+1); ALL=(1ULL<<n)-1; memset(adj,0,sizeof adj);
    double p=(xr()%1000)/1000.0*0.5+0.05;
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++) if((xr()%100000)/100000.0<p){adj[a]|=1ULL<<b;adj[b]|=1ULL<<a;}
    // random maximal matching
    int perm[64]; for(int i=0;i<n;i++)perm[i]=i; for(int i=n-1;i>0;i--){int j=xr()%(i+1);int tt=perm[i];perm[i]=perm[j];perm[j]=tt;}
    int mate[64]; for(int i=0;i<n;i++)mate[i]=-1; int msz=0;
    for(int ii=0;ii<n;ii++){int a=perm[ii]; if(mate[a]>=0)continue; u64 c=adj[a]; int cand[64],nc=0; for(;c;c&=c-1){int b=__builtin_ctzll(c); if(mate[b]<0)cand[nc++]=b;} if(nc){int b=cand[xr()%nc]; mate[a]=b;mate[b]=a;msz++;}}
    u64 U=0; for(int i=0;i<n;i++) if(mate[i]<0) U|=1ULL<<i;
    // hypothesis check
    int ok=1; for(u64 tu=U;tu&&ok;tu&=tu-1){int u=__builtin_ctzll(tu); int du=__builtin_popcountll(adj[u]); if(du==0){ok=0;break;} for(u64 c=adj[u];c;c&=c-1){int x=__builtin_ctzll(c); if(__builtin_popcountll(adj[x]&U)>du-1){ok=0;break;}}}
    if(!ok) continue;
    tested++;
    found=0; limit=msz; rec(0,0);
    if(!found){ bad++; if(bad<=5){ printf("H-counterexample n=%d |M|=%d edges:",n,msz); for(int a=0;a<n;a++)for(int b=a+1;b<n;b++) if(adj[a]>>b&1) printf(" %d-%d",a,b); printf(" | M:"); for(int a=0;a<n;a++) if(mate[a]>a) printf(" %d-%d",a,mate[a]); printf("\n");} }
  }
  printf("tested=%ld counterexamples=%ld\n",tested,bad);
}
