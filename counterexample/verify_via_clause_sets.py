#!/usr/bin/env python3
"""Fifth independent check of def(F) = 1, via Lemma 3 of the paper.

Lemma 3: for an admissible partial assignment with unsatisfied clause set W,
the free variables are exactly S(W) = {v : W contains both v and -v}, every
other variable occurring in W is forced (its literal in W is false), and the
clauses outside W must be satisfied by the non-free variables.  Hence

    def(F) = min |W| - |S(W)|  over clause sets W that are "completable".

This script enumerates all 2^20 clause sets W, and shows that

  * W = {} is not completable (F is unsatisfiable),
  * no non-empty W with |S(W)| >= |W| is completable,
  * some W with |W| - |S(W)| = 1 is completable,

so def(F) = 1 and, by Lemma 1, i(G_F) = 15 + 1 = 16.
Standard library only.  Usage:  python3 verify_via_clause_sets.py formula15.txt
"""
import re
import sys


def main(path):
    text = open(path).read()
    F = [tuple(map(int, c.split())) for c in re.findall(r"\(([^)]*)\)", text)]
    m = len(F)
    k = max(abs(l) for c in F for l in c)
    assert (m, k) == (20, 15), (m, k)
    pos = [0] * (k + 1)
    neg = [0] * (k + 1)
    for j, c in enumerate(F):
        assert len(c) == 3 and len({abs(l) for l in c}) == 3
        for l in c:
            if l > 0:
                pos[l] |= 1 << j
            else:
                neg[-l] |= 1 << j
    for v in range(1, k + 1):
        assert bin(pos[v]).count("1") == 2 and bin(neg[v]).count("1") == 2

    def both(W):
        return [v for v in range(1, k + 1) if pos[v] & W and neg[v] & W]

    def completable(W):
        S = set(both(W))
        forced = {}
        for v in range(1, k + 1):
            if v in S:
                continue
            if pos[v] & W:
                forced[v] = False          # literal +v lies in W, so it is false
            elif neg[v] & W:
                forced[v] = True           # literal -v lies in W, so it is false
        rest_vars = [v for v in range(1, k + 1) if v not in S and v not in forced]
        rest = [c for j, c in enumerate(F) if not (W >> j) & 1]
        for bits in range(1 << len(rest_vars)):
            a = dict(forced)
            for i, v in enumerate(rest_vars):
                a[v] = bool((bits >> i) & 1)
            # free variables (in S) are absent from a and satisfy nothing
            if all(any(a.get(abs(l)) == (l > 0) for l in c) for c in rest):
                return True
        return False

    assert not completable(0), "F is satisfiable"
    print("W = {}: not completable, so F is unsatisfiable")

    candidates = 0
    deficit_one = None
    for W in range(1, 1 << m):
        w = bin(W).count("1")
        s = len(both(W))
        if s >= w:
            candidates += 1
            assert not completable(W), "deficit <= 0 at W=%s" % W
        elif s == w - 1 and deficit_one is None and completable(W):
            deficit_one = W
    print("non-empty W with |S(W)| >= |W|: %d, none completable" % candidates)
    assert deficit_one is not None
    print("completable W with |W| - |S(W)| = 1:",
          [j + 1 for j in range(m) if (deficit_one >> j) & 1])
    print("RESULT: def(F) = 1, hence i(G_F) = 15 + 1 = 16.")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "formula15.txt")
