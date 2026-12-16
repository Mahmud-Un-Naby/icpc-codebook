# ICPC Dhaka Regional codebook

**Scope confirmed.** We will prepare and test the C++ code first, then format the PDF. The list includes the original topics, all six additions, and the extra topics previously listed for spare space. Decide how much fits in print after team practice.

## Template choices

- **Use the team's CSES submissions first.** Keep familiar names, indices, function signatures and control flow. Record the source problem for each adapted snippet. For topics without a submission, use a short, readable implementation.
- **Keep both segment trees.** The iterative template assigns a point. The recursive template takes the maximum of the old and new values. Keep lazy propagation as a separate entry.
- **Keep raw submissions local.** The Git-ignored `cses/` folder is for comparing source files. Share only the selected codebook templates.

## Progress

- [x] Inspect existing files and create the shared GitHub repository.
- [x] Confirm the list, template preferences and both segment tree versions.
- [ ] Match CSES submissions to topics and identify missing templates.
- [ ] Write or adapt the code and prepare both formula sheets.
- [ ] Test the entries and try using them in a team practice session.
- [ ] Check regional reference rules, then lay out and proofread the PDF.

## Contents

Check an entry after testing it. Links open files in this repository. Paths starting with `../` refer to local candidates.

### 1. Data structures and hashing

- [ ] **DSU** — path compression, union by size and component size.
- [ ] **Sparse table** — static min, max or GCD queries. State when overlapping blocks are valid.
- [ ] **Fenwick tree** — prefix sums, inversion counting and kth item with nonnegative frequencies.
- [ ] **Iterative segment tree** — [point assignment and range maximum](SegTree.cpp), also used in HLD.
- [ ] **Recursive segment tree** — point `chmax` and range maximum. Start from `../icpc_preli_2026/a.cpp` and fix the update so it visits just one branch.
- [ ] **Lazy segment tree** — range addition, assignment and sum. Document the order of pending operations.
- [ ] **XOR basis** — insert, test representability, get rank and maximize XOR.
- [ ] **Custom hash** — SplitMix64 with a seed from `chrono::steady_clock`, fixed for the run.

### 2. Trees

- [ ] **Binary lifting** — kth ancestor, LCA and distance. Define what happens above the root.
- [ ] **Heavy-light decomposition (HLD)** — [current solution](HLD.cpp) with path maximum, point updates, LCA and kth ancestor. Show how edge values change the last interval.
- [ ] **Tree rerooting** — a two-pass example with distance sums, then the prefix/suffix method for excluding one child.
- [ ] **Centroid decomposition** — [unfinished draft](Centroid-Decomposition.cpp). Fix the tree input loop and agree on an example. Nearest marked vertex is a useful first choice.

### 3. Graphs, flow and assignment

- [ ] **0–1 BFS** — deque for edge weights 0 and 1.
- [ ] **Dijkstra** — nonnegative edge weights, stale entries and path recovery.
- [ ] **Bridges and articulation points** — low-link DFS with edge IDs for parallel edges.
- [ ] **Kosaraju** — strongly connected components (SCCs) and component numbering order.
- [ ] **2-SAT** — reuse Kosaraju. Show literal encoding, clauses, forced values and assignment recovery.
- [ ] **Dinic** — `../Dinic.cpp` includes residual reachability for min-cut. Check capacity types throughout.
- [ ] **Hungarian algorithm** — minimum-cost assignment, rectangular input and recovery of the chosen pairs.

### 4. Strings

- [ ] **Z-function** — define `z[0]` and show pattern matching.
- [ ] **KMP** — prefix function and overlapping matches.
- [ ] **Trie** — insertion, exact word and prefix counts. Confirm the alphabet.
- [ ] **Aho–Corasick** — failure links, transitions and per-pattern occurrence counts.
- [ ] **Manacher** — odd and even palindrome radii and substring tests.
- [ ] **Rolling hash** — double hashing in `../j.cpp` with substring queries by start and length.
- [ ] **Rabin–Karp** — reuse the rolling hash for pattern search and explain collision handling.
- [ ] **Suffix array** — doubling in `../SuffixArray.cpp` with ranks, substring comparison and LCP queries. Decide whether to keep all rank levels or use Kasai's LCP array to save space.

### 5. Dynamic programming

- [ ] **Matrix chain multiplication** — interval DP, dimension indexing and split reconstruction.
- [ ] **Divide-and-conquer DP optimization** — recurrence, valid split bounds and the monotone-optimum condition.
- [ ] **Li Chao tree** — insert lines and query a minimum over an integer domain.

### 6. Geometry

- [ ] **Geometry helpers** — orientation, segment intersection, polygon area and point-in-polygon tests.
- [ ] **Fractions** — [stub](Fraction.cpp) and partial type in `../a.cpp`. Normalize exact ratios and compare safely.
- [ ] **Convex hull** — monotone chain, duplicate points, collinear boundary policy and wide cross products.

### 7. Modular arithmetic and number theory

- [ ] **Mint** — struct in `../Mint.cpp` and example with the `i64` alias in `../Avoid_Collision.cpp`. Document the prime-modulus and nonzero-divisor assumptions for division.
- [ ] **Factorials and inverse factorials** — precompute binomial coefficients with Mint for a prime modulus and a bound below the modulus.
- [ ] **Extended GCD and generalized CRT** — merge possibly non-coprime congruences. Local candidate in `../Two_chandeliers.cpp`.
- [ ] **Sieve** — smallest prime factors, repeated factorization and Euler's totient.
- [ ] **Möbius function** — sieve, divisor sums and a coprime-pair counting example.
- [ ] **Miller–Rabin** — deterministic witness set for 64-bit integers and overflow-safe modular multiplication.
- [ ] **Pollard's rho** — share the modular arithmetic and primality test. Retry failed splits and collect prime exponents.
- [ ] **Number theoretic transform (NTT)** — convolution and the maximum transform length for the chosen modulus.

### 8. Formula sheets

- [ ] **Number theory** — GCD and LCM identities, divisor count and sum, Euler's totient, Möbius inversion, modular inverse conditions, Legendre's formula and lifting the exponent (LTE).
- [ ] **Combinatorics** — binomial identities, stars and bars with bounds, inclusion–exclusion, derangements, Catalan numbers, Stirling numbers, Cayley's formula and Burnside's lemma.

Give each formula its assumptions and one short cue for when to use it.

## How we will prepare each entry

1. Start from the preferred submission where available. For new code, follow the local style of `work()`, `i64`, `i128`, zero-based indices and half-open ranges `[l, r)`. Preserve exceptions in familiar templates.
2. Keep one copy of shared code. Build SegTree before HLD, Kosaraju before 2-SAT, rolling hash before Rabin–Karp, and Miller–Rabin before Pollard's rho.
3. Record dependencies, time and memory complexity, one example call and the easiest mistake to make.
4. Compile each snippet with its stated dependencies. Check edge cases and compare against brute force on small random inputs where practical. Verify formula examples by hand.
