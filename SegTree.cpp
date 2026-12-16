#ifndef ICPC_SegTree_CPP
#define ICPC_SegTree_CPP
#include <bits/stdc++.h>
using namespace std;

// Path Queries II (2134). SegTree st(a); st.update(i, v); st.query(L, R);
// Assign then query max on [L,R). O(n) build/space, O(log n) per operation.
struct SegTree {
    int sz;
    vector<int> t;

    SegTree(int n) {
        sz = 1;
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, 0);
    }

    SegTree(vector<int> const& a) : SegTree(a.size()) {
        for (int i = 0; i < (int)a.size(); i++) t[sz + i] = a[i];
        for (int x = sz - 1; x >= 1; x--) t[x] = std::max(t[2 * x], t[2 * x + 1]);
    }

    void update(int i, int v) {
        int x = sz + i;
        t[x] = v;
        for (x >>= 1; x >= 1; x >>= 1) t[x] = std::max(t[2 * x], t[2 * x + 1]);
    }

    int query(int L, int R) {
        int res = INT_MIN;
        for (L += sz, R += sz; L < R; L >>= 1, R >>= 1) {
            if (L & 1) res = std::max(res, t[L++]);
            if (R & 1) res = std::max(res, t[--R]);
        }
        return res;
    }
};

#endif
