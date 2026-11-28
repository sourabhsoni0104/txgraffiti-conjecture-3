import json, sys, itertools
from pysat.solvers import Cadical153, Glucose4
from pysat.card import CardEnc, EncType
G=json.load(open(sys.argv[1])); n=G["n"]; E=[tuple(e) for e in G["edges"]]; M=[tuple(e) for e in G["matching"]]
adj={v:set() for v in range(n)}
for a,b in E: adj[a].add(b); adj[b].add(a)
assert all(len(adj[v])==3 for v in adj), "not cubic"
# --- check M is a maximal matching ---
cov=set()
for a,b in M:
    assert b in adj[a], "matching edge not in graph"; assert a not in cov and b not in cov, "not a matching"; cov|={a,b}
assert all(a in cov or b in cov for a,b in E), "matching not maximal"
print(f"M is a maximal matching of size {len(M)} (unmatched vertices form an independent set of size {n-len(cov)})")
def ids_solver(bound, Solver=Cadical153):
    # x_v (v+1) = v in I.  independence + domination + |I| <= bound
    cls=[]
    for a,b in E: cls.append([-(a+1),-(b+1)])
    for v in range(n): cls.append([v+1]+[w+1 for w in adj[v]])
    card=CardEnc.atmost(lits=[v+1 for v in range(n)], bound=bound, top_id=n, encoding=EncType.seqcounter)
    s=Solver(bootstrap_with=cls+card.clauses); ok=s.solve(); model=s.get_model() if ok else None; s.delete(); return ok, model
for Solver in (Cadical153, Glucose4):
    ok15,_=ids_solver(15,Solver); print(f"[{Solver.__name__}] independent dominating set with <=15 vertices exists? {ok15}")
ok16,model=ids_solver(16)
I=[v for v in range(n) if model[v]>0]
assert all(not (a in I and b in I) for a,b in E)
assert all(v in I or any(w in I for w in adj[v]) for v in range(n))
print(f"independent dominating set of size {len(I)} found and verified: {I}")
# --- mu*: maximal matching with <= 14 edges? (edge vars) ---
def mm_solver(bound):
    m=len(E); cls=[]
    inc={v:[] for v in range(n)}
    for i,(a,b) in enumerate(E): inc[a].append(i+1); inc[b].append(i+1)
    for v in range(n):
        for p,q in itertools.combinations(inc[v],2): cls.append([-p,-q])   # matching
    for i,(a,b) in enumerate(E): cls.append(list(set(inc[a]+inc[b])))     # maximality: every edge dominated
    card=CardEnc.atmost(lits=list(range(1,m+1)), bound=bound, top_id=m, encoding=EncType.seqcounter)
    s=Cadical153(bootstrap_with=cls+card.clauses); ok=s.solve(); s.delete(); return ok
print("maximal matching with <=14 edges exists?", mm_solver(14), "; with <=15 edges exists?", mm_solver(15))
# --- gamma: (not necessarily independent) dominating set with <= 15 vertices? ---
def ds_solver(bound, Solver=Cadical153):
    cls=[[v+1]+[w+1 for w in adj[v]] for v in range(n)]
    card=CardEnc.atmost(lits=[v+1 for v in range(n)], bound=bound, top_id=n, encoding=EncType.seqcounter)
    s=Solver(bootstrap_with=cls+card.clauses); ok=s.solve(); s.delete(); return ok
for Solver in (Cadical153, Glucose4):
    print(f"[{Solver.__name__}] dominating set with <=15 vertices exists? {ds_solver(15,Solver)}  (so gamma(G) = 16, as gamma <= i = 16)")
