# Number theory

See [CSES divisors and representations](CSESMath.md#divisors-and-representations) for short derivations, including the modular product of divisors and the triangular number test.

Let $n=\prod_i p_i^{a_i}$ with distinct prime factors and $n\ge 1$. Write $v_p(n)$ for the exponent of $p$ in $n$.

## From prime exponents

- **GCD and LCM** take the minimum and maximum exponent of each prime. For positive $a,b$, $\operatorname{lcm}(a,b)=a/\gcd(a,b)\cdot b$. Divide first, then widen before multiplying.
- **Number of positive divisors** is $\tau(n)=\prod_i(a_i+1)$.
- **Sum of positive divisors** is $\sigma(n)=\prod_i(1+p_i+\cdots+p_i^{a_i})$. For exact integers each factor is $(p_i^{a_i+1}-1)/(p_i-1)$. Modulo $m$, only divide when the denominator is invertible.
- **Product of positive divisors** is $n^{\tau(n)/2}$ when $\tau(n)$ is even. For a square, use $(\sqrt n)^{\tau(n)}$ with the exact integer root.
- **Euler's totient** counts $1\le k\le n$ coprime to $n$. Use $\varphi(n)=n\prod_{p\mid n}(1-1/p)$, equivalently subtract the current value divided by $p$ for each distinct prime. Also $\sum_{d\mid n}\varphi(d)=n$.

For $12=2^2\cdot3$, the six divisors sum to $28$ and $\varphi(12)=4$. See [sieve](Sieve.cpp) for many bounded inputs or [Pollard's rho](PollardRho.cpp) for large inputs.

## Congruences

- **Inverse and division**. For $m>1$, $a^{-1}\bmod m$ exists iff $\gcd(a,m)=1$. If $ax+my=1$, use $x\bmod m$. For prime $p$ and $p\nmid a$, use $a^{p-2}\bmod p$.
- **Exponent reduction**. When $\gcd(a,m)=1$, $a^{\varphi(m)}\equiv1\pmod m$. Reducing an exponent modulo $\varphi(m)$ can fail for nonunits.
- **Linear congruence**. For $ax\equiv b\pmod m$ set $g=\gcd(a,m)$. If $g\nmid b$ there is no solution. Otherwise divide all three terms by $g$ and solve modulo $m/g$. There are $g$ residues modulo $m$. Modulus one imposes no restriction.
- **Generalized CRT**. Merge $x\equiv a\pmod m$ and $x\equiv b\pmod n$ iff $\gcd(m,n)\mid b-a$. The result repeats modulo $\operatorname{lcm}(m,n)$. For instance $2\bmod6$ and $5\bmod9$ merge to $14\bmod18$. See [CRT](CRT.cpp).

## Counting by GCD

$\mu(1)=1$. A repeated prime factor gives $\mu(n)=0$. Otherwise $\mu(n)=(-1)^r$ for $r$ distinct primes.

- **Möbius inversion**. If $F(n)=\sum_{d\mid n}f(d)$, then $f(n)=\sum_{d\mid n}\mu(d)F(n/d)$. In particular $\sum_{d\mid n}\mu(d)=[n=1]$.
- **Coprime index pairs** in a positive array. Let $c_d$ count multiples of $d$. The answer is $\sum_d\mu(d)\binom{c_d}{2}$. For GCD exactly $g$, replace $c_d$ with $c_{gd}$.
- **Sum of pairwise GCDs** over unordered distinct indices is $\sum_d\varphi(d)\binom{c_d}{2}$. Each pair contributes the sum of totients over its common divisors.
- **Group equal quotients**. For $1\le l\le n$, set $q=\lfloor n/l\rfloor$ and $r=\lfloor n/q\rfloor$. All divisors in $[l,r]$ give the same quotient. Continue at $r+1$ for $O(\sqrt n)$ groups.

## Prime powers

- **Legendre**. For prime $p$, $v_p(n!)=\sum_{j\ge1}\lfloor n/p^j\rfloor$. Repeatedly divide $n$ by $p$ to avoid power overflow. For $\binom nk$ subtract the valuations of $k!$ and $(n-k)!$.
- **Trailing zeros in base** $b=\prod p^a>1$ equal $\min_{p^a\parallel b}\lfloor v_p(n!)/a\rfloor$. For example $10!$ has $2$ trailing zeros in base ten.
- **Lifting the exponent**. Take positive $x>y$ and $k\ge1$. For odd prime $p\mid x-y$ with $p\nmid xy$, $v_p(x^k-y^k)=v_p(x-y)+v_p(k)$. For odd $k$ and odd prime $p\mid x+y$ with $p\nmid xy$, the same rule holds with plus signs.
- **The case $p=2$**. If $x,y$ are odd, $v_2(x^k-y^k)=v_2(x-y)$ for odd $k$. For even $k$ use $v_2(x-y)+v_2(x+y)+v_2(k)-1$.
