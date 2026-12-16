#include <bits/stdc++.h>
using namespace std;

// Static array. MergeSortTree st(a); zero-based indices [l, r).
// st.query(l, r, lo, hi) counts lo <= a[i] <= hi. Use lo == hi for frequency.
// O(n log n) build and space, O(log^2 n) counts, O(log^3 n) kth.
template<class T>
struct MergeSortTree {
    int n;
    vector<vector<T>> t;

    explicit MergeSortTree(const vector<T>& a) : n(a.size()), t(2 * n) {
        for (int i = 0; i < n; i++) t[n + i] = {a[i]};
        for (int i = n - 1; i > 0; i--) {
            const auto &l = t[2 * i], &r = t[2 * i + 1];
            t[i].resize(l.size() + r.size());
            merge(l.begin(), l.end(), r.begin(), r.end(), t[i].begin());
        }
    }

    int count_less(int l, int r, T x) const {
        return count_prefix(l, r, x, false);
    }
    int count_leq(int l, int r, T x) const {
        return count_prefix(l, r, x, true);
    }
    int query(int l, int r, T lo, T hi) const {
        if (hi < lo) return 0;
        return count_leq(l, r, hi) - count_less(l, r, lo);
    }
    // One-based k. Binary search the sorted root, keeping duplicates.
    T kth(int l, int r, int k) const {
        assert(0 <= l && l < r && r <= n && 1 <= k && k <= r - l);
        int lo = 0, hi = n - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (count_leq(l, r, t[1][mid]) >= k) hi = mid;
            else lo = mid + 1;
        }
        return t[1][lo];
    }

private:
    int count_prefix(int l, int r, T x, bool inclusive) const {
        assert(0 <= l && l <= r && r <= n);
        auto count = [&](const vector<T>& v) {
            auto it = inclusive ? upper_bound(v.begin(), v.end(), x)
                                : lower_bound(v.begin(), v.end(), x);
            return int(it - v.begin());
        };
        int ans = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ans += count(t[l++]);
            if (r & 1) ans += count(t[--r]);
        }
        return ans;
    }
};
