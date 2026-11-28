import re, sys, itertools
from collections import Counter
txt=open(sys.argv[1]).read()
clauses=[tuple(int(x) for x in c.split()) for c in re.findall(r'\(([^)]*)\)',txt)]
k=max(abs(l) for c in clauses for l in c); m=len(clauses)
print("variables k =",k,"clauses m =",m)
cnt=Counter(l for c in clauses for l in c)
assert all(len(c)==3 for c in clauses)
assert all(len({abs(l) for l in c})==3 for c in clauses), "repeated variable in a clause"
assert all(cnt[l]==2 and cnt[-l]==2 for l in range(1,k+1)), "each literal must occur exactly twice"
print("OK: (3,B2) format: every literal occurs exactly twice; 3 distinct variables per clause")
# brute-force satisfiability
nsat=0; minunsat=m
for bits in range(1<<k):
    val=lambda l: ((bits>>(abs(l)-1))&1)==(1 if l>0 else 0)
    u=sum(1 for c in clauses if not any(val(l) for l in c))
    minunsat=min(minunsat,u)
    if u==0: nsat+=1
print("brute force: satisfying assignments =",nsat,"; min #unsatisfied clauses over total assignments =",minunsat)
from pysat.solvers import Cadical153
s=Cadical153(bootstrap_with=[list(c) for c in clauses]); print("CaDiCaL says satisfiable?",s.solve())
