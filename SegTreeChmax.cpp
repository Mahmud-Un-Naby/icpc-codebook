#include <bits/stdc++.h>
using namespace std;

// Preli variant. SegTree st(n); st.update(i, v); st.get_max(L, R);
// Initially zero. update keeps max(old, v). [L,R), O(log n) time, O(n) space.
struct SegTree {
    int sz;
    vector<int> t;

    SegTree(int n) {
        sz = 1;
        while (sz < n) {
            sz += sz;
        }
        t.resize(2 * sz);
    }

    void update(int i, int v, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] = max(t[x], v);
            return;
        }
        int m = (lx + rx) / 2;
        if (i < m) update(i, v, 2 * x + 1, lx, m);
        else update(i, v, 2 * x + 2, m, rx);
        t[x] = max(t[2 * x + 1], t[2 * x + 2]);
    }
    void update(int i, int v) {
        update(i, v, 0, 0, sz);
    }

    int get_max(int L, int R, int x, int lx, int rx) {
        if (R <= lx or rx <= L) return 0;
        if (L <= lx and rx <= R) return t[x];
        int m = (lx + rx) / 2;
        auto s1 = get_max(L, R, 2 * x + 1, lx, m);
        auto s2 = get_max(L, R, 2 * x + 2, m, rx);
        return max(s1, s2);
    }
    int get_max(int L, int R) {
        return get_max(L, R, 0, 0, sz);
    }
};
