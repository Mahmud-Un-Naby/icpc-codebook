# ICPC Dhaka Regional codebook

**First draft ready for team review.** All requested topics and additions have code or a formula sheet. Use the checkboxes under Contents to mark entries the team has reviewed for print. Retain both binary lifting and both recursive segment tree templates until then.

## Progress

- [x] Inspect existing files and create the shared GitHub repository.
- [x] Confirm the original list, all six suggested additions and the extra topics.
- [x] Match accepted CSES solutions to topics. Keep original submissions in the Git-ignored `cses/` folder.
- [x] Prepare C++ drafts and two formula sheets.
- [x] Compile with GNU C++17 and run [local checks](tests/check.sh).
- [ ] Compare alternatives in team practice and mark the entries below.
- [ ] Check regional reference rules, then format and proofread the PDF.

## Decisions for practice

| Topic | Keep for comparison | What to check |
| --- | --- | --- |
| Binary lifting | Counting Paths and Distance Queries | Table orientation and missing-ancestor sentinel |
| Recursive segment tree | CSES assignment and preli point maximum | Does a smaller update replace the old value? |
| Segment tree layout | Iterative and recursive | Which version is easier to adapt under time pressure? |
| Suffix array | Saved rank levels | Compare the memory cost with Kasai plus RMQ if needed |
| Deep recursion | Familiar DFS implementations | Check stack limits on long chains before a contest |
| Page budget | All drafts | Decide what fits after checking the regional rules |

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
- [ ] **[XOR basis](XorBasis.cpp)** — Insert, test representability, get rank and maximize XOR.
- [ ] **[Custom hash](CustomHash.cpp)** — SplitMix64 with a seed from `chrono::steady_clock`, fixed for the run.

### 2. Trees

- [ ] **[Binary lifting · BinaryLift](BinaryLift.cpp)** — Counting Paths (1136). `up[k][v]`, `kth_ancestor` returns −1 above the root.
- [ ] **[Binary lifting · Binary_Lift](Binary_Lift.cpp)** — Distance Queries (1135). `up[v][k]`, `kth_Ancestor` returns −2 for one-based output.
- [ ] **[Heavy-light decomposition (HLD)](HLD.cpp)** — Path Queries II (2134). Path maximum, point updates, LCA, kth ancestor and edge indexing.
- [ ] **[Tree rerooting](Reroot.cpp)** — Tree Distances II (1133). Distance sums for each root and a note on prefix/suffix merges.
- [ ] **[Centroid decomposition](Centroid-Decomposition.cpp)** — Fixed-Length Paths I (2080). Count pairs at distance k and avoid pairs from the same child.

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

- [ ] **[Matrix chain multiplication](MatrixChain.cpp)** — interval DP, dimension indexing and split reconstruction.
- [ ] **[Divide-and-conquer DP optimization](DivideConquerDP.cpp)** — Subarray Squares (2086). Inclusive 1-based cost, nondecreasing optimal splits.
- [ ] **[Li Chao tree](LiChao.cpp)** — insert lines and query a minimum over an integer domain.

### 6. Geometry

- [ ] **[Geometry helpers](Geometry.cpp)** — CSES 2189–2192. Orientation, segment intersection, twice the area and point-in-polygon.
- [ ] **[Fractions](Fraction.cpp)** — Normalized finite ratios. Cross products must fit signed 128-bit integers.
- [ ] **[Convex hull](Geometry.cpp)** — Convex Hull (2195). Include boundary points once, including all-collinear input.

### 7. Modular arithmetic and number theory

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
