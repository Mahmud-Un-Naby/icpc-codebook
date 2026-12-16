#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// crt(m1,m2,a,b) returns the least x >= 0 with x = a mod m1, x = b mod m2,
// or -1. Positive moduli, lcm fits i64. O(log min(m1,m2)) time and stack.
i64 extgcd(i64 a, i64 b, i64 &x, i64 &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    i64 x1, y1;
    i64 g = extgcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}

i64 crt(i64 m1, i64 m2, i64 a, i64 b) {
    assert(m1 > 0 && m2 > 0);
    a %= m1;
    b %= m2;
    if (a < 0) a += m1;
    if (b < 0) b += m2;
    i64 x, y, g = extgcd(m1, m2, x, y);
    if ((b - a) % g) return -1;
    i64 m = m2 / g;
    assert(m1 <= LLONG_MAX / m);
    i64 k = (__int128)x * ((b - a) / g) % m;
    if (k < 0) k += m;
    return a + m1 * k;
}
