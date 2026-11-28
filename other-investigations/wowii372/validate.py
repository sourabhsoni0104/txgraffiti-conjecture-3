import itertools, networkx as nx, sys
sys.path.insert(0,'.')
from w372 import matching_number, path_cover, total_domination
def brute(T):
    V=list(T); n=len(V)
    tau=min(len(S) for r in range(n+1) for S in itertools.combinations(V,r) if all(u in S or w in S for u in T for w in T[u]))
    gt=min((len(S) for r in range(1,n+1) for S in itertools.combinations(V,r) if all(any(w in S for w in T[v]) for v in V)),default=None)
    # path cover: min number of vertex-disjoint paths covering V = n - max edges of linear forest
    E=[(u,w) for u in T for w in T[u] if u<w]; best=0
    for r in range(len(E),-1,-1):
        found=False
        for F in itertools.combinations(E,r):
            deg={}
            for u,w in F: deg[u]=deg.get(u,0)+1; deg[w]=deg.get(w,0)+1
            if max(deg.values(),default=0)<=2: best=r; found=True; break
        if found: break
    return tau, gt, n-best
bad=0; cnt=0
for n in range(2,10):
    for T in nx.nonisomorphic_trees(n):
        T={v:list(T[v]) for v in T}; cnt+=1
        b=brute(T); d=(matching_number(T),total_domination(T),path_cover(T))
        if b!=d: bad+=1; print("MISMATCH",n,b,d,T) if bad<5 else None
print("trees checked:",cnt,"mismatches:",bad)
