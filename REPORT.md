# Report: attempting to settle a little-known open conjecture

Date: 28 November 2026

## 0. Summary and honest status

**Main mathematical result.** I constructed a connected 3-regular (cubic) graph `G` on 50 vertices with

```
i(G) = 16  >  15 = μ*(G)        (and also γ(G) = 16)
```

and verified it rigorously in four independent ways. Here `i` is the independent domination number, `μ*` the minimum size of a maximal matching, and `γ` the domination number. The graph is a counterexample to

> **TxGraffiti Conjecture 3** (Davila–Brimkov–Pepper, arXiv:2507.17780, "open since 2020").
> If `G` is an `r`-regular graph with `r > 0`, then `i(G) ≤ μ*(G)`.

The graph comes from a general construction (Section 3). Each 3-CNF formula in which every literal occurs exactly twice gives a cubic graph. For that graph, `i` minus the size of an obvious maximal matching equals an exactly computable "deficit" of the formula. So every unsatisfiable formula with deficit ≥ 1 is a counterexample.

**Status with respect to the task's rules.** After building and verifying the example, I found that this conjecture **had already been refuted before this work**:

* K. Afrasyab, arXiv:2609.10783 (submitted 9 Sep 2026), abstract: *"The counterexample is a previously public 50-vertex cubic graph that had been used to refute the stronger independent-domination inequality `i(G) ≤ γ_e(G)`. For this graph we prove `γ(G) = 16 > 15 = γ_e(G)`."* (`γ_e` is the edge domination number, and `γ_e = μ*`.) The graph described there also has 20 "clause" and 30 "literal" vertices.
* C. Gupta, arXiv:2608.22498 (23 Aug 2026), discusses the same 50-vertex cubic graph.

The database I used to pick the target (google-deepmind/formal-conjectures, snapshot of 27 Nov 2026) still lists the conjecture as open, but that listing is out of date. My example is an **independent rediscovery**. Its parameters are identical to the published one; I did not check isomorphism because I did not have that graph. **By the rule "it must not have already been proven/disproven/resolved", this does not count as solving an open conjecture**, and I do not claim it does.

I then examined about a dozen other candidate conjectures (Section 4). Each one turned out to be either:

* already resolved during 2026 (several within the last few months), or
* very likely true, with a proof that looks out of reach in this session. For these I report evidence, reductions and partial results.

**What is genuinely new in this folder (modest):**

1. A clean general mechanism for such counterexamples: the deficit formula (Lemma 1) and a "rainbow cycle" sufficient criterion (Lemma 2). These explain why the 50-vertex example exists and how to find more.
2. Computational data and reductions for several other open conjectures: Catch-Up values for N = 21–24; exhaustive verification of Fonollosa's min-modulus conjecture for n ≤ 6; a new characterization of "crystals" with no collisions up to 10^20; and an exact transmission formula plus evidence for the 2026 remoteness conjecture.

---

## 1. The conjecture

For a graph `G`:

* `i(G)` is the minimum size of an independent dominating set, equivalently of a maximal independent set.
* `μ*(G)` is the minimum size of a maximal matching (the saturation number). Equivalently `μ*(G) = i(L(G))` = `γ_e(G)`.

Conjecture (TxGraffiti, 2020): every `r`-regular graph with `r ≥ 1` satisfies `i(G) ≤ μ*(G)`. The paper notes that it is trivial for `r ≤ 2` and fails for non-regular graphs such as double stars. It is a natural "minimal" analogue of the proven result `α(G) ≤ μ(G)` for regular graphs.

## 2. Evidence that it looked true (before the counterexample)

The conjecture was checked by exhaustive computation (`code/imu.c`) on regular-graph lists from M. Meringer's data pages. There was no counterexample, and equality `i = μ*` was frequent:

| graphs (connected) | count | counterexamples |
|---|---:|---:|
| cubic, n = 10, 12, 14, 16, 18 (all) | 19 + 85 + 509 + 4 060 + 41 301 | 0 |
| cubic, n = 20 girth ≥ 4; 22 girth ≥ 5; 24 girth ≥ 6; 26 g ≥ 7; 30 g ≥ 8 | 97 546 + 90 938 + 7 574 + 3 + 1 | 0 |
| 4-regular, n = 8–13 (all) | 12 668 | 0 |
| 5-regular, n = 10, 12 (all); 14, 16 girth ≥ 4 | 60 + 7 848 + 7 + 388 | 0 |
| 6- and 7-regular, small n | 295 | 0 |

Randomized local search (double-edge swaps, about 3.5×10^7 graph evaluations for cubic n = 20–34 and 4- to 6-regular n = 13–20; `code/climb.c`, `code/climb_log.txt`) also found nothing.

Two structural observations from this phase:

