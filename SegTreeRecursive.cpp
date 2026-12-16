#include <bits/stdc++.h>
using namespace std;

// Dynamic Range Sum Queries (1648). SegTree st(a); st.update(i, v); st.sum(l, r);
// Assignment and sum on [l,r). O(n log n) build, O(log n) operations, O(n) space.
struct SegTree {
    vector <long long> values;
    int size;

    SegTree(vector <int> const &a) {
        size = 1;
        int n = a.size();
        while(size < n) size *= 2;
        values.resize(2 * size);
        for(int i = 0; i < n; i++) {
            update(i, a[i]);
        }
    }

    void update(int i, int v, int x, int lx, int rx) {
        if(rx - lx == 1) {
            values[x] = v;
            return;
        }
        int m = (lx + rx) / 2;
        if(i < m)
            update(i, v, 2 * x + 1, lx, m);
        else
            update(i, v, 2 * x + 2, m, rx);
        values[x] = values[2 * x + 1] + values[2 * x + 2];
    }

    void update(int i, int v) {
        update(i, v, 0, 0, size);
    }

    long long sum(int l, int r, int x, int lx, int rx) {
        if(l >= rx or lx >= r) return 0;
        if(l <= lx and rx <= r) return values[x];
        int m = (lx + rx) / 2;
        auto s1 = sum(l, r, 2 * x + 1, lx, m);
        auto s2 = sum(l, r, 2 * x + 2, m, rx);
        return s1 + s2;
    }

    long long sum(int l, int r) {
        return sum(l, r, 0, 0, size);
    }
};
