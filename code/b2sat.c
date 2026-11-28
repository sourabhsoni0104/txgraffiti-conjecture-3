// Random (3,B2)-SAT formulas: k vars, each literal exactly twice, clauses of 3 distinct literals (no tautology).
// For unsatisfiable ones compute deficit = min over partial assignments (each free var must have both
// literals in unsatisfied clauses) of (#unsat - #free). deficit>=1  <=> i(G) > k >= mu*(G)  (counterexample).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static unsigned long long rs; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
int k, mcl; int cl[64][3]; // literal encoding: 2*v + neg
static int sat_count_unsat(uint32_t asg){ int u=0; for(int c=0;c<mcl;c++){ int s=0; for(int j=0;j<3;j++){int l=cl[c][j]; int v=l>>1, ng=l&1; if(((asg>>v)&1)!=ng){s=1;break;}} if(!s)u++; } return u; }
// partial assignment: state per var 0=false,1=true,2=free
static int best;
static int st[32];
static void eval_partial(){
  int unsat=0; int covered[64]; memset(covered,0,sizeof(int)*2*k);
  for(int c=0;c<mcl;c++){ int s=0; for(int j=0;j<3;j++){int l=cl[c][j]; int v=l>>1, ng=l&1; if(st[v]!=2 && st[v]!=ng){s=1;break;}} // literal true if var assigned and value != neg... value 1 means true; literal v (ng=0) true iff st=1
      if(!s){unsat++; for(int j=0;j<3;j++) covered[cl[c][j]]=1;} }
  int fr=0; for(int v=0;v<k;v++) if(st[v]==2){ fr++; if(!covered[2*v]||!covered[2*v+1]) return; }
  int d=unsat-fr; if(d<best) best=d; }
static void rec(int v){ if(best<=0) return; if(v==k){eval_partial();return;} for(int s=0;s<3;s++){st[v]=s; rec(v+1);} }
int main(int argc,char**argv){ k=atoi(argv[1]); long trials=atol(argv[2]); rs=0x1234567ULL^(atol(argv[3])*0x9E3779B97F4A7C15ULL);
  mcl=4*k/3; long unsatCnt=0, cex=0;
  for(long t=0;t<trials;t++){
    int slots[192]; int ns=0; for(int l=0;l<2*k;l++){slots[ns++]=l;slots[ns++]=l;}
    for(int i=ns-1;i>0;i--){int j=xr()%(i+1);int tt=slots[i];slots[i]=slots[j];slots[j]=tt;}
    int ok=1; for(int c=0;c<mcl;c++){ for(int j=0;j<3;j++) cl[c][j]=slots[3*c+j]; int a=cl[c][0],b=cl[c][1],d=cl[c][2]; if((a>>1)==(b>>1)||(a>>1)==(d>>1)||(b>>1)==(d>>1)){ok=0;break;} }
    if(!ok) continue;
    // satisfiable?
    int sat=0; for(uint32_t asg=0; asg<(1u<<k); asg++){ if(sat_count_unsat(asg)==0){sat=1;break;} }
    if(sat) continue;
    unsatCnt++;
    best=999; rec(0);
    if(best>=1){ cex++; printf("DEFICIT %d formula:",best); for(int c=0;c<mcl;c++) printf(" (%s%d %s%d %s%d)", (cl[c][0]&1)?"-":"",(cl[c][0]>>1)+1,(cl[c][1]&1)?"-":"",(cl[c][1]>>1)+1,(cl[c][2]&1)?"-":"",(cl[c][2]>>1)+1); printf("\n"); fflush(stdout); if(cex>=5) break; }
  }
  printf("k=%d trials=%ld unsat=%ld counterexamples(deficit>=1)=%ld\n",k,trials,unsatCnt,cex);
}
