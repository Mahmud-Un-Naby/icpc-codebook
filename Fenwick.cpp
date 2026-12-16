#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Forest Queries II (1739). Zero-based, INCLUSIVE. BIT f(n); f.add(i,1);
// Count earlier ranks > i with f.sum(n-1) - f.sum(i) before inserting i.
// O(log n) per operation, O(n) space. 2D costs O(log n log m), O(nm).
struct BIT {
    int n;
    vector<i64> val;
    BIT(int n) : n(n), val(n + 1) {}
    void add(int i, i64 v) {
        for (++i; i <= n; i += i & -i) val[i] += v;
    }
    i64 sum(int i) {
        i64 res = 0;
        for (++i; i > 0; i -= i & -i) res += val[i];
        return res;
    }
    i64 sum(int l, int r) { return sum(r) - sum(l - 1); }
    // Nonnegative counts. One-based k >= 1. Return zero-based index or n.
    int kth(i64 k) {
        int pos = 0;
        for (int b = 1 << 30; b > 0; b >>= 1) {
            if (pos + b <= n && val[pos + b] < k) {
                pos += b;
                k -= val[pos];
            }
        }
        return pos;
    }
};

struct BIT_2D {
    const int n, m;
    vector<vector<i64>> val;
    BIT_2D(int n, int m) : n(n), m(m), val(n + 1, vector<i64>(m + 1)) {}

    void add(int r, int c, int v) {
        r++, c++;
        for ( ; r <= n; r += r & -r) {
            for (int i = c; i <= m; i += i & -i) {
                val[r][i] += v;
            }
        }
    }

    i64 sum(int r, int c) {
        r++, c++;
        i64 res = 0;
        for ( ; r > 0; r -= r & -r) {
            for (int i = c; i > 0; i -= i & -i) {
                res += val[r][i];
            }
        }
        return res;
    }

    i64 sum(int r1, int c1, int r2, int c2) {
        r1--, c1--;
        return sum(r1, c1) + sum(r2, c2) - sum(r1, c2) - sum(r2, c1);
    }
};
