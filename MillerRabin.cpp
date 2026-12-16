#ifndef ICPC_MillerRabin_CPP
#define ICPC_MillerRabin_CPP
#include <bits/stdc++.h>
using namespace std;
using u64 = uint64_t;

// Next Prime (3396). isPrime(n) for unsigned 64-bit n. O(log n) word operations, O(1) space.
// Witness bound from https://cp-algorithms.com/algebra/primality_tests.html
u64 mulmod(u64 a, u64 b, u64 mod) {
    return (__uint128_t)a * b % mod;
}

// Modular exponentiation
u64 modpow(u64 base, u64 exp, u64 mod) {
    u64 result = 1;
    base %= mod;
    while (exp) {
        if (exp & 1) result = mulmod(result, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

// Miller-Rabin Primality Test
bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) d >>= 1, ++s;

    for (u64 a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (a >= n) continue;
        u64 x = modpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

#endif
