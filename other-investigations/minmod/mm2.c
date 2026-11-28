// Pruned exhaustive search for the least valid modulus (n up to ~8).
// Pruning: during construction require (a) all 2-subset sums distinct and different from 2*a_k (k outside),
// (b) all 3-subset sums distinct among disjoint... we use: for disjoint T,P with |T|=|P|<=3 (P multiset), sums differ.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,N; static int A[16];
static long long f[17][1024], g[17][1024];
static int valid(){ int S=0; for(int i=0;i<n;i++) S=(S+A[i])%N; memset(f,0,sizeof(long long)*17*1024); f[0][0]=1;
  for(int i=0;i<n;i++){ for(int j=0;j<=n;j++) memset(g[j],0,sizeof(long long)*N);
    for(int j=0;j<=n;j++) for(int s=0;s<N;s++) if(f[j][s]){ long long v=f[j][s]; int ss=s; for(int m=0;j+m<=n;m++){ long long*t=&g[j+m][ss]; *t+=v; if(*t>2)*t=2; ss+=A[i]; if(ss>=N) ss-=N; } }
    for(int j=0;j<=n;j++) memcpy(f[j],g[j],sizeof(long long)*N); }
  return f[n][S]==1; }
// incremental check when A[d] is added (elements A[0..d]): all violations of size<=2 involving new element
static int ok_new(int d){ int x=A[d];
  // size 1: distinct (guaranteed by increasing order)
  // size 2: T={i,j}, P={k,l} multiset disjoint from T, involving x somewhere. Check sums of 2-subsets vs 2-multisets.
  for(int i=0;i<=d;i++) for(int j=i+1;j<=d;j++){ int s=(A[i]+A[j])%N;
      for(int k=0;k<=d;k++){ if(k==i||k==j) continue; for(int l=k;l<=d;l++){ if(l==i||l==j) continue;
        if(i!=d && j!=d && k!=d && l!=d) continue; // already checked
        if((A[k]+A[l])%N==s) return 0; } } }
  return 1; }
static long long tested; static int found; static int quiet;
static void rec(int idx,int start){ if(found) return; if(idx==n){ tested++; if(valid()){ found=1; if(!quiet){printf("  valid set mod %d:",N); for(int i=0;i<n;i++) printf(" %d",A[i]); printf("\n");} } return; }
  for(int v=start; v<N; v++){ A[idx]=v; if(!ok_new(idx)) continue; rec(idx+1,v+1); if(found) return; } }
int main(int argc,char**argv){ n=atoi(argv[1]); int Nmin=atoi(argv[2]), Nmax=atoi(argv[3]);
  for(N=Nmin;N<=Nmax;N++){ found=0; tested=0; A[0]=0; rec(1,1); printf("n=%d N=%d : %s (full checks %lld)\n",n,N,found?"VALID SET EXISTS":"none",tested); fflush(stdout); if(found) break; }
  int lg=0; while((1<<(lg+1))<=n) lg++; printf("conjectured N_min(%d) = %d\n",n,(1<<n)-(1<<lg)); return 0; }
