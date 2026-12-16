#include <bits/stdc++.h>
using namespace std;

// XorBasis b; b.insert(x); b.contains(y); b.maximum(); O(64) time and space.
// The number of distinct subset XORs is 2^rank. Avoid shifting a u64 by 64.
struct XorBasis {
    using u64 = uint64_t;
    u64 basis[64]{};
    int rank = 0;

    u64 reduce(u64 x) const {
        for (int i = 63; i >= 0; i--) x = min(x, x ^ basis[i]);
        return x;
    }
    bool contains(u64 x) const { return reduce(x) == 0; }
    bool insert(u64 x) {
        x = reduce(x);
        if (!x) return false;
        basis[63 - __builtin_clzll(x)] = x;
        rank++;
        return true;
    }
    u64 maximum(u64 x = 0) const {
        for (int i = 63; i >= 0; i--) x = max(x, x ^ basis[i]);
        return x;
    }
};
