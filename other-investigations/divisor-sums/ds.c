// Sieve multiplicative functions up to L: tau, sigma, F(n)=sum_{d|n} d*tau(d). Check:
// A245212: F(n)+sigma(n) == 2 n tau(n)  (conj: iff n power of 2)
// A245211: F(n) == n*(tau(n)+1)          (conj: only n=21)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
int main(int argc,char**argv){ u64 L=strtoull(argv[1],0,10);
  uint32_t *lp=calloc(L+1,4); // least prime factor
  for(u64 i=2;i<=L;i++) if(!lp[i]){ for(u64 j=i;j<=L;j+=i) if(!lp[j]) lp[j]=(uint32_t)i; }
  long c212=0,c211=0;
  for(u64 n=1;n<=L;n++){
    u64 m=n; u128 F=1, S=1; u64 T=1;
    while(m>1){ u64 p=lp[m]; int a=0; u64 pa=1; while(m%p==0){m/=p;a++;pa*=p;}
      // F(p^a)=sum_{j=0}^a (j+1)p^j ; sigma(p^a)=sum p^j
      u128 f=0,s=0,pj=1; for(int j=0;j<=a;j++){ f+=(u128)(j+1)*pj; s+=pj; pj*=p; }
      F*=f; S*=s; T*=(a+1); }
    u128 lhs=F+S, rhs=(u128)2*n*T;
    if(lhs==rhs){ int pow2=((n&(n-1))==0); if(!pow2){ printf("A245212 COUNTEREXAMPLE n=%llu\n",(unsigned long long)n); c212++; } }
    if(F==(u128)n*(T+1)){ printf("A245211 solution n=%llu\n",(unsigned long long)n); c211++; }
  }
  printf("checked n<=%llu : A245212 non-power-of-2 solutions=%ld ; A245211 solutions=%ld\n",(unsigned long long)L,c212,c211); }
