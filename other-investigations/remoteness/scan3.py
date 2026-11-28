import sys, itertools
sys.path.insert(0,'.')
from hubs import max_leaf_transmission, valid
def min_le2_general(longs, m):
    segs=list(longs)+[1]*m
    best=max_leaf_transmission([],[segs]); arg=('star',)
    for I in sorted(set(segs)):
        rest=list(segs); rest.remove(I)
        ls=[x for x in rest if x>1]; units=rest.count(1)
        for assign in itertools.product((0,1),repeat=len(ls)):
            for j in range(units+1):
                P0=[l for l,a in zip(ls,assign) if a==0]+[1]*j
                P1=[l for l,a in zip(ls,assign) if a==1]+[1]*(units-j)
                if not valid([I],[P0,P1]): continue
                v=max_leaf_transmission([I],[P0,P1])
                if v<best: best,arg=v,('D2',I,P0,P1)
    return best,arg
def best_d3_general(longs, m, step=1):
    # internal = two of the long segments (ordered), remaining longs as pendants at any hub, units split (p,q,r)
    best=None; arg=None
    L=list(longs)
    for i,j in itertools.permutations(range(len(L)),2):
        rest=[L[t] for t in range(len(L)) if t not in (i,j)]
        for assign in itertools.product(range(3),repeat=len(rest)):
            for p in range(0,m+1,step):
                for r in range(0,m-p+1,step):
                    q=m-p-r
                    P=[[1]*p,[1]*q,[1]*r]
                    for l,a in zip(rest,assign): P[a]=P[a]+[l]
                    if not valid([L[i],L[j]],P): continue
                    v=max_leaf_transmission([L[i],L[j]],P)
                    if best is None or v<best: best,arg=v,((L[i],L[j]),[(len([x for x in Q if x==1]),[x for x in Q if x>1]) for Q in P])
    return best,arg
if __name__=="__main__":
    longs=tuple(int(x) for x in sys.argv[1].split(',')); m=int(sys.argv[2])
    a=min_le2_general(longs,m); b=best_d3_general(longs,m)
    print(f"D={longs}+1^{m}: min<=2branch={a[0]} {a[1][:2]} | bestD3={b[0]} {b[1]} margin={a[0]-b[0]}", "COUNTEREXAMPLE" if b[0] is not None and b[0]<a[0] else "")
