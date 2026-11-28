// Exhaustive: for given n, find least N such that some n-subset A of Z_N (WLOG 0 in A) is valid:
// the only size-n multiset from A with sum == sum(A) mod N is A itself.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,N; static int A[16];
static long long f[17][512], g[17][512];
static int valid(){ // count multisets of size n with sum == S mod N (cap at 2)
  int S=0; for(int i=0;i<n;i++) S=(S+A[i])%N;
  memset(f,0,sizeof f); f[0][0]=1;
  for(int i=0;i<n;i++){ memset(g,0,sizeof g);
    for(int j=0;j<=n;j++) for(int s=0;s<N;s++) if(f[j][s]){ long long v=f[j][s]; int ss=s;
      for(int m=0;j+m<=n;m++){ long long*t=&g[j+m][ss]; *t+=v; if(*t>2)*t=2; ss+=A[i]; if(ss>=N) ss-=N; } }
    memcpy(f,g,sizeof f); }
  return f[n][S]==1; }
static long long tested; static int found;
static void rec(int idx,int start){ if(found) return; if(idx==n){ tested++; if(valid()){ found=1; printf("  valid set mod %d:",N); for(int i=0;i<n;i++) printf(" %d",A[i]); printf("\n"); } return; }
  for(int v=start; v<N; v++){ A[idx]=v; rec(idx+1,v+1); if(found) return; } }
int main(int argc,char**argv){ n=atoi(argv[1]); int Nmax=atoi(argv[2]);
  for(N=n;N<=Nmax;N++){ found=0; tested=0; A[0]=0; rec(1,1); printf("n=%d N=%d : %s (sets tested %lld)\n",n,N,found?"VALID SET EXISTS":"none",tested); fflush(stdout); if(found) break; }
  int lg=0; while((1<<(lg+1))<=n) lg++; printf("conjectured N_min(%d) = %d\n",n,(1<<n)-(1<<lg)); return 0; }
