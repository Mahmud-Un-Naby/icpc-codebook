# Combinatorics

See [CSES counting and permutations](CSESMath.md#counting-and-permutations) for worked formulas, including fixed bracket prefixes, permutation ranks and grid rotations.

Use $\binom nk=0$ for $k<0$, $n<0$ or $k>n$. Empty products and $0!$ equal one. [Combinations](Combinations.cpp) assumes a prime modulus greater than every factorial index.

## Choosing and arranging

- **Choose** $k$ of $n$ distinct objects in $\binom nk=n!/(k!(n-k)!)$ ways. For an ordered selection without replacement use $n!/(n-k)!$.
- **Repeated symbols** with multiplicities $a_i$ summing to $n$ have $n!/\prod_i a_i!$ arrangements.
- **Pascal** gives $\binom nk=\binom{n-1}k+\binom{n-1}{k-1}$ for $n\ge1$. Useful with composite moduli.
- **Hockey stick** gives $\sum_{i=r}^{n}\binom ir=\binom{n+1}{r+1}$ by grouping selections by their largest element.
- **Vandermonde** gives $\sum_i\binom ai\binom b{k-i}=\binom{a+b}k$. In particular $\sum_i\binom ni^2=\binom{2n}n$.
- **Weighted subsets**. $\sum_k\binom nk=2^n$ and $\sum_k k\binom nk=n2^{n-1}$ for $n\ge1$. The second sum counts a chosen subset with a marked member.

## Distributing identical items into $k\ge1$ labeled boxes

- **Stars and bars**. Nonnegative solutions to $x_1+\cdots+x_k=n$ number $\binom{n+k-1}{k-1}$. Positive solutions number $\binom{n-1}{k-1}$. For lower bounds $x_i\ge l_i$, first subtract $\sum l_i$ from $n$.
- **Upper bound** $0\le x_i\le b$. Subtract solutions violating one or more limits by inclusion–exclusion.

$$
\sum_{j=0}^{k}(-1)^j\binom kj\binom{n-j(b+1)+k-1}{k-1}
$$

For $n=5,k=3,b=2$ this gives $21-3\cdot6=3$, the permutations of $(1,2,2)$.

- **Inclusion–exclusion**. For forbidden events $A_1,\ldots,A_k$ in a finite universe $U$, count valid objects with $\sum_{S\subseteq [k]}(-1)^{|S|}|\bigcap_{i\in S} A_i|$. The empty intersection contributes $|U|$.
- **Onto functions** from $n$ labeled items to $k$ labeled boxes number $\sum_{j=0}^k(-1)^j\binom kj(k-j)^n$. Count the empty function with $0^0=1$.

## Recurrences and structures

- **Derangements** have no fixed point. $D_0=1,D_1=0$ and $D_n=(n-1)(D_{n-1}+D_{n-2})$ for $n\ge2$. For exactly $k$ fixed points choose them in $\binom nk$ ways and multiply by $D_{n-k}$.
- **Catalan**. Balanced strings with $n$ pairs of brackets and full parenthesizations of $n+1$ factors both number $C_n=\binom{2n}n-\binom{2n}{n+1}$. Equivalently $C_0=1$ and $C_{n+1}=\sum_{i=0}^n C_iC_{n-i}$.
- **Stirling numbers of the second kind** partition $n$ labeled elements into $k$ nonempty unlabeled blocks. $S(n,k)=S(n-1,k-1)+kS(n-1,k)$. Labeling the blocks gives $k!S(n,k)$ onto functions.
- **Unsigned Stirling numbers of the first kind** count permutations of $n$ elements with $k$ cycles. $c(n,k)=c(n-1,k-1)+(n-1)c(n-1,k)$. Both Stirling tables start with entry $(0,0)=1$ and zeros for $k<0$, $k>n$ or $k=0<n$.
- **Cayley**. There are $n^{n-2}$ labeled trees for $n\ge2$. For fixed positive degrees $d_i$ summing to $2n-2$, count Prüfer sequences with multiplicities $d_i-1$ to get $(n-2)!/\prod_i(d_i-1)!$.

## Symmetry

**Burnside** counts orbits of a finite group $G$ acting on a finite set. Average the numbers of objects fixed by each transformation.

$$
\#\text{orbits}=\frac{1}{|G|}\sum_{g\in G}|\operatorname{Fix}(g)|
$$

For $n\ge1$ beads and $q$ colors up to rotation, a shift by $i$ leaves $q^{\gcd(n,i)}$ colorings fixed. Thus the count is $\frac1n\sum_{d\mid n}\varphi(d)q^{n/d}$. Four beads and two colors give $(16+2+4+2)/4=6$ necklaces. Include reflections only if the problem identifies mirror images. Check invertibility before dividing modulo a number.
