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

// A. Sweep r from left to right. After b.insert(a[r], r), b.contains(l, x)
// tests subset XOR x on [l, r], inclusive. Group queries by r. O(64) space.
struct IndexedXorBasis {
    using u64 = uint64_t;
    u64 basis[64]{};
    int pos[64]; // earliest index used by each pivot, -1 for an empty slot

    IndexedXorBasis() { fill(begin(pos), end(pos), -1); }

    void insert(u64 x, int p) {
        while (x) {
            int i = 63 - __builtin_clzll(x);
            if (!basis[i]) {
                basis[i] = x;
                pos[i] = p;
                return;
            }
            // Keep the later pivot. The XOR still needs the earlier index p.
            if (p > pos[i]) {
                swap(p, pos[i]);
                swap(x, basis[i]);
            }
            x ^= basis[i];
        }
    }
    bool contains(int l, u64 x) const {
        while (x) {
            int i = 63 - __builtin_clzll(x);
            if (!basis[i] || pos[i] < l) return false;
            x ^= basis[i];
        }
        return true; // the empty subset gives zero
    }
    int rank(int l) const {
        int ans = 0;
        for (int p : pos) ans += p >= l;
        return ans;
    }
    u64 maximum(int l, u64 x = 0) const {
        for (int i = 63; i >= 0; i--)
            if (pos[i] >= l) x = max(x, x ^ basis[i]);
        return x;
    }
};

// B. Static array, arbitrary query order. RangeXorBasis b(a); b.contains(l, r, x);
// Zero-based [l, r]. O(64n) build and space, O(64) per query.
// At n = 200000 the prefixes take about 146 MiB. Use A alone to save memory.
struct RangeXorBasis {
    using u64 = uint64_t;
    vector<IndexedXorBasis> pref;

    template<class T>
    explicit RangeXorBasis(const vector<T>& a) : pref(a.size()) {
        for (int r = 0; r < (int)a.size(); r++) {
            if (r) pref[r] = pref[r - 1];
            pref[r].insert(a[r], r);
        }
    }
    bool contains(int l, int r, u64 x) const {
        return pref[r].contains(l, x);
    }
    int rank(int l, int r) const {
        return pref[r].rank(l);
    }
    u64 maximum(int l, int r, u64 x = 0) const {
        return pref[r].maximum(l, x);
    }
};
