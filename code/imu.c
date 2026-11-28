// Check TxGraffiti Conjecture 3: for r-regular G, i(G) <= mu*(G).
// Reads Meringer shortcode (.scd) files. Usage: imu n k file.scd
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int N; static u64 ADJ[64]; static u64 ALL; static int found; static int limit;
// search for independent dominating set of size <= limit; dom = dominated set
static void rec(u64 dom, int size){
  if(found) return;
  if(dom==ALL){ found=1; return; }
  if(size>=limit) return;
  // choose undominated v minimizing candidates
  u64 und = ALL & ~dom; int bestc=999; int bv=-1;
  for(u64 t=und;t;t&=t-1){ int v=__builtin_ctzll(t); u64 c=(ADJ[v]|(1ULL<<v))&und; int pc=__builtin_popcountll(c); if(pc<bestc){bestc=pc;bv=v; if(pc<=1)break;} }
  u64 c=(ADJ[bv]|(1ULL<<bv))&und;
  for(;c;c&=c-1){ int w=__builtin_ctzll(c); rec(dom|ADJ[w]|(1ULL<<w), size+1); if(found) return; }
}
static int has_ids_le(int n, u64*adj, int lim){ N=n; memcpy(ADJ,adj,sizeof(u64)*n); ALL=(n==64)?~0ULL:((1ULL<<n)-1); found=0; limit=lim; rec(0,0); return found; }
static int min_ids(int n, u64*adj, int lo){ int k=lo; while(!has_ids_le(n,adj,k)) k++; return k; }
int main(int argc,char**argv){
  int n=atoi(argv[1]), k=atoi(argv[2]); FILE*f=fopen(argv[3],"rb"); if(!f){perror("open");return 1;}
  int L=n*k/2; unsigned char code[4096]; long cnt=0, bad=0, eq=0; int s;
  int maxdiff=-99;
  while((s=fgetc(f))!=EOF){
    if(fread(code+s,1,L-s,f)!=(size_t)(L-s)){fprintf(stderr,"trunc\n");break;}
    // decode edges
    int deg[64]={0}; int eu[2048],ev[2048]; int m=0; int v=0; u64 adj[64]; memset(adj,0,sizeof adj);
    for(int t=0;t<L;t++){ int w=code[t]-1; while(deg[v]>=k) v++; eu[m]=v; ev[m]=w; m++; deg[v]++; deg[w]++; adj[v]|=1ULL<<w; adj[w]|=1ULL<<v; }
    // sanity
    for(int x=0;x<n;x++) if(__builtin_popcountll(adj[x])!=k){fprintf(stderr,"not regular graph %ld\n",cnt);return 2;}
    if(m>64){fprintf(stderr,"too many edges\n");return 3;}
    // line graph
    u64 ladj[64]; memset(ladj,0,sizeof ladj);
    for(int a=0;a<m;a++) for(int b=a+1;b<m;b++) if(eu[a]==eu[b]||eu[a]==ev[b]||ev[a]==eu[b]||ev[a]==ev[b]){ladj[a]|=1ULL<<b; ladj[b]|=1ULL<<a;}
    int lb=(m+(2*k-1)-1)/(2*k-1);
    int mustar=min_ids(m,ladj,lb);
    int ok=has_ids_le(n,adj,mustar);
    cnt++;
    if(!ok){ bad++; int ig=min_ids(n,adj,mustar+1); printf("COUNTEREXAMPLE #%ld: i=%d mu*=%d edges:",cnt,ig,mustar); for(int a=0;a<m;a++) printf(" %d-%d",eu[a],ev[a]); printf("\n"); fflush(stdout);} 
    else { int ig=min_ids(n,adj,1); if(ig==mustar) eq++; if(ig-mustar>maxdiff) maxdiff=ig-mustar; }
  }
  printf("n=%d k=%d graphs=%ld counterexamples=%ld equality=%ld max(i-mu*)=%d\n",n,k,cnt,bad,eq,maxdiff);
  return 0;
}
