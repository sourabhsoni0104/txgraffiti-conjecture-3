# Conjecture 4.4 (Allie-Du Preez-Hefty-Mafunda 2026) checker.
import networkx as nx, itertools, sys
from fractions import Fraction
from functools import lru_cache
def shapes(k):
    # series-reduced trees with k edges (no vertex of degree 2), k>=2
    out=[]
    for T in nx.nonisomorphic_trees(k+1):
        if all(d!=2 for _,d in T.degree()): out.append(T)
    return out
SH={}
def get_shapes(k):
    if k not in SH:
        L=[]
        for R in shapes(k):
            edges=list(R.edges()); leaves=[v for v in R if R.degree(v)==1]
            nb=sum(1 for v in R if R.degree(v)>=3)
            L.append((R,edges,leaves,nb))
        SH[k]=L
    return SH[k]
def leaf_transmissions(R,edges,lens,leaves):
    # weighted distances in R
    adj={v:[] for v in R}
    for (u,w),l in zip(edges,lens): adj[u].append((w,l)); adj[w].append((u,l))
    res=[]
    for x in leaves:
        dist={x:0}; st=[x]
        while st:
            u=st.pop()
            for w,l in adj[u]:
                if w not in dist: dist[w]=dist[u]+l; st.append(w)
        s=sum(dist.values())
        for (u,w),l in zip(edges,lens):
            near=min(dist[u],dist[w]); s+=(l-1)*near+l*(l-1)//2
        res.append(s)
    return res
def analyze(D):
    k=len(D); best_all=None; best_le2=None; arg_all=None
    for R,edges,leaves,nb in get_shapes(k):
        seen=set()
        for perm in set(itertools.permutations(D)):
            tr=leaf_transmissions(R,edges,perm,leaves)
            rho=max(tr)
            if best_all is None or rho<best_all: best_all=rho; arg_all=(nb,R,edges,perm)
            if nb<=2 and (best_le2 is None or rho<best_le2): best_le2=rho
    return best_all,best_le2,arg_all
if __name__=="__main__":
    D=tuple(int(x) for x in sys.argv[1:])
    a,b,arg=analyze(D); n=sum(D)+1
    print("D=",D,"n=",n,"min remoteness*(n-1) overall=",a," among <=2 branch vertices=",b," branch vertices of a minimizer:",arg[0], "COUNTEREXAMPLE" if a<b else "")
