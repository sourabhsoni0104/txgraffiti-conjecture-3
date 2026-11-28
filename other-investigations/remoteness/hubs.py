# Exact discrete computation for D-trees built as a path of hubs H0 -I0- H1 -I1- ... with pendant segments at hubs.
# Max leaf transmission (= (n-1)*remoteness) computed exactly.
from fractions import Fraction
def tree_from_hubs(internal, pendants):
    # pendants[h] = list of pendant segment lengths at hub h. Returns reduced tree (edges, lens, leaves)
    k=len(pendants); edges=[]; lens=[]; leaves=[]; nid=k
    for h in range(k-1): edges.append((h,h+1)); lens.append(internal[h])
    for h in range(k):
        for l in pendants[h]: edges.append((h,nid)); lens.append(l); leaves.append(nid); nid+=1
    return edges,lens,leaves,nid
def max_leaf_transmission(internal,pendants):
    edges,lens,leaves,N=tree_from_hubs(internal,pendants)
    adj=[[] for _ in range(N)]
    for (u,w),l in zip(edges,lens): adj[u].append((w,l)); adj[w].append((u,l))
    # leaves at the same hub with same length have the same transmission -> dedupe
    best=0; seen=set()
    k=len(pendants)
    for x in leaves:
        hub=adj[x][0][0]; l=adj[x][0][1]
        if (hub,l) in seen: continue
        seen.add((hub,l))
        dist=[None]*N; dist[x]=0; st=[x]
        while st:
            u=st.pop()
            for w,ll in adj[u]:
                if dist[w] is None: dist[w]=dist[u]+ll; st.append(w)
        s=sum(dist)
        for (u,w),ll in zip(edges,lens): s+=(ll-1)*min(dist[u],dist[w])+ll*(ll-1)//2
        best=max(best,s)
    return best
def valid(internal,pendants):
    k=len(pendants)
    for h in range(k):
        deg=len(pendants[h])+(1 if h>0 else 0)+(1 if h<k-1 else 0)
        if k>1 and deg<3: return False
    return True
def min_le2(b,c,m):
    """Exact min over all D-trees with <=2 branch vertices for D=(b,c,1^m)."""
    best=None; arg=None
    # starlike
    v=max_leaf_transmission([],[[b,c]+[1]*m]); best,arg=v,('star',)
    segs=[b,c]+[1]*m
    # (Delta,2): choose internal segment I, split the others
    for I in sorted(set(segs)):
        rest=list(segs); rest.remove(I)
        longs=[x for x in rest if x>1]; units=rest.count(1)
        # assign each long segment to hub 0/1, units split j/(units-j)
        import itertools
        for assign in itertools.product((0,1),repeat=len(longs)):
            for j in range(units+1):
                P0=[l for l,a in zip(longs,assign) if a==0]+[1]*j
                P1=[l for l,a in zip(longs,assign) if a==1]+[1]*(units-j)
                if not valid([I],[P0,P1]): continue
                v=max_leaf_transmission([I],[P0,P1])
                if v<best: best,arg=v,('D2',I,P0.count(1),[l for l in P0 if l>1],P1.count(1),[l for l in P1 if l>1])
    return best,arg
def best_d3(b,c,m):
    best=None; arg=None
    for (x,y) in [(b,c),(c,b)]:
        for p in range(2,m+1):
            for r in range(2,m-p+1):
                q=m-p-r
                if q<1: continue
                v=max_leaf_transmission([x,y],[[1]*p,[1]*q,[1]*r])
                if best is None or v<best: best,arg=v,((x,y),p,q,r)
    return best,arg
if __name__=="__main__":
    import sys
    b,c,m=map(int,sys.argv[1:4])
    l2=min_le2(b,c,m); d3=best_d3(b,c,m)
    print(f"D=({b},{c},1^{m}) n={b+c+m+1}: min over <=2 branch = {l2[0]} {l2[1]} ; best (Delta,3) = {d3[0]} {d3[1]}", "COUNTEREXAMPLE" if (d3[0] is not None and d3[0]<l2[0]) else "")
