// Random-walk / hill-climb over r-regular graphs (double edge swaps) seeking i(G) > mu*(G).
// usage: climb n r steps seed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
typedef struct { u64 w[2]; } bs;
static inline bs bor(bs a,bs b){bs r={{a.w[0]|b.w[0],a.w[1]|b.w[1]}};return r;}
static inline bs bandn(bs a,bs b){bs r={{a.w[0]&~b.w[0],a.w[1]&~b.w[1]}};return r;}
static inline bs band(bs a,bs b){bs r={{a.w[0]&b.w[0],a.w[1]&b.w[1]}};return r;}
static inline int bpc(bs a){return __builtin_popcountll(a.w[0])+__builtin_popcountll(a.w[1]);}
static inline bs bbit(int v){bs r={{0,0}}; r.w[v>>6]|=1ULL<<(v&63); return r;}
static inline int beq(bs a,bs b){return a.w[0]==b.w[0]&&a.w[1]==b.w[1];}
static int N; static bs A[128]; static bs ALLB; static int found,limit,maxdeg;
static void rec(bs dom,int size){ if(found)return; if(beq(dom,ALLB)){found=1;return;} if(size>=limit)return;
  bs und=bandn(ALLB,dom); int bc=999,bv=-1;
  for(int h=0;h<2;h++) for(u64 t=und.w[h];t;t&=t-1){int v=h*64+__builtin_ctzll(t); int pc=bpc(band(bor(A[v],bbit(v)),und)); if(pc<bc){bc=pc;bv=v;}}
  int nu=bpc(und); if(size+(nu+maxdeg)/(maxdeg+1)>limit) return;
  bs c=band(bor(A[bv],bbit(bv)),und);
  for(int h=0;h<2;h++) for(u64 t=c.w[h];t;t&=t-1){int w=h*64+__builtin_ctzll(t); rec(bor(dom,bor(A[w],bbit(w))),size+1); if(found)return;} }
static int has_le(int n,bs*adj,int lim,int md){N=n; memcpy(A,adj,sizeof(bs)*n); memset(&ALLB,0,sizeof ALLB); for(int v=0;v<n;v++) ALLB=bor(ALLB,bbit(v)); maxdeg=md; found=0; limit=lim; bs z={{0,0}}; rec(z,0); return found;}
static unsigned long long rs; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static int n,r,m; static int eu[512],ev[512];
static int build_random(){ // pairing model
  int pts[1024]; int np=n*r; for(int i=0;i<np;i++) pts[i]=i/r;
  for(int tries=0;tries<100000;tries++){
    for(int i=np-1;i>0;i--){int j=xr()%(i+1);int t=pts[i];pts[i]=pts[j];pts[j]=t;}
    int ok=1; m=0; static unsigned char M[128][128]; memset(M,0,sizeof M);
    for(int i=0;i<np;i+=2){int a=pts[i],b=pts[i+1]; if(a==b||M[a][b]){ok=0;break;} M[a][b]=M[b][a]=1; eu[m]=a;ev[m]=b;m++;}
    if(ok) return 1; }
  return 0; }
static int evaluate(int*ig,int*ms){
  bs adj[128]; memset(adj,0,sizeof adj); for(int i=0;i<m;i++){adj[eu[i]]=bor(adj[eu[i]],bbit(ev[i])); adj[ev[i]]=bor(adj[ev[i]],bbit(eu[i]));}
  bs ladj[128]; memset(ladj,0,sizeof ladj);
  for(int a=0;a<m;a++)for(int b=a+1;b<m;b++) if(eu[a]==eu[b]||eu[a]==ev[b]||ev[a]==eu[b]||ev[a]==ev[b]){ladj[a]=bor(ladj[a],bbit(b)); ladj[b]=bor(ladj[b],bbit(a));}
  int lo=(m+2*r-2)/(2*r-1); int k=lo; while(!has_le(m,ladj,k,2*r-2)) k++; *ms=k;
  int ok=has_le(n,adj,k,r); if(ok){ int j=1; while(!has_le(n,adj,j,r)) j++; *ig=j; } else { *ig=k+1; }
  return *ig-*ms; }
int main(int argc,char**argv){ n=atoi(argv[1]); r=atoi(argv[2]); long steps=atol(argv[3]); rs=0x9E3779B97F4A7C15ULL^(atol(argv[4])*2654435761ULL);
  if(!build_random()){printf("fail build\n");return 1;}
  int ig,ms; int f=evaluate(&ig,&ms); long eqvisits=0; int best=f;
  for(long s=0;s<steps;s++){
    // double edge swap: edges (a,b),(c,d) -> (a,c),(b,d) or (a,d),(b,c)
    int i=xr()%m, j=xr()%m; if(i==j) continue; int a=eu[i],b=ev[i],c=eu[j],d=ev[j];
    if(xr()&1){int t=c;c=d;d=t;}
    if(a==c||b==d||a==d||b==c) continue;
    int dup=0; for(int t=0;t<m;t++){ if((eu[t]==a&&ev[t]==c)||(eu[t]==c&&ev[t]==a)||(eu[t]==b&&ev[t]==d)||(eu[t]==d&&ev[t]==b)){dup=1;break;} } if(dup) continue;
    int oe1u=eu[i],oe1v=ev[i],oe2u=eu[j],oe2v=ev[j];
    eu[i]=a;ev[i]=c;eu[j]=b;ev[j]=d;
    int ig2,ms2; int f2=evaluate(&ig2,&ms2);
    if(f2>0){ printf("COUNTEREXAMPLE n=%d r=%d i=%d mu*=%d edges:",n,r,ig2,ms2); for(int t=0;t<m;t++) printf(" %d-%d",eu[t],ev[t]); printf("\n"); return 0; }
    if(f2>=f || (xr()%1000)<20){ f=f2; if(f==0) eqvisits++; if(f>best)best=f; }
    else { eu[i]=oe1u;ev[i]=oe1v;eu[j]=oe2u;ev[j]=oe2v; }
  }
  printf("n=%d r=%d steps=%ld no counterexample; equality-states visited=%ld final f=%d\n",n,r,steps,eqvisits,f);
}
