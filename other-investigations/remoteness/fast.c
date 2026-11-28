// Exact objective for hub-path D-trees: max over pendant (l at hub h) of l*(Lam-l)+W(h).
// (max leaf transmission = Q'/2 + this.)  D = longs (up to 3) + m unit segments.
// Computes: best over ALL <=2-branch D-trees (exhaustive), best over (Delta,3) path configs.
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static ll Lam;
// hubs: k hubs on a path with internal lengths I[0..k-2]; pend[h] = list of long pendant lengths, units[h]
static ll objective(int k, ll*I, int*npl, ll pl[][4], ll*units){
  ll pos[4]; pos[0]=0; for(int i=1;i<k;i++) pos[i]=pos[i-1]+I[i-1];
  ll mass[4]; for(int h=0;h<k;h++){ mass[h]=units[h]; for(int t=0;t<npl[h];t++) mass[h]+=pl[h][t]; }
  ll best=0;
  for(int h=0;h<k;h++){
    ll W=0;
    for(int e=0;e<k-1;e++){ ll d1=llabs(pos[h]-pos[e]), d2=llabs(pos[h]-pos[e+1]); W+=I[e]*(d1<d2?d1:d2); }
    for(int j=0;j<k;j++) W+=mass[j]*llabs(pos[h]-pos[j]);
    ll worst=-1;
    if(units[h]>0) worst=(Lam-1)+W;
    for(int t=0;t<npl[h];t++){ ll l=pl[h][t]; ll v=l*(Lam-l)+W; if(v>worst) worst=v; }
    if(worst>best) best=worst;
  }
  return best; }
static int deg_ok(int k,int*npl,ll*units){ for(int h=0;h<k;h++){ int deg=npl[h]+(int)(units[h]>1000000?1000000:units[h])+(h>0)+(h<k-1); if(k>1 && deg<3) return 0;} return 1; }
int main(int argc,char**argv){
  int nl=argc-2; ll L[3]; for(int i=0;i<nl;i++) L[i]=atoll(argv[1+i]); ll m=atoll(argv[argc-1]);
  Lam=m; for(int i=0;i<nl;i++) Lam+=L[i];
  // ---- star
  ll best2; { int npl[1]={nl}; ll pl[1][4]; for(int i=0;i<nl;i++) pl[0][i]=L[i]; ll un[1]={m}; ll I[1]; best2=objective(1,I,npl,pl,un); }
  // ---- (Delta,2): internal = one long or a unit
  for(int ii=-1; ii<nl; ii++){ // -1 means internal unit
    ll Iv = (ii<0)?1:L[ii]; ll mm = (ii<0)? m-1 : m; if(mm<0) continue;
    int rest[3],nr=0; for(int i=0;i<nl;i++) if(i!=ii) rest[nr++]=i;
    for(int mask=0; mask<(1<<nr); mask++) for(ll j=0;j<=mm;j++){
      int npl[2]={0,0}; ll pl[2][4]; ll un[2]={j,mm-j};
      for(int t=0;t<nr;t++){ int h=(mask>>t)&1; pl[h][npl[h]++]=L[rest[t]]; }
      if(!deg_ok(2,npl,un)) continue;
      ll I[1]={Iv}; ll v=objective(2,I,npl,pl,un); if(v<best2) best2=v; } }
  // ---- (Delta,3): internals = ordered pair from longs (or one unit), pendants assigned
  ll best3=-1; ll arg[8];
  for(int a=-1;a<nl;a++) for(int b=-1;b<nl;b++){ if(a==b && a>=0) continue; if(a<0&&b<0) continue;
    ll I0=(a<0)?1:L[a], I1=(b<0)?1:L[b]; ll mm=m-(a<0)-(b<0); if(mm<0) continue;
    int rest[3],nr=0; for(int i=0;i<nl;i++) if(i!=a&&i!=b) rest[nr++]=i;
    int nas=1; for(int t=0;t<nr;t++) nas*=3;
    for(int as=0;as<nas;as++) for(ll p=0;p<=mm;p++) for(ll r=0;r+p<=mm;r++){ ll q=mm-p-r;
      int npl[3]={0,0,0}; ll pl[3][4]; ll un[3]={p,q,r}; int x=as;
      for(int t=0;t<nr;t++){ int h=x%3; x/=3; pl[h][npl[h]++]=L[rest[t]]; }
      if(!deg_ok(3,npl,un)) continue;
      ll I[2]={I0,I1}; ll v=objective(3,I,npl,pl,un);
      if(best3<0||v<best3){ best3=v; arg[0]=I0;arg[1]=I1;arg[2]=p;arg[3]=q;arg[4]=r;arg[5]=as; } } }
  printf("D=(");for(int i=0;i<nl;i++)printf("%lld,",L[i]);printf("1^%lld) Lam=%lld  min<=2branch=%lld  best(Delta,3)=%lld [I=(%lld,%lld) units(p,q,r)=(%lld,%lld,%lld) as=%lld] margin=%lld %s\n",m,Lam,best2,best3,arg[0],arg[1],arg[2],arg[3],arg[4],arg[5],best2-best3,(best3>=0&&best3<best2)?"COUNTEREXAMPLE":"");
  return 0; }
