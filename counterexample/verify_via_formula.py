#!/usr/bin/env python3
"""
Second, independent verification of i(G) >= 16, via the formula correspondence (standard library only).

G is built from a 3-CNF formula F with k = 15 variables and 20 clauses in which every literal occurs
exactly twice: one vertex per clause, one vertex per literal, clause ~ its 3 literals, x ~ not-x.
Lemma (proved in REPORT.md):  i(G) = k + min over partial assignments rho of ( #unsat(rho) - #free(rho) ),
where the minimum is over partial assignments (each variable true / false / free) such that both
literals of every free variable occur in clauses left unsatisfied by rho (free literals count as false).

This script (1) checks the format of F, (2) checks F is unsatisfiable by brute force over 2^15 assignments,
(3) computes the minimum deficit exactly by exhaustive search over all 3^15 partial assignments
(with a valid pruning bound), and (4) also rebuilds G from F and compares it with G50.json.
"""
import re, sys, json, itertools
from collections import Counter

def parse(path):
    txt = open(path).read()
    return [tuple(int(x) for x in c.split()) for c in re.findall(r"\(([^)]*)\)", txt)]

F = parse(sys.argv[1] if len(sys.argv) > 1 else "formula15.txt")
k = max(abs(l) for c in F for l in c); m = len(F)
cnt = Counter(l for c in F for l in c)
assert all(len(c) == 3 and len({abs(l) for l in c}) == 3 for c in F)
assert all(cnt[v] == 2 and cnt[-v] == 2 for v in range(1, k + 1))
print(f"F: {k} variables, {m} clauses, 3 distinct variables per clause, every literal occurs exactly twice.")

sat = 0
for bits in range(1 << k):
    if all(any(((bits >> (abs(l) - 1)) & 1) == (l > 0) for l in c) for c in F):
        sat += 1
print(f"Satisfying assignments of F: {sat}  (F is unsatisfiable)")
assert sat == 0

# exhaustive search for min (#unsat - #free) with coverage condition
state = [None] * (k + 1)          # 0 = false, 1 = true, 2 = free
best = [10 ** 9]
clause_vars = [sorted({abs(l) for l in c}) for c in F]
last_var = [max(v) for v in clause_vars]
def lit_true(l):
    s = state[abs(l)]
    return s != 2 and s == (1 if l > 0 else 0)
def dfs(v, decided_unsat, free_cnt):
    # decided_unsat: clauses whose variables are all assigned (index < v) and that are unsatisfied
    if decided_unsat - free_cnt - (k - v + 1) >= best[0]:
        return
    if v == k + 1:
        unsat = [c for c in F if not any(lit_true(l) for l in c)]
        covered = {l for c in unsat for l in c}
        if all(x in covered and -x in covered for x in range(1, k + 1) if state[x] == 2):
            best[0] = min(best[0], len(unsat) - free_cnt)
        return
    for s in (0, 1, 2):
        state[v] = s
        newly = sum(1 for i, c in enumerate(F) if last_var[i] == v and not any(lit_true(l) for l in c))
        dfs(v + 1, decided_unsat + newly, free_cnt + (s == 2))
    state[v] = None
dfs(1, 0, 0)
print(f"Minimum of (#unsatisfied clauses - #free variables) over valid partial assignments: {best[0]}")
assert best[0] == 1
print(f"Hence i(G) = {k} + {best[0]} = {k + best[0]}, while the 15 pairs {{x, not-x}} form a maximal matching.")

# rebuild G from F and compare with G50.json
def litv(l): return m + 2 * (abs(l) - 1) + (0 if l > 0 else 1)
E = set()
for j, c in enumerate(F):
    for l in c: E.add((min(j, litv(l)), max(j, litv(l))))
for v in range(1, k + 1): E.add((litv(v), litv(-v)))
G = json.load(open("G50.json"))
assert sorted(E) == sorted(tuple(e) for e in G["edges"])
print("G50.json is exactly the graph built from F (vertices 0-19 = clauses, 20-49 = literals).")