* For every maximal matching `M` one would like an independent dominating set inside `V(M)`. That set automatically has at most `|M|` vertices. Such a set exists in almost all cases, but **not always** (`code/vm.c`). There are cubic graphs on 14 and 16 vertices, and a 4-regular graph on 12, where every minimum maximal matching fails. There, unmatched vertices must enter the dominating set, each "paid for" by a matching edge with no chosen endpoint.
* A natural non-regular generalization is false at 8 vertices (`code/hypex.c`). It assumes each unmatched `u` has `d(u) > d_U(x)` for all neighbours `x`.

This pointed to the "pay with unused matching edges" mechanism, which leads to the construction below.

## 3. The construction

### 3.1 Graphs from balanced 3-CNF formulas

Let `F` be a CNF formula on variables `x_1,…,x_k` such that:

* every clause has exactly 3 literals on 3 distinct variables, and
* every literal (`x_i` and `¬x_i`) occurs in exactly two clauses.

Counting literal occurrences gives `3m = 4k`, so `m = 4k/3`.

Define `G_F`:

* vertices: one vertex `c_j` per clause, and one vertex per literal (`x_i` and `¬x_i` are distinct vertices);
* edges: `c_j — ℓ` whenever literal `ℓ` occurs in clause `c_j`, and `x_i — ¬x_i` for every `i`.

Clause vertices have degree 3. A literal vertex has its 2 clauses plus its complement, so degree 3. Hence `G_F` is a simple cubic graph on `m + 2k = 10k/3` vertices. The clause vertices form an independent set, so `M = {x_i ¬x_i}` is a **maximal matching** with `k` edges, and therefore `μ*(G_F) ≤ k`.

### 3.2 Lemma 1 (exact formula for `i(G_F)`)

Call a *partial assignment* `ρ` a choice for each variable of *true*, *false* or *free*. A free variable makes both of its literals false for the purpose of satisfying clauses. Write

* `u(ρ)` = number of clauses with no true literal,
* `f(ρ)` = number of free variables.

Call `ρ` *admissible* if, for every free variable `x_i`, both `x_i` and `¬x_i` occur in clauses that are unsatisfied by `ρ`. Then

```
i(G_F) = k + def(F),     def(F) := min over admissible ρ of ( u(ρ) − f(ρ) ).
```

*Proof.* Let `I` be an independent dominating set.

* `I` contains at most one of each pair `{x_i, ¬x_i}`, since they are adjacent. Read `I` as a partial assignment `ρ`: `x_i ∈ I` means true, `¬x_i ∈ I` means false, neither means free.
* A clause vertex not in `I` needs a neighbour in `I`, i.e. its clause has a true literal. A clause vertex in `I` has no neighbour in `I`, i.e. its clause has no true literal. So `I ∩ {clauses}` is exactly the set of clauses unsatisfied by `ρ`.
* A literal vertex outside `I` must be dominated. If its complement is in `I`, that does it. Otherwise (its variable is free) it must lie in a clause that is in `I`, i.e. unsatisfied. That is exactly admissibility.
* Hence `|I| = (k − f(ρ)) + u(ρ)`.

Conversely, every admissible `ρ` defines an independent dominating set of this size in the same way. ∎

**Corollary.** If `def(F) ≥ 1`, then `i(G_F) ≥ k + 1 > k ≥ μ*(G_F)`, so `G_F` is a cubic counterexample. Note that `def(F) ≥ 1` requires `F` to be unsatisfiable, since a satisfying assignment gives `u = f = 0`.

### 3.3 Lemma 2 (a sufficient "rainbow cycle" criterion)

Let `Ψ(F)` be the edge-coloured multigraph on the clauses. For each variable `v` it has an edge of colour `v` between every clause containing `v` and every clause containing `¬v`. A *rainbow cycle* is a cycle whose edges have pairwise distinct colours.

**If `F` is unsatisfiable and `Ψ(F)` has no rainbow cycle, then `def(F) ≥ 1`.**

*Proof.* Let `ρ` be admissible, with free set `S` and unsatisfied clauses `W`.

* If `S = ∅`, then `u(ρ) ≥ 1` because `F` is unsatisfiable.
* If `S ≠ ∅` and `|W| ≤ |S|`: admissibility gives, for each `v ∈ S`, an edge of colour `v` with both ends in `W`. That is `|S| ≥ |W|` edges of distinct colours on `|W|` vertices. Such a set of edges contains a cycle, and it is rainbow. This contradicts the assumption.

So `u(ρ) − f(ρ) ≥ 1` in all cases. ∎

In `G_F`, a rainbow cycle is exactly a cycle `c_1, ℓ_1, ¬ℓ_1, c_2, ℓ_2, ¬ℓ_2, …` that alternates between a clause vertex and a matching edge. The construction has a free variable "paid for" by an unsatisfied clause precisely along such cycles. Lemma 2 is not needed for the example below, whose deficit was computed exhaustively, but it explains the mechanism.

