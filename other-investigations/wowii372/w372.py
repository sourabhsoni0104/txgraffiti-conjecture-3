import networkx as nx, sys
from fractions import Fraction
INF=10**9
def rooted(T,root=0):
    parent={root:None}; order=[root]
    for v in order:
        for w in T[v]:
            if w!=parent[v]: parent[w]=v; order.append(w)
    children={v:[w for w in T[v] if w!=parent[v]] for v in T}
    return order,children
def matching_number(T):
    order,ch=rooted(T); matched=set(); m=0
    for v in reversed(order):
        if v in matched: continue
        for c in ch[v]:
            if c not in matched: matched|={v,c}; m+=1; break
    return m
def path_cover(T):
    # max number of edges in a subgraph with max degree <=2 (linear forest); p = n - maxedges
    order,ch=rooted(T); f={}
    for v in reversed(order):
        # g[k] = best edges in subtree with v having k chosen child edges (k=0,1,2)
        g=[0,-INF,-INF]
        for c in ch[v]:
            fc_free=max(f[c][0],f[c][1],f[c][2]); fc_up=1+max(f[c][0],f[c][1])  # use edge v-c
            ng=[-INF]*3
            for k in range(3):
                if g[k]<=-INF: continue
                ng[k]=max(ng[k],g[k]+fc_free)
                if k<2: ng[k+1]=max(ng[k+1],g[k]+fc_up)
            g=ng
        f[v]=g
    root=order[0]; return len(T)-max(f[root])
def total_domination(T):
    order,ch=rooted(T); D={}
    # states: (in_set, dominated_from_below_or_self_ok)
    # A: v in S, v dominated by a child in S      B: v in S, v not yet dominated (needs parent in S)
    # C: v not in S, dominated by child in S       E: v not in S, not dominated (needs parent in S)
    for v in reversed(order):
        cs=ch[v]
        # children must be fully satisfied except they may rely on v if v in S
        # if v in S: child states allowed: A,B (B satisfied by v), C, E (E satisfied by v)
        # if v not in S: child states allowed: A, C   (B and E need parent in S)
        best_in_any = 1; best_in_dom = INF  # v in S: need to know if some child in S
        # compute for v in S: sum over children of min(cost of child state), track whether at least one child in S
        tot=1; delta=INF; anyIn=False
        for c in cs:
            a,b,cc,e=D[c]
            m_in=min(a,b); m_out=min(cc,e); m=min(m_in,m_out)
            tot+=m
            if m_in<=m_out: anyIn=True
            else: delta=min(delta,m_in-m_out)
        A_ = tot if anyIn else (tot+delta if delta<INF else INF)
        B_ = tot  # v in S, may or may not be dominated by child; B means needs parent (upper bound ok)
        # careful: B should be "not dominated by child", but allowing domination is fine for minimization as A<=B semantics:
        # we define B as cost when v in S and v requires parent in S (no constraint on children) -> min cost tot
        tot2=0; delta2=INF; anyIn2=False; ok=True
        for c in cs:
            a,b,cc,e=D[c]
            m_in=a; m_out=cc; 
            if min(m_in,m_out)>=INF: ok=False; break
            tot2+=min(m_in,m_out)
            if m_in<=m_out: anyIn2=True
            else: delta2=min(delta2,m_in-m_out)
        if not ok: C_=INF; E_=INF
        else:
            C_ = tot2 if anyIn2 else (tot2+delta2 if delta2<INF else INF)
            E_ = tot2
        D[v]=(A_,B_,C_,E_)
    a,b,cc,e=D[order[0]]
    return min(a,cc)
def check(nmin,nmax):
    for n in range(nmin,nmax+1):
        cnt=0; bad=0; tight=0; minslack=None
        for T in nx.nonisomorphic_trees(n):
            T={v:list(T[v]) for v in T}
            p=path_cover(T)
            if p<2: continue
            tau=matching_number(T); gt=total_domination(T); cnt+=1
            lhs=Fraction(tau,p-1)
            if gt<lhs:
                bad+=1
                if bad<=3: print("  COUNTEREXAMPLE n=%d tau=%d p=%d gamma_t=%d edges=%s"%(n,tau,p,gt,[(u,w) for u in T for w in T[u] if u<w]))
            if gt==lhs: tight+=1
        print(f"n={n}: trees with p>=2: {cnt}, counterexamples: {bad}, equality: {tight}"); sys.stdout.flush()
if __name__=="__main__": check(3,int(sys.argv[1]))
