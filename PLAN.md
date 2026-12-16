# ICPC Dhaka Regional codebook

**Current stage — review the topic list and preferred templates.** The proposed core has 27 code entries and two formula sheets. All additions are optional. No implementation or PDF work has started in this planning pass.

## Decisions for our first review

| Decision | Proposal | Team choice |
| --- | --- | --- |
| Scope | Keep the full core and add A–F below | Open |
| Familiar templates | Preserve the names, indexing, function signatures and control flow you use in contests | List the topics to preserve |
| Segment tree | Use the iterative version already shared by HLD and SegTree | Iterative or recursive? |
| Remaining topics | Use short, readable C++ with a small usage example | Open |

For a preferred CSES submission, save the source as a `.cpp` file under `cses/` in this repository. Only include code you want to share publicly.

## Progress

- [x] Inspect the codebook folder and look for reusable snippets in the workspace.
- [ ] Agree on the core, extras and preferred source for each familiar topic.
- [ ] Write or adapt the code and prepare the formula sheets.
- [ ] Test the entries and try using them in a team practice session.
- [ ] Check the regional rules for reference materials, then lay out and proofread the PDF.

## Proposed contents

Links open files in this repository. Paths starting with `../` refer to local candidates outside the repository. Add **Keep** to a topic to preserve your version, or **CSES** if you plan to supply another source. Check an entry once it is ready and tested.

### 1. Data structures and hashing

- [ ] **DSU** — path compression, union by size and component size.
- [ ] **Sparse table** — static min, max or GCD queries. State when overlapping blocks are valid.
- [ ] **Segment tree** — [iterative](SegTree.cpp) point assignment and range maximum. The recursive preli version in `../icpc_preli_2026/a.cpp` uses point `chmax` and currently visits both children on every update.
- [ ] **XOR basis** — insert, test representability, get rank and maximize XOR.
- [ ] **Custom hash** — SplitMix64 with a seed from `chrono::steady_clock`, fixed for the run.

### 2. Trees

- [ ] **Binary lifting** — kth ancestor, LCA and distance. Define what happens above the root.
- [ ] **Heavy-light decomposition (HLD)** — [current solution](HLD.cpp) with path maximum, point updates, LCA and kth ancestor. Show how edge values change the last interval.
- [ ] **Tree rerooting** — a two-pass example with distance sums, then the prefix/suffix method for excluding one child.
- [ ] **Centroid decomposition** — [unfinished draft](Centroid-Decomposition.cpp). Fix the tree input loop and agree on an example. Nearest marked vertex is a useful first choice.

### 3. Graphs, flow and assignment

- [ ] **Kosaraju** — strongly connected components (SCCs) and component numbering order.
- [ ] **2-SAT** — reuse Kosaraju. Show literal encoding, clauses, forced values and assignment recovery.
- [ ] **Dinic** — `../Dinic.cpp` includes residual reachability for min-cut. Check capacity types throughout.
- [ ] **Hungarian algorithm** — minimum-cost assignment, rectangular input and recovery of the chosen pairs.

### 4. Strings

- [ ] **Z-function** — define `z[0]` and show pattern matching.
- [ ] **KMP** — prefix function and overlapping matches.
- [ ] **Trie** — insertion, exact word and prefix counts. Confirm the alphabet.
- [ ] **Aho–Corasick** — failure links, transitions and per-pattern occurrence counts.
- [ ] **Rolling hash** — double hashing in `../j.cpp` with substring queries by start and length.
- [ ] **Rabin–Karp** — reuse the rolling hash for pattern search and explain collision handling.
- [ ] **Suffix array** — doubling in `../SuffixArray.cpp` with ranks, substring comparison and LCP queries. Decide whether to keep all rank levels or use Kasai's LCP array to save space.

### 5. Dynamic programming

- [ ] **Matrix chain multiplication** — interval DP, dimension indexing and split reconstruction.
- [ ] **Divide-and-conquer DP optimization** — recurrence, valid split bounds and the monotone-optimum condition.

### 6. Geometry

- [ ] **Convex hull** — monotone chain, duplicate points, collinear boundary policy and wide cross products.

### 7. Modular arithmetic and number theory

- [ ] **Mint** — struct in `../Mint.cpp` and example with the `i64` alias in `../Avoid_Collision.cpp`. Document the prime-modulus and nonzero-divisor assumptions for division.
- [ ] **Möbius function** — sieve, divisor sums and a coprime-pair counting example.
- [ ] **Miller–Rabin** — deterministic witness set for 64-bit integers and overflow-safe modular multiplication.
- [ ] **Pollard's rho** — share the modular arithmetic and primality test. Retry failed splits and collect prime exponents.

### 8. Formula sheets

- [ ] **Number theory** — GCD and LCM identities, divisor count and sum, Euler's totient, Möbius inversion, modular inverse conditions, Legendre's formula and lifting the exponent (LTE).
- [ ] **Combinatorics** — binomial identities, stars and bars with bounds, inclusion–exclusion, derangements, Catalan numbers, Stirling numbers, Cayley's formula and Burnside's lemma.

Give each formula its assumptions and one short cue for when to use it.

## Suggested additions

| ID | Topic | Why include it? | Decision |
| --- | --- | --- | --- |
| A | Fenwick tree | Short prefix sums, inversion counting and kth item by frequency | Open |
| B | Lazy segment tree | Range add and assignment with the order of pending operations spelled out | Open |
| C | Bridges and articulation points | One low-link DFS with edge IDs to handle parallel edges | Open |
| D | Extended GCD and generalized CRT | Merge congruences even for non-coprime moduli. See `../Two_chandeliers.cpp` | Open |
| E | Sieve with smallest prime factor and totient, plus factorials and inverse factorials | Extend the Möbius sieve and Mint to cover repeated factorization and binomial queries | Open |
| F | Geometry helpers | Reuse hull orientation for segment intersection, polygon area and point-in-polygon tests | Open |

**If space permits**, consider Manacher, 0–1 BFS and Dijkstra, a Li Chao tree, or NTT. The existing [Fraction file](Fraction.cpp) is a stub. A partial fraction type in `../a.cpp` is available if exact ratios come up in practice.

## How we will prepare each entry

1. Start from the preferred submission where available. For new code, follow the local style of `work()`, `i64`, `i128`, zero-based indices and half-open ranges `[l, r)`. Preserve exceptions in familiar templates.
2. Keep one copy of shared code. Build SegTree before HLD, Kosaraju before 2-SAT, rolling hash before Rabin–Karp, and Miller–Rabin before Pollard's rho.
3. Record dependencies, time and memory complexity, one example call and the easiest mistake to make.
4. Compile each snippet with its stated dependencies. Check edge cases and compare against brute force on small random inputs where practical. Verify formula examples by hand.
