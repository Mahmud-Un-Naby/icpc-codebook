# CSES Mathematics

[Divisors and representations](#divisors-and-representations) · [Counting and permutations](#counting-and-permutations) · [Powers and walks](#powers-and-walks) · [Probability](#probability) · [Games](#games) · [Quick lookups](#quick-lookups)

Each title links to the original [CSES task](https://cses.fi/problemset/). Use $P=10^9+7$ when a task asks for modular output. Write $C(n,k)=\binom nk$, with zero for invalid choices. [Combinations.cpp](Combinations.cpp) needs a factorial table through the largest top argument, below $P$. Use [Mint.cpp](Mint.cpp) for modular division by a nonzero residue.

## Divisors and representations

### [Common Divisors · 1081](https://cses.fi/problemset/task/1081/)

**Find the largest GCD of values at two distinct array positions.** A candidate $d$ works as a common divisor exactly when at least two entries are multiples of $d$. Sum frequencies along multiples and scan $d$ downward, counting duplicate values separately.

$$
c_d=\sum_{j=1}^{\lfloor M/d\rfloor}\operatorname{freq}[jd],\qquad
\text{answer}=\max\{d:c_d\ge2\},\qquad M=\max_i a_i.
$$

### [Counting Coprime Pairs · 2417](https://cses.fi/problemset/task/2417/)

**Count pairs of indices $i<j$ with $\gcd(a_i,a_j)=1$.** Reuse $c_d$ above, so $C(c_d,2)$ counts pairs sharing divisor $d$. A pair with GCD $g$ gets weight $\sum_{d\mid g}\mu(d)$, which vanishes unless $g=1$. Use 64-bit counts and the [Möbius sieve](Sieve.cpp).

$$
\text{answer}=\sum_{d=1}^{M}\mu(d)\,\frac{c_d(c_d-1)}{2}.
$$

### [Sum of Divisors · 1082](https://cses.fi/problemset/task/1082/)

**Sum the divisor sums of all integers through $n$.** Divisor $d$ contributes once per multiple, giving $\sum_{d=1}^n d\lfloor n/d\rfloor$. Starting at $l=1$, group the [equal quotients](https://usaco.guide/problems/cses-1082-sum-of-divisors/solution) into $O(\sqrt n)$ blocks and advance to $r+1$. Reduce factors modulo $P$ before multiplying and use the modular inverse of two.

$$
q=\lfloor n/l\rfloor,\qquad r=\lfloor n/q\rfloor,\qquad
\text{add }q(l+r)(r-l+1)/2.
$$

### [Divisor Analysis · 2182](https://cses.fi/problemset/task/2182/)

**Given $N=\prod p_i^{a_i}$, find the count, sum and product of its divisors modulo $P$.** Choose each prime exponent independently for the count and sum, then pair each divisor $d$ with $N/d$ for the product. If any $a_i$ is odd, halve **one** even factor $a_i+1$ before multiplying the factors of $D$ modulo $P-1$. Otherwise build $\sqrt N$ from the halved exponents and use the full $D$ modulo $P-1$.

$$
D=\prod_i(a_i+1),\qquad S=\prod_i\frac{p_i^{a_i+1}-1}{p_i-1},\qquad
Q=\begin{cases}N^{D/2}&D\text{ even}\\(\prod_i p_i^{a_i/2})^D&D\text{ odd}.\end{cases}
$$

Keep $D\bmod P$ separately for output. The input primes are below $P$, so [exponent reduction](https://usaco.guide/problems/cses-2182-divisor-analysis/solution) applies.

### [Prime Multiples · 2185](https://cses.fi/problemset/task/2185/)

**Count integers in $[1,n]$ divisible by at least one of $k$ distinct primes.** Intersecting several conditions requires divisibility by their product. Alternate signs by subset size so an integer divisible by $t>0$ listed primes contributes $1-(1-1)^t=1$. Start each term at $n$ and divide successively by its chosen primes to avoid overflowing the product.

$$
\text{answer}=\sum_{\emptyset\ne S\subseteq\{1,\ldots,k\}}
(-1)^{|S|+1}\left\lfloor\frac{n}{\prod_{i\in S}p_i}\right\rfloor .
$$

### [Triangle Number Sums · 3406](https://cses.fi/problemset/task/3406/)

**Find the fewest positive triangular numbers $T_i=i(i+1)/2$ summing to $n$.** Since $8T_i+1=(2i+1)^2$, one term needs a square and two terms need $8n+2$ to be a sum of two squares. Such squares must both be odd, and a zero triangular term would already pass the first test. [Gauss's theorem](https://mathworld.wolfram.com/TriangularNumber.html) bounds the answer by three.

$$
\text{answer}=\begin{cases}
1&8n+1\text{ is square}\\
2&\text{else if }v_p(4n+1)\text{ is even for all primes }p\equiv3\pmod4\\
3&\text{otherwise.}
\end{cases}
$$

Here $v_p(x)$ is the exponent of $p$ in $x$. The [two-square test](https://mathworld.wolfram.com/SumofSquaresFunction.html) ignores the factor 2 in $8n+2$. Alternatively scan $T_i+T_j$ with two pointers from $i=1$ and the largest $j$ with $T_j\le n$, allowing $i=j$.

### [Sum of Four Squares · 3355](https://cses.fi/problemset/task/3355/)

**Construct four nonnegative squares summing to $n$, including $n=0$.** Store one pair $(a,b)$ for every reachable sum $s=a^2+b^2\le M$, where $M$ is the largest query. Scan complementary sums for a match, keeping $(0,0)$ valid. The pair table costs $O(M)$ time and space, and the scans cost $O(\sum n + t)$ for $t$ queries.

$$
\text{Return }(\operatorname{pair}[s],\operatorname{pair}[n-s])
\quad\text{for any }0\le s\le n\text{ with both entries present.}
$$

## Counting and permutations

### [Josephus Queries · 2164](https://cses.fi/problemset/task/2164/)

**In a circle labeled $1,\ldots,n$, remove every second child. Who leaves $k$-th?** The first $h=\lceil n/2\rceil$ victims are the evens, followed by 1 if $n$ is odd. Renumber the survivors from 1 in traversal order, starting at original label 1 for even $n$ or 3 for odd $n$. Each recursive call halves the circle.

$$
J(n,k)=
\begin{cases}
2k&2k\le n\\
1&2k=n+1\\
2J(\lfloor n/2\rfloor,k-h)-1+2(n\bmod2)&k>h .
\end{cases}
$$

### [Creating Strings II · 1715](https://cses.fi/problemset/task/1715/)

**Count distinct rearrangements of a string of length $n$.** Temporarily label every copy of every letter to get $n!$ orders. Permuting the $f_c$ labels of a single letter leaves the visible string unchanged, independently for each letter.

$$
\text{answer}=n!\prod_c(f_c!)^{-1}\pmod P .
$$

### [Distributing Apples · 1716](https://cses.fi/problemset/task/1716/)

**Count ways to give $m$ identical apples to $n$ distinct children, allowing zero shares.** Place $n-1$ separators among the apples and read the gaps as shares. Adjacent separators give an empty share, so all choices of separator positions work.

$$
\text{answer}=C(m+n-1,n-1).
$$

### [Christmas Party · 1717](https://cses.fi/problemset/task/1717/)

**Count assignments of $n$ gifts where nobody gets their own.** Give person 1's gift to one of $n-1$ people. A direct exchange leaves a derangement on $n-2$ people, while deleting 1 from a longer cycle leaves a derangement on $n-1$ people.

$$
D_0=1,\qquad D_1=0,\qquad D_n=(n-1)(D_{n-1}+D_{n-2}).
$$

### [Permutation Order · 3397](https://cses.fi/problemset/task/3397/)

**Convert between a permutation of $1,\ldots,n$ and its one-based lexicographic rank $k$.** Each possible next value covers a block of $(n-i)!$ completions at position $i$. For ranking, $d_i$ counts smaller unused values. To reverse it, start with $r=k-1$, take index $d_i$ from the sorted unused list and erase that element.

$$
k=1+\sum_{i=1}^n d_i(n-i)!,\qquad
d_i=\lfloor r/(n-i)!\rfloor,\qquad r\gets r\bmod (n-i)! .
$$

Use zero-based list indices. $20!$ fits signed 64-bit.

### [Permutation Rounds · 3398](https://cses.fi/problemset/task/3398/)

**How many applications of a permutation first restore the original array?** A cycle of length $c$ returns after every multiple of $c$. Factor each cycle length and keep the largest exponent for each prime so the full LCM never needs to fit in an integer.

$$
\text{answer}=\operatorname{lcm}(c_1,\ldots,c_s)\bmod P
=\prod_p p^{\max_i v_p(c_i)}\bmod P.
$$

### [Bracket Sequences I · 2064](https://cses.fi/problemset/task/2064/)

**Count balanced strings of $n$ parentheses.** Odd $n$ gives zero. For $n=2m$, choose the $m$ opening positions, then subtract paths that hit balance $-1$. Flipping every bracket **after** the first such hit sends the final balance from 0 to $-2$, bijectively giving strings with $m-1$ openings.

$$
\text{answer}=C(2m,m)-C(2m,m-1)=\frac{C(2m,m)}{m+1}.
$$

### [Bracket Sequences II · 2187](https://cses.fi/problemset/task/2187/)

**Complete a fixed prefix to a balanced string of total length $n$.** Reject odd $n$, a prefix that ever dips below zero, or more than $n/2$ of either bracket. With $o$ openings already used and $r$ places left, exactly $u=n/2-o$ more openings are needed. The same [reflection](https://usaco.guide/problems/cses-2187-bracket-sequences-ii/solution) changes a bad suffix into an unrestricted one with $u-1$ openings.

$$
\text{answer}=C(r,u)-C(r,u-1).
$$

### [Counting Necklaces · 2209](https://cses.fi/problemset/task/2209/)

**Count colorings of $n$ beads with $m$ colors, identifying rotations only.** A shift by $s$ partitions positions into $\gcd(n,s)$ cycles, each forced to be monochromatic. Average fixed colorings by [Burnside's lemma](Combinatorics.md#symmetry), optionally grouping shifts by cycle length $d$.

$$
\text{answer}=\frac{1}{n}\sum_{s=0}^{n-1}m^{\gcd(n,s)}
=\frac{1}{n}\sum_{d\mid n}\varphi(d)m^{n/d}.
$$

### [Counting Grids · 2210](https://cses.fi/problemset/task/2210/)

**Count binary $n\times n$ grids up to rotation.** Each cell cycle takes one color. A half-turn pairs cells and a quarter-turn groups them by fours, with one fixed center for odd $n$. Average over the identity, one half-turn and two quarter-turns, forming $N=n^2$ in 64 bits.

$$
\text{answer}=\frac{2^N+2^{\lceil N/2\rceil}+2\cdot 2^{\lceil N/4\rceil}}{4}.
$$

## Powers and walks

### [Exponentiation II · 1712](https://cses.fi/problemset/task/1712/)

**Compute $a^{b^c}\bmod P$ with $0^0=1$.** For $P\nmid a$, Fermat reduces the inner power modulo $P-1$. For $P\mid a$, only an actual zero exponent gives 1, and that happens exactly when $b=0$ and $c>0$.

$$
\text{answer}=\begin{cases}
a^{(b^c\bmod(P-1))}\bmod P&P\nmid a\\
[\,b=0\text{ and }c>0\,]&P\mid a.
\end{cases}
$$

### [Fibonacci Numbers · 1722](https://cses.fi/problemset/task/1722/)

**Find $F_n$ for $n$ up to $10^{18}$, with $F_0=0,F_1=1$.** Recurse on $m=\lfloor n/2\rfloor$ to get $(a,b)=(F_m,F_{m+1})$, starting at $(0,1)$. The [addition identities](https://cp-algorithms.com/algebra/fibonacci-numbers.html#fast-doubling-method) give the next pair in constant time per bit. Normalize $2b-a$ modulo $P$.

$$
u=a(2b-a),\quad v=a^2+b^2,\qquad
(F_n,F_{n+1})=\begin{cases}(u,v)&n=2m\\(v,u+v)&n=2m+1.\end{cases}
$$

### [Throwing Dice · 1096](https://cses.fi/problemset/task/1096/)

**Count ordered sequences of die rolls with sum $n$, for huge $n$.** Conditioning on the last roll gives $f_s=\sum_{j=1}^6 f_{s-j}$, with $f_0=1$ and negative indices zero. Stack the six latest values newest first, so one step takes their sum and shifts the other five. Raise the transition to power $n$ by squaring.

$$
T_{1,j}=1\ (1\le j\le6),\qquad T_{i,i-1}=1\ (2\le i\le6),
\qquad f_n=(T^n)_{1,1}.
$$

All other entries are zero. Matrix indices here start at 1.

### [Graph Paths I · 1723](https://cses.fi/problemset/task/1723/)

**Count directed walks from 1 to $n$ using exactly $k$ edges.** Set $A_{ij}$ to the number of edges $i\to j$, including parallel edges. Split each walk at its unique vertex after the first block of steps, multiplying the counts of the two halves. Use binary exponentiation starting from the identity.

$$
(AB)_{ij}=\sum_v A_{iv}B_{vj},\qquad \text{answer}=(A^k)_{1,n}\bmod P.
$$

### [Graph Paths II · 1724](https://cses.fi/problemset/task/1724/)

**Find the cheapest directed walk from 1 to $n$ using exactly $k$ edges.** Store the cheapest edge for each ordered pair and infinity for missing edges. The [same split](https://cp-algorithms.com/graph/fixed_length_paths.html) adds costs and minimizes over the meeting vertex. Only the identity starts with free diagonal entries, since a free wait in the base matrix would allow fewer edges.

$$
(A\otimes B)_{ij}=\min_v(A_{iv}+B_{vj}),\qquad
\text{answer}=(A^{\otimes k})_{1,n}.
$$

Use 64-bit costs, skip infinite terms and return $-1$ for infinity.

## Probability

These four tasks require six decimals with ties to even. For an exact fraction $A/B$, compute $(q,r)=\operatorname{divmod}(10^6 A,B)$. Increment $q$ if $2r>B$ or if $2r=B$ and $q$ is odd, then place the decimal point six digits from the right. Use arbitrary-precision integers for large exact fractions.

### [Dice Probability · 1725](https://cses.fi/problemset/task/1725/)

**Find the probability that $n$ fair six-sided dice sum to a value in $[a,b]$.** To count outcomes $F(s)$ with sum at most $s$, subtract one from each roll and add a slack variable to reach $s-n$. If $j$ shifted rolls violate the upper bound 5, subtract six from each of them and count the remaining choices by stars and bars. Apply inclusion–exclusion with exact integers to avoid cancellation.

$$
F(s)=\sum_{j=0}^n(-1)^j C(n,j)C(s-6j,n),\qquad
\Pr(a\le S\le b)=\frac{F(b)-F(a-1)}{6^n}.
$$

For the DP, $p_0(0)=1$, other initial or out-of-range entries are zero, and $p_i(s)=\frac16\sum_{d=1}^6p_{i-1}(s-d)$. Sum $p_n(s)$ from $a$ through $b$.

### [Moving Robots · 1726](https://cses.fi/problemset/task/1726/)

**Start one robot on each square of an $8\times8$ board. After $k$ independent random steps per robot, how many squares are empty in expectation?** Each robot chooses uniformly among its legal neighbors. Compute its distribution separately from each start $s$, with $p_0^s(v)=[v=s]$. For each target, multiply the independent miss probabilities and sum over targets by linearity.

$$
p_{t+1}^s(v)=\sum_{u\sim v}\frac{p_t^s(u)}{\deg(u)},\qquad
E=\sum_v\prod_s(1-p_k^s(v)).
$$

### [Candy Lottery · 1727](https://cses.fi/problemset/task/1727/)

**Find the expected maximum $X$ of $n$ independent uniform draws from $1,\ldots,k$.** Write the maximum as the number of thresholds it reaches. The event $X\le j$ requires every draw to be at most $j$, so its probability is $(j/k)^n$.

$$
E[X]=\sum_{j=0}^{k-1}\Pr(X>j)=k-\frac{\sum_{j=0}^{k-1}j^n}{k^n}.
$$

### [Inversion Probability · 1728](https://cses.fi/problemset/task/1728/)

**Find the expected inversion count for independent $x_i$ uniform on $1,\ldots,r_i$.** For each $i<j$, set $a=r_i,b=r_j$ and fix $x_j=y$. There are $a-y$ strictly larger left values for $1\le y\le t=\min(b,a-1)$. Sum the pair probabilities by linearity, even for pairs sharing an index.

$$
E=\sum_{i<j}\frac{ta-t(t+1)/2}{ab}.
$$

For exact rounding, use $B=\operatorname{lcm}(1,\ldots,\max_i r_i)^2$ as a common denominator. Multiply each numerator by $B/(ab)$ before adding.

## Games

Players alternate and the last move wins. A true condition below means the first player wins. $\oplus$ denotes bitwise XOR, and $\operatorname{mex}$ is the smallest missing nonnegative integer.

### [Nim Game I · 1730](https://cses.fi/problemset/task/1730/)

**Remove any positive number from one heap.** Every move changes exactly one heap, so it breaks a zero XOR. If the XOR $X$ is nonzero, choose a heap $a_i$ containing its highest set bit. Reducing that heap to $a_i\oplus X$ restores zero.

$$
X=\bigoplus_i a_i,\qquad \text{first wins iff }X\ne0.
$$

### [Nim Game II · 1098](https://cses.fi/problemset/task/1098/)

**Remove one, two or three sticks from one heap.** A single heap can reach its three preceding sizes when available, so its Grundy values repeat $0,1,2,3$. Independent heaps combine by XOR. For moves $1$ through $m$, replace 4 by $m+1$.

$$
\text{first wins iff }\bigoplus_i(a_i\bmod4)\ne0.
$$

### [Stair Game · 1099](https://cses.fi/problemset/task/1099/)

**Move any positive number of balls from stair $i>1$ to stair $i-1$.** With stairs numbered from 1, each move changes exactly one even stair, breaking a zero XOR. From a nonzero XOR, the winning Nim reduction on an even stair is always legal because the removed balls move onto an odd stair.

$$
\text{first wins iff }a_2\oplus a_4\oplus a_6\oplus\cdots\ne0.
$$

### [Another Game · 2208](https://cses.fi/problemset/task/2208/)

**Remove one coin from each heap in a nonempty subset of nonempty heaps.** From an all-even position, every move creates an odd heap. Otherwise selecting exactly the odd heaps restores the all-even position, which includes the terminal state.

$$
\text{first wins iff }\exists i\text{ with }a_i\bmod2=1.
$$

### [Grundy's Game · 2207](https://cses.fi/problemset/task/2207/)

**Start with a single heap of $n$ coins and split a heap into two unequal positive parts per move.** Each split creates independent games, so XOR their values before taking the mex over legal splits. The first player wins iff $g(n)\ne0$. Compute through [1222](https://oeis.org/A036685), then return a first-player win for $1222<n\le10^6$ using the [verified CSES bound](https://oj.thptchuyenhatinh.edu.vn/problem/cses_2207/editorial).

$$
g(1)=g(2)=0,\qquad g(n)=\operatorname{mex}\{g(i)\oplus g(n-i):1\le i<n-i\}.
$$

## Quick lookups

These six tasks use a standard operation or a longer algorithm. The links point to the problem statements and the closest codebook helpers.

- **[Exponentiation · 1095](https://cses.fi/problemset/task/1095/).** Compute $a^b\bmod P$ by [binary powering](Mint.cpp). Square the base per bit and multiply the accumulator on set bits. Start at 1, including $0^0=1$.
- **[Counting Divisors · 1713](https://cses.fi/problemset/task/1713/).** Count divisors for many bounded integers. For $x=\prod p_i^{a_i}$, choose each exponent from 0 to $a_i$ to get $\tau(x)=\prod_i(a_i+1)$. For all $x\le M$, increment every multiple of each $d$ once.
- **[Next Prime · 3396](https://cses.fi/problemset/task/3396/).** Find the first prime strictly greater than $n$. Test 2 if $n=1$, then use [Miller–Rabin](MillerRabin.cpp) on odd candidates starting at the first odd integer above $n$.
- **[Binomial Coefficients · 1079](https://cses.fi/problemset/task/1079/).** Answer many choices modulo $P$. Precompute [factorials and inverse factorials](Combinations.cpp) for $C(n,k)=n!(k!)^{-1}((n-k)!)^{-1}$.
- **[System of Linear Equations · 3154](https://cses.fi/problemset/task/3154/).** Solve $Ax=b$ over the field modulo $P$. Scale each nonzero pivot to 1 using its [inverse](Mint.cpp) and eliminate that column from all other rows. A zero coefficient row with a nonzero right side means no solution. Otherwise set free variables to zero and read the pivot variables from the last column.
- **[Stick Game · 1729](https://cses.fi/problemset/task/1729/).** With allowed removals $S$, report winning heap sizes. A position wins iff some move reaches a losing state, so $W(0)=0$ and $W(n)=\bigvee_{s\in S,\,s\le n}\neg W(n-s)$.