### 3.4 The explicit example

Unsatisfiable balanced formulas are rare: none were found among 4×10^6 random formulas with 6 or 9 variables. I searched by simulated annealing (`code/b2anneal.c`), swapping literal occurrences between clauses to drive the number of satisfying assignments to 0. This found the following formula with `k = 15` variables and `m = 20` clauses (`counterexample/formula15.txt`, DIMACS in `formula15.cnf`):

```
(-15 -5 1) (-10 8 15) (13 11 9) (-6 -4 -11) (14 -4 9) (4 13 -11) (-10 5 -2) (15 2 -8) (-13 14 4) (-14 -12 -13)
(-7 1 -3) (7 -3 -14) (-8 -2 3) (-12 -1 6) (-9 7 6) (-1 12 -5) (10 8 3) (5 -15 2) (12 10 -7) (-6 -9 11)
```

* `F` is unsatisfiable: brute force over all 2^15 assignments, and the CaDiCaL SAT solver.
* `def(F) = 1`: exhaustive search over all 3^15 admissible partial assignments (with a valid pruning bound).

So `G = G_F` (50 vertices, 75 edges; `counterexample/G50_edges.txt`, `G50.json`) is connected and cubic with

* `μ*(G) = 15`: the matching `{x_i ¬x_i}` (`maximal_matching_15.txt`), and no maximal matching has ≤ 14 edges;
* `i(G) = 16`: an explicit independent dominating set of size 16 exists, and none of size ≤ 15;
* `γ(G) = 16`, so it also refutes `γ(G) ≤ γ_e(G)`, like the published example.

`F` does contain rainbow cycles, e.g. clauses 1, 8, 7 with colours 15, 2, 5. So Lemma 2 does not apply directly, and its deficit was established by the exhaustive computation.

### 3.5 Verification (five independent methods)

1. `counterexample/verify_pure_python.py` (standard library only, about 1 s). It checks cubic, connected and simple; that the matching is maximal; and the explicit size-16 set. It then runs exhaustive branch-and-bound on `G` proving that no independent dominating set has ≤ 15 vertices, and on `L(G)` proving that no maximal matching has ≤ 14 edges.
2. `counterexample/verify_via_formula.py` (standard library only, about 80 s). It checks the formula format and unsatisfiability, computes `def(F) = 1` over all 3^15 partial assignments, and checks that `G50.json` is exactly `G_F`.
3. `counterexample/verify_with_sat.py` (needs `python-sat`). It uses CaDiCaL and Glucose with sequential-counter cardinality encodings: "independent dominating set with ≤ 15 vertices" is UNSAT; "≤ 16" is SAT, and the model is checked; "maximal matching ≤ 14" is UNSAT.
4. `code/eval.c`: an independent C branch-and-bound computing `i(G) = 16` and `μ*(G) = 15`.
5. `counterexample/verify_via_clause_sets.py` (standard library only, about 2 s). An admissible assignment is determined by its set `W` of unsatisfied clauses: the free variables are exactly those occurring in both polarities in `W`. The script enumerates all 2^20 clause sets and shows that none of the 161 717 non-empty sets with at least as many both-polarity variables as clauses can be completed. See the paper, Lemma 7 and Proposition 11.

The SAT check also shows that no dominating set has ≤ 15 vertices, so `γ(G) = 16`. The paper (`paper/txgraffiti-conjecture-3.pdf`) gives a 10-case hand-checkable proof that `F` is unsatisfiable.

### 3.6 Prior art found afterwards

As stated in Section 0, the inequality `i(G) ≤ γ_e(G)` for regular graphs had already been refuted by a 50-vertex cubic graph before September 2026 (Afrasyab, arXiv:2609.10783; Gupta, arXiv:2608.22498). Gupta also proved `γ ≤ γ_e` for degree ≥ 7, and for cubic graphs on ≤ 48 vertices. This makes the 50-vertex example order-minimal for the domination version. The constructions above (Lemmas 1–2, the annealing search) were developed independently here.

---

## 4. Other conjectures examined

