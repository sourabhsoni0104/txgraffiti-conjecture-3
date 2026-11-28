# A 50-vertex cubic counterexample to TxGraffiti Conjecture 3 (`i(G) ≤ μ*(G)` for regular graphs)

**Conjecture** (TxGraffiti; Davila–Brimkov–Pepper, arXiv:2507.17780, "open since 2020"): every `r`-regular graph `G` with `r > 0` satisfies `i(G) ≤ μ*(G)`. Here `i` is the independent domination number and `μ*` is the minimum size of a maximal matching.

**Result here:** the connected cubic graph `G` in `counterexample/` has 50 vertices and

```
i(G) = 16 > 15 = μ*(G)        (also γ(G) = 16)
```

This was verified independently five ways: dependency-free exhaustive search, exhaustive search via the formula correspondence, an enumeration of unsatisfied-clause sets, two SAT solvers, and a C branch-and-bound.

**Paper:** [`paper/txgraffiti-conjecture-3.pdf`](paper/txgraffiti-conjecture-3.pdf) (LaTeX source alongside) gives the full proof. The formula's unsatisfiability is proved by a 10-case analysis printed in the paper; the remaining finite check is computer-assisted.

**Important caveat.** After finding it, I learned that this conjecture had already been refuted by a 50-vertex cubic graph with the same parameters (K. Afrasyab, arXiv:2609.10783, Sep 2026; C. Gupta, arXiv:2608.22498, Aug 2026). The database I picked it from still listed it as open. This is therefore an **independent rediscovery, not a new resolution**. Nothing else I examined could be settled either. See `REPORT.md` §0 and §4.

What *is* contributed:

* a general reason such counterexamples exist. A 3-CNF formula where every literal appears twice gives a cubic graph with `i(G) = k + def(F)`. If the formula is unsatisfiable with deficit ≥ 1, the graph is a counterexample. There is also a "rainbow cycle" criterion. See `REPORT.md` §3.
* computational results and reductions for several other open conjectures (`REPORT.md` §4).

## Layout

| path | contents |
|---|---|
| `paper/` | LaTeX paper (`.tex` and compiled `.pdf`) with the complete proof |
| `REPORT.md` | full write-up: statement, evidence, construction, proofs, verification, prior art, other conjectures |
| `counterexample/G50_edges.txt`, `G50.json` | the graph (vertices 0–19 = clauses, 20–49 = literals) |
| `counterexample/formula15.txt`, `formula15.cnf` | the unsatisfiable 15-variable, 20-clause formula it is built from |
| `counterexample/maximal_matching_15.txt` | a maximal matching of size 15 |
| `counterexample/verify_pure_python.py` | standard-library verifier (~1 s) |
| `counterexample/verify_via_formula.py` | standard-library verifier through Lemma 1 (~80 s) |
| `counterexample/verify_via_clause_sets.py` | standard-library verifier through unsatisfied-clause sets (~2 s) |
| `counterexample/verify_with_sat.py` | SAT-solver cross-check, including `γ(G) = 16` (needs `python-sat`) |
| `code/` | the search programs: exhaustive checks, local search, formula annealing, evaluators |
| `other-investigations/` | scripts and logs for the other conjectures in `REPORT.md` §4 |

## Quick check

```
cd counterexample
python3 verify_pure_python.py G50.json
python3 verify_via_clause_sets.py formula15.txt
```

To rebuild the PDF: `cd paper && tectonic txgraffiti-conjecture-3.tex` (or `pdflatex`, twice).
