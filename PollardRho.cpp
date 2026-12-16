#include "MillerRabin.cpp"

// auto factors = factor(360); prime -> exponent. n >= 1.
// Pollard's rho for composite n. Expected about sqrt(smallest factor) steps
// per split, no deterministic time bound. O(log n) recursion depth.
u64 rho(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<u64> pick(1, n-1);
    while (true) {
        u64 c = pick(rng), x = pick(rng), y = x, d = 1;
        auto f = [&](u64 v) -> u64 { return ((__uint128_t)v*v + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = gcd(x > y ? x-y : y-x, n);
        }
        if (d != n) return d;
    }
}

map<u64,int> factor(u64 n) {
    assert(n >= 1);
    map<u64,int> ans;
    auto split = [&](auto&& self, u64 v) -> void {
        if (v == 1) return;
        if (isPrime(v)) {
            ans[v]++;
            return;
        }
        u64 d = rho(v);
        self(self,d);
        self(self,v/d);
    };
    split(split,n);
    return ans;
}