| Conjecture | Source | What I did | Status found |
|---|---|---|---|
| Catch-Up draws when `N(N+1)/2` is even | Isaksen–Ismail–Brams–Nealen 2015 | Exact solver (`other-investigations/catchup/cu2.c`, transposition tables). It reproduces all published values `N ≤ 20` and computes `N = 21, 22`: first player wins; `N = 23, 24`: draw, with **every** first move drawing. Simple explicit strategies (greedy, minimal overshoot, …) do not guarantee draws. `N = 25` did not finish. | Open, but others are actively extending the computation (GitHub issue of 25 Nov 2026). No proof idea in sight. |
| Fonollosa: least valid modulus is `2^n − 2^⌊log₂n⌋` | arXiv:2607.08366 (Jul 2026) | Exhaustive search (`minmod/mm2.c`) confirms the minimum over **all** n-sets is 2, 6, 12, 28, 60 for n = 2–6. Annealing for n = 7 finds a valid set mod 124 and none mod 123, 122, 120, 116. The natural lattice-packing lower bound gives only `2^{n−1}`, because it ignores cyclicity of `Z_N`. | Open; looks true; proof needs a new idea. |
| Unique crystal components | Abrate–Barbero–Cerruti–Murru, arXiv:1601.03081 | New characterization: odd `n = ab` is a crystal iff `(a+b) ∣ (ab+1)` and `((ab+1)/(a+b) + 1) ∣ (a+b)`. All crystals come from Vieta chains `n + 1 = 2kw(2w−1)`, with `w_0 = 0`, `w_1 = 1`, `w_{i+1} = (k−2)w_i − w_{i−1} + 1`. Equivalently `a = q+u`, `b = q+v` with `uv = q²−1` and `(q+1) ∣ (u+v−2)`. **No two crystals coincide up to 10^20** (3 003 171 crystals; `crystal/crystal_big.c`). | Open; a proof seems to need Diophantine methods for infinitely many curves. |
| WOWII Conjecture 372: `γ_t(T) ≥ τ(T)/(p(T)−1)` for trees | Graffiti.pc | Short proof for `p ≥ 3`. A maximum matching has ≤ `|S| + c(S) − 1 ≤ (3/2)γ_t − 1` edges, for `S` a minimum total dominating set with `c(S)` components. The remaining case `p = 2` is exactly "two paths joined by an edge". All trees up to 14 vertices were checked. | **Already resolved** (J. J. Gebendorfer, manuscript of 28 Oct 2026; a Lean 4 formalization repository uses the same `p ≥ 3` / `p ≤ 2` split). |
| TxGraffiti Conjecture 2: `Z(G) ≤ α(G)+1` for subcubic `G ≠ K₄` | arXiv:2507.17780 | (status check only) | **Already refuted** (M. Fischer, arXiv:2607.23664, Jul 2026). |
| `S(k) > 0`, `S(k) > k`, … for a theta-function sum | Berndt–Bhat–Meyer–Xie–Zaharescu, arXiv:2501.03234 | Reduced `S(k)` to `Σ_{h odd < k} Σ_{j=1}^{k−1} (−1)^{⌊hj/k⌋}` and found the character-sum structure. | Asymptotic `S(p) ~ ½ p log p` proved in 2026 (S. Fraser, GitHub `theta-sum`), with exact checks to 6·10^6. Positivity for all p is open only in an astronomically large range. Closing it needs explicit Kloosterman-sum constants. |
| OEIS A245211 (only n = 21), A245212 (only powers of 2), A215926 (multiplier ∈ {1, 3, 2^j}) | OEIS | Verified A245211/A245212 for n ≤ 10^8 (`divisor-sums/ds.c`). Showed A215926's conjecture is tied to the open problem of odd "almost perfect" numbers. | Open; perfect-number-type equations. |
| Remoteness-minimizing tree with given segment sequence has ≤ 2 branch vertices | Allie–Du Preez–Hefty–Mafunda, arXiv:2611.27685 (20 Nov 2026), Conj. 4.4 | Exact formula: a leaf on a pendant segment `ℓ` at hub `h` has transmission `Q'/2 + ℓ(Λ−ℓ) + W(h)`, where `W(h) = Σ_e ℓ_e·dist(h, near end of e)`. Exhaustive enumeration of all ≤2-branch trees against all 3-hub trees for about 20 000 segment sequences (`remoteness/fast.c`). A continuum model first suggested 3-hub wins, but the exact discrete optimum over ≤2-branch trees always wins, by a margin of at least 2 in every case tested. | Open; strong evidence that it is true. |

## 5. Reproducing

```
cd counterexample
python3 verify_pure_python.py G50.json      # ~1 s, no dependencies
python3 verify_via_formula.py formula15.txt # ~80 s, no dependencies
python3 verify_via_clause_sets.py formula15.txt # ~2 s, no dependencies
pip install python-sat && python3 verify_with_sat.py G50.json   # optional
```

C programs in `code/` and `other-investigations/` compile with `cc -O2 file.c`. Each has a usage line at the top. The exhaustive runs in Section 2 used shortcode (`.scd`) files of connected regular graphs from M. Meringer's regular-graphs data pages; they are not redistributed here.

## 6. Note on method

This investigation was carried out with the help of an AI assistant: literature search, code, computations, and drafting of this report.
