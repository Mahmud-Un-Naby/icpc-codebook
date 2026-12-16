# ICPC Dhaka Regional codebook

**First draft ready for team review.** All requested topics and additions have code or a formula sheet. Use the checkboxes under Contents to mark entries the team has reviewed for print. Retain both recursive segment tree templates until then.

## Progress

- [x] Inspect existing files and create the shared GitHub repository.
- [x] Confirm the original list, all six suggested additions and the extra topics.
- [x] Match accepted CSES solutions to topics. Keep original submissions in the Git-ignored `cses/` folder.
- [x] Prepare C++ drafts and two formula sheets.
- [x] Compile with GNU C++17 and run [local checks](tests/check.sh).
- [x] Compare the current templates with the original solutions and record concrete improvements.
- [x] Rebuild [centroid decomposition](Centroid-Decomposition.cpp) with iterative walks, a centroid parent tree, two examples and a [guide to adapting them](Centroid-Decomposition.md).
- [x] Add [digit DP](DigitDP.cpp) with a [guide to changing the state](DigitDP.md) and brute-force comparisons.
- [x] Add [on-site debugging](Debugging.md), local logging and a reproducible stress test.
- [x] Check the [Dhaka 2026 on-site reference rules 10–11](https://iubat.ac.bd/icpc/contest/rules).
- [x] Select [BinaryLift.cpp](BinaryLift.cpp) as the sole binary lifting template.
- [x] Review all 37 [CSES Mathematics tasks](https://cses.fi/problemset/), write [short derivations and formulas](CSESMath.md) and check the samples.
- [x] Add the [range XOR basis](XorBasis.cpp) and compare both query methods against subset enumeration.
- [x] Add a [merge sort tree](MergeSortTree.cpp) for static range counts and order statistics.
- [ ] Compare alternatives in team practice and mark the entries below.
- [ ] Format and proofread the PDF after team selection.

**Print checklist.** Use at most 25 single-sided A4 or US Letter pages. Put the university and team names at the top left and the page number at the top right of each page. Check readability from 0.5 m without magnification. Keep all notes on the front and every back blank. Submit the reference to the volunteers for inspection on opening day.

## Implementation review

### Changes worth making before print

These proposed changes keep the public queries and indexing familiar. They are pending team review.

| Priority | Template | Recommended change | Why |
| --- | --- | --- | --- |
| 1 | [Recursive range sum](SegTreeRecursive.cpp) | Copy the array into `values` starting at `size - 1`. Pull sums from `size - 2` down to the root at index 0. | Build in O(n) instead of calling `update` n times in O(n log n). The recursive queries and updates stay identical. |
| 2 | [Distance rerooting](Reroot.cpp) | Add each non-root subtree size to `total_distance[0]` as `fill_subtree_size` returns. Drop `fill_dist_for_root`. | Every edge contributes once per vertex below it. This removes one full DFS and keeps the same reroot formula. |
| 3 | [Smallest prime factors](Sieve.cpp) | Finish initializing prime entries inside `fill_spf()`. Let `mobius()` compute only Möbius and totient values. | Currently `spf[1009]` stays zero until `mobius()` runs. Copying just the sieve and `factor_small(1009)` would divide by zero. The documented two-call sequence works. |

In local tests, the first two alternatives reproduced the current segment tree contents for 150 arrays and all distance sums on 150 random trees.

### Changes that depend on contest limits

- **Deep chains.** With GCC 13.3, `-O2 -std=gnu++17` and an 8 MiB stack, [HLD](HLD.cpp) and [low-link DFS](LowLink.cpp) crashed on a 100,000-vertex path. [Binary lifting](BinaryLift.cpp) and [Dinic](Dinic.cpp) crashed at 200,000. The same inputs passed with 64 MiB. If stack space is tight, use an explicit traversal order for tree preprocessing and explicit DFS frames for low-link and deep flow paths. The contest stack limit remains unverified.
- **Large dictionaries.** For the [trie](Trie.cpp), 26 integer child indices plus two counters took 112 bytes per node here, compared with 216 bytes for pointers and counters. That saves about 99 MiB per million nodes before container overhead. Prefer indices under memory pressure.

Keep the [suffix array](SuffixArray.cpp) rank levels when constant-time equal-length comparisons matter.

### Improvements already in the codebook

Keep these edits when copying from older submissions. Some examples use inputs outside the original tasks’ constraints to show why the changes matter for reuse.

| Template | What the original did | What to retain |
| --- | --- | --- |
| [Centroid decomposition](Centroid-Decomposition.cpp) | The earlier template only counted paths of one length. | Reuse the iterative core. For k edges, skip components smaller than k + 1 and collect depths only through k. For online queries, build all centroid chains. |
| [Preli point chmax](SegTreeChmax.cpp) | On two zeros, updating index 0 to 5 also changed index 1 to 5. | Descend into just the child containing the index. |
| [Lazy segment tree](SegTreeLazy.cpp) | Starting from two zeros, setting the first element to 7 and then both to 0 left a point query returning 7. | Use `has_set` so zero is a valid pending assignment. |
| [Miller–Rabin](MillerRabin.cpp) | The five-base version classified `2152302898747 = 6763 × 10627 × 29947` as prime. | Keep the 64-bit witness set and widened modular multiplication. |
| [Convex hull](Geometry.cpp) | Three distinct collinear points produced four outputs because the middle point appeared twice. | Deduplicate and handle an all-collinear set once. |
| [Divide-and-conquer DP](DivideConquerDP.cpp) | Subarray Squares stored all interval costs in an O(n²) table. | Compute squared interval sums from O(n) prefix storage in O(1) per cost. |

## Decisions for practice

| Topic | Keep for comparison | What to check |
| --- | --- | --- |
| Recursive segment tree | CSES assignment and preli point maximum | Does a smaller update replace the old value? |
| Segment tree layout | Iterative and recursive | Which version is easier to adapt under time pressure? |
| Suffix array | Saved rank levels | Compare the memory cost with Kasai plus RMQ if needed |
| Deep recursion | Familiar DFS implementations | Check stack limits on long chains before a contest |
| Page budget | All drafts | Select entries for 25 pages and decide whether the short trace macro is enough for print |

## Contents

Problem names and IDs identify the CSES sources. Checkboxes mean **team review complete**. See [usage and tests](README.md) for dependencies and conventions.

### 1. Data structures and hashing

- [ ] **[DSU](DSU.cpp)** — Road Construction (1676). Union by size, component size and largest component.
- [ ] **[Sparse table](SparseTable.cpp)** — Static Range Minimum Queries (1647). Inclusive `fastQuery(L,R)` for min, max or GCD.
- [ ] **[Fenwick tree](Fenwick.cpp)** — Forest Queries II (1739). 1D and 2D inclusive sums, inversion counting and frequency selection.
- [ ] **[Iterative segment tree](SegTree.cpp)** — Path Queries II (2134). Point assignment and maximum over `[L,R)`.
- [ ] **[Recursive segment tree · assignment](SegTreeRecursive.cpp)** — Dynamic Range Sum Queries (1648). Point assignment and range sum over `[l,r)`.
- [ ] **[Recursive segment tree · chmax](SegTreeChmax.cpp)** — Preli variant. Point maximum and range maximum, initially zero.
- [ ] **[Lazy segment tree](SegTreeLazy.cpp)** — Range Updates and Sums (1735). Range add, set and sum. Zero is a valid assignment.
- [ ] **[Merge sort tree](MergeSortTree.cpp)** — Static array, indices `[l,r)`. Count values below a threshold or within `[lo,hi]` in O(log² n). Find the kth smallest in O(log³ n).
- [ ] **[XOR basis](XorBasis.cpp)** — Insert, test representability, get rank and maximize XOR.
- [ ] **[Range XOR basis](XorBasis.cpp)** — Swap in the later pivot and filter by left endpoint. [Examples](XorBasis.md) for a sweep by right endpoint and saved prefixes in arbitrary query order.
- [ ] **[Custom hash](CustomHash.cpp)** — SplitMix64 with a seed from `chrono::steady_clock`, fixed for the run.

### 2. Trees

- [ ] **[Binary lifting](BinaryLift.cpp)** — Counting Paths (1136). `up[k][v]`, LCA and distance queries. `kth_ancestor` returns −1 above the root.
- [ ] **[Heavy-light decomposition (HLD)](HLD.cpp)** — Path Queries II (2134). Path maximum, point updates, LCA, kth ancestor and edge indexing.
- [ ] **[Tree rerooting](Reroot.cpp)** — Tree Distances II (1133). Distance sums for each root and a note on prefix/suffix merges.
- [ ] **[Centroid decomposition](Centroid-Decomposition.cpp)** — [Adaptation guide](Centroid-Decomposition.md). A counts paths of k edges (CSES 2080). B marks vertices and queries the nearest mark in a weighted tree.

### 3. Graphs, flow and assignment

- [ ] **[0–1 BFS](ShortestPaths.cpp)** — deque for edge weights 0 and 1.
- [ ] **[Dijkstra](ShortestPaths.cpp)** — Shortest Routes I (1671). Nonnegative weights and path recovery.
- [ ] **[Bridges and articulation points](LowLink.cpp)** — low-link DFS with edge IDs for parallel edges.
- [ ] **[Kosaraju](Kosaraju.cpp)** — Planets and Kingdoms (1683). Component IDs increase along condensation edges.
- [ ] **[2-SAT](TwoSat.cpp)** — Giant Pizza (1684). Even literals are negative, odd literals positive.
- [ ] **[Dinic](Dinic.cpp)** — Download Speed (1694) and Police Chase (1695). 64-bit capacities and residual min-cut.
- [ ] **[Hungarian algorithm](Hungarian.cpp)** — minimum-cost assignment, rectangular input and recovery of the chosen pairs.

### 4. Strings

- [ ] **[Z-function](Z.cpp)** — Finding Borders (1732) and String Matching (1753). `z[0] = 0`, match lengths may exceed the pattern length.
- [ ] **[KMP](KMP.cpp)** — prefix function and overlapping matches.
- [ ] **[Trie](Trie.cpp)** — Word Combinations (1731). Exact and prefix counts with duplicates, lowercase a–z.
- [ ] **[Aho–Corasick](AhoCorasick.cpp)** — Lowercase transitions, failure links and counts per pattern.
- [ ] **[Manacher](Manacher.cpp)** — odd and even palindrome radii and substring tests.
- [ ] **[Rolling hash](RollingHash.cpp)** — Double hash with a shared randomized base. Query by start and length.
- [ ] **[Rabin–Karp](RollingHash.cpp)** — Verify candidate matches against the text. Use KMP for repetitive input.
- [ ] **[Suffix array](SuffixArray.cpp)** — Doubling with saved rank levels, LCP and substring comparison.

### 5. Dynamic programming

- [ ] **[Digit DP](DigitDP.cpp)** — Fresh template for Counting Numbers (2220) and digit sums divisible by k. [Adaptation guide](DigitDP.md) covers leading zeros, combined states and distinct digits.
- [ ] **[Matrix chain multiplication](MatrixChain.cpp)** — interval DP, dimension indexing and split reconstruction.
- [ ] **[Divide-and-conquer DP optimization](DivideConquerDP.cpp)** — Subarray Squares (2086). Inclusive 1-based cost, nondecreasing optimal splits.
- [ ] **[Li Chao tree](LiChao.cpp)** — insert lines and query a minimum over an integer domain.

### 6. Geometry

- [ ] **[Geometry helpers](Geometry.cpp)** — CSES 2189–2192. Orientation, segment intersection, twice the area and point-in-polygon.
- [ ] **[Fractions](Fraction.cpp)** — Normalized finite ratios. Cross products must fit signed 128-bit integers.
- [ ] **[Convex hull](Geometry.cpp)** — Convex Hull (2195). Include boundary points once, including all-collinear input.

### 7. Mathematics

- [ ] **[CSES Mathematics](CSESMath.md)** — 31 problems with short derivations and formulas, plus [six quick lookups](CSESMath.md#quick-lookups). Select the most useful entries for print.
  - [Divisors and representations](CSESMath.md#divisors-and-representations) — quotient blocks, divisor products, inclusion–exclusion, triangular numbers and four squares.
  - [Counting and permutations](CSESMath.md#counting-and-permutations) — Josephus queries, ranking, cycle lengths, bracket reflection and rotational symmetry.
  - [Powers and walks](CSESMath.md#powers-and-walks) — nested powers, Fibonacci doubling, dice sequences and walks of exactly k edges.
  - [Probability](CSESMath.md#probability) — dice sums, empty squares, expected maxima, inversions and rounding ties to even.
  - [Games](CSESMath.md#games) — Nim, even stairs, parity and splitting heaps.

#### Modular arithmetic and number theory

- [ ] **[Mint](Mint.cpp)** — Compile-time modulus. Division needs prime modulus and a nonzero divisor.
- [ ] **[Factorials and inverse factorials](Combinations.cpp)** — Binomial Coefficients (1079). Precompute through a bound below the prime modulus.
- [ ] **[Extended GCD and generalized CRT](CRT.cpp)** — Merge congruences with non-coprime moduli. The LCM must fit `i64`.
- [ ] **[Sieve](Sieve.cpp)** — Counting Coprime Pairs (2417). Smallest prime factors, repeated factorization and Euler’s totient.
- [ ] **[Möbius function](Sieve.cpp)** — Counting Coprime Pairs (2417). Möbius recurrence and coprime index pairs.
- [ ] **[Miller–Rabin](MillerRabin.cpp)** — Next Prime (3396). Expanded to [deterministic 64-bit bases](https://cp-algorithms.com/algebra/primality_tests.html).
- [ ] **[Pollard's rho](PollardRho.cpp)** — Retry failed splits and collect prime exponents with Miller–Rabin.
- [ ] **[Number theoretic transform (NTT)](NTT.cpp)** — Modular convolution with Mint, modulus 998244353 and length up to 2²³.

### 8. Formula sheets

- [ ] **[Number theory](NumberTheory.md)** — GCD and LCM identities, divisor count and sum, Euler's totient, Möbius inversion, modular inverse conditions, Legendre's formula and lifting the exponent (LTE).
- [ ] **[Combinatorics](Combinatorics.md)** — binomial identities, stars and bars with bounds, inclusion–exclusion, derangements, Catalan numbers, Stirling numbers, Cayley's formula and Burnside's lemma.

### 9. On-site debugging

- [ ] **[Debugging guide](Debugging.md)** — Quick trace, verdict checklist, sample comparison, optional GDB and sanitizers, and team printouts.
- [ ] **[Local logger](Debug.cpp)** — `dbg` for expressions and nested containers, `dcheck` for invariants. Both switch off without `-DLOCAL`.
- [ ] **[Stress testing](Stress.cpp)** — Compare a solution with brute force, save the first counterexample and replay it. Practice on digit DP with `-DDEMO_BUG`.
