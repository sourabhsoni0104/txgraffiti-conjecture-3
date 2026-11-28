#!/usr/bin/env python3
"""
Self-contained verification (standard library only) that the 50-vertex graph G in G50.json
satisfies  i(G) = 16  and  mu*(G) <= 15, where
  i(G)   = independent domination number (minimum size of a maximal independent set),
  mu*(G) = saturation number (minimum size of a maximal matching).
It checks:
  1. G is simple, connected and 3-regular.
  2. The listed matching M (15 edges) is a maximal matching          => mu*(G) <= 15.
  3. An explicit independent dominating set of size 16 exists          => i(G) <= 16.
  4. Exhaustive branch-and-bound: no independent dominating set of size <= 15  => i(G) >= 16.
  5. Exhaustive branch-and-bound: no maximal matching with <= 14 edges         => mu*(G) = 15.
Run:  python3 verify_pure_python.py G50.json
"""
import json, sys

def load(path):
    G = json.load(open(path))
    n = G["n"]; E = [tuple(e) for e in G["edges"]]; M = [tuple(e) for e in G["matching"]]
    return n, E, M

def check_basic(n, E):
    adj = [set() for _ in range(n)]
    for a, b in E:
        assert a != b and b not in adj[a], "not simple"
        adj[a].add(b); adj[b].add(a)
    assert all(len(adj[v]) == 3 for v in range(n)), "not 3-regular"
    seen = {0}; st = [0]
    while st:
        x = st.pop()
        for y in adj[x]:
            if y not in seen: seen.add(y); st.append(y)
    assert len(seen) == n, "not connected"
    return adj

def check_matching(E, M, adj):
    covered = set()
    for a, b in M:
        assert b in adj[a], "matching edge not in G"
        assert a not in covered and b not in covered, "not a matching"
        covered |= {a, b}
    assert all(a in covered or b in covered for a, b in E), "matching is not maximal"

def has_ids_at_most(n, adj, k):
    """Is there an independent dominating set with <= k vertices? (exact branch and bound)"""
    nb = [(1 << v) | sum(1 << w for w in adj[v]) for v in range(n)]   # closed neighbourhoods
    ALL = (1 << n) - 1
    def rec(dom, size):
        if dom == ALL: return True
        if size >= k: return False
        und = ALL & ~dom
        if size + (bin(und).count("1") + 3) // 4 > k:   # each new vertex dominates <= 4 vertices
            return False
        # undominated vertex with fewest undominated candidates in its closed neighbourhood;
        # some vertex of that neighbourhood must enter the set, and it must itself be undominated
        best = None
        t = und
        while t:
            v = (t & -t).bit_length() - 1; t &= t - 1
            c = nb[v] & und
            if best is None or bin(c).count("1") < bin(best).count("1"):
                best = c
        c = best
        while c:
            w = (c & -c).bit_length() - 1; c &= c - 1
            if rec(dom | nb[w], size + 1): return True
        return False
    return rec(0, 0)

def has_maximal_matching_at_most(E, k):
    """Is there a maximal matching with <= k edges? (= independent dominating set of the line graph)"""
    m = len(E)
    adjL = [set() for _ in range(m)]
    for i in range(m):
        for j in range(i + 1, m):
            if set(E[i]) & set(E[j]): adjL[i].add(j); adjL[j].add(i)
    # line graph of a cubic graph is 4-regular: closed neighbourhoods have 5 vertices
    nb = [(1 << v) | sum(1 << w for w in adjL[v]) for v in range(m)]
    ALL = (1 << m) - 1
    def rec(dom, size):
        if dom == ALL: return True
        if size >= k: return False
        und = ALL & ~dom
        if size + (bin(und).count("1") + 4) // 5 > k: return False
        best = None; t = und
        while t:
            v = (t & -t).bit_length() - 1; t &= t - 1
            c = nb[v] & und
            if best is None or bin(c).count("1") < bin(best).count("1"): best = c
        c = best
        while c:
            w = (c & -c).bit_length() - 1; c &= c - 1
            if rec(dom | nb[w], size + 1): return True
        return False
    return rec(0, 0)

if __name__ == "__main__":
    path = sys.argv[1] if len(sys.argv) > 1 else "G50.json"
    n, E, M = load(path)
    adj = check_basic(n, E)
    print(f"1. G has {n} vertices, {len(E)} edges, is simple, connected and 3-regular.")
    check_matching(E, M, adj)
    print(f"2. M is a maximal matching with {len(M)} edges, so mu*(G) <= {len(M)}.")
    I = [0, 1, 2, 3, 4, 7, 9, 14, 16, 17, 18, 19, 21, 23, 25, 26]
    assert all(b not in I for a in I for b in adj[a]), "not independent"
    assert all(v in I or adj[v] & set(I) for v in range(n)), "not dominating"
    print(f"3. Explicit independent dominating set of size {len(I)}: {I}")
    r15 = has_ids_at_most(n, adj, 15)
    print(f"4. Independent dominating set with <= 15 vertices exists? {r15}")
    assert not r15
    r14 = has_maximal_matching_at_most(E, 14)
    print(f"5. Maximal matching with <= 14 edges exists? {r14}")
    assert not r14
    print("RESULT: i(G) = 16 > 15 = mu*(G).  G is a connected cubic counterexample to i(G) <= mu*(G).")
