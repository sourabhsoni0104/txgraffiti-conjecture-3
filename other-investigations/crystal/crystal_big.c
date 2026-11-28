// Enumerate all crystals n <= X (X up to ~1e30 using unsigned __int128) via Vieta chains, sort, find duplicates.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
typedef struct { u128 n; unsigned long long k; unsigned int i; } rec;
static int cmp(const void*a,const void*b){ u128 x=((rec*)a)->n, y=((rec*)b)->n; return x<y?-1:(x>y?1:0); }
static void pr(u128 x){ char buf[64]; int p=63; buf[p]=0; if(!x){printf("0");return;} while(x){buf[--p]='0'+(int)(x%10); x/=10;} printf("%s",buf+p); }
int main(int argc,char**argv){ double Xd=atof(argv[1]); u128 X=(u128)Xd; size_t cap=1<<20, cnt=0; rec*R=malloc(cap*sizeof(rec));
  for(unsigned long long k=3;;k++){
    // first crystal of chain k: (u2,u3)=(k,(k-1)^2): n=(2k-1)(2(k-1)^2-1)
    u128 first=(u128)(2*k-1)*((u128)2*(k-1)*(k-1)-1); if(first>X) break;
    u128 a=1,b=k; unsigned int i=1; // (u1,u2)
    while(1){ u128 c=(u128)(k-2)*b+2; if(c<=a) break; c-=a; // c = (k-2)b+2-a
      a=b; b=c; i++; // now pair (a,b) = (u_i,u_{i+1})
      if(a<2||b<2) continue;
      // avoid double counting palindromic chains (k=3): require a<b
      if(!(a<b)) break;
      if(b > X) break;
      u128 n=(2*a-1)*(2*b-1); if(n>X) break;
      if(cnt==cap){cap*=2; R=realloc(R,cap*sizeof(rec));}
      R[cnt].n=n; R[cnt].k=k; R[cnt].i=i; cnt++; }
  }
  qsort(R,cnt,sizeof(rec),cmp); long dups=0;
  for(size_t j=1;j<cnt;j++) if(R[j].n==R[j-1].n){ dups++; if(dups<=10){ printf("COLLISION n="); pr(R[j].n); printf(" from k=%llu,i=%u and k=%llu,i=%u\n",R[j-1].k,R[j-1].i,R[j].k,R[j].i);} }
  printf("X=%.3g crystals=%zu collisions=%ld\n",Xd,cnt,dups); return 0; }
