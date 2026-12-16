#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Range Updates and Sums (1735). SegTree st(n); st.set(l,r,v); st.add(l,r,d);
// st.calc(l,r) returns the sum on [l,r). O(log n) per operation, O(n) space.
// Set discards old tags. Later adds fold into the set, even if it is zero.
struct Item {
    i64 sum, add_lazy, set_lazy;
    bool has_set = false;
    Item(int x = 0) : sum(x), add_lazy(0), set_lazy(0) { }
};

struct SegTree {
    int sz;
    vector<Item> val;
    SegTree(int n) {
        sz = 1;
        while (sz < n) sz <<= 1;
        val.resize(2 * sz);
    }
    void apply_set(int x, int lx, int rx, i64 v) {
        val[x].add_lazy = 0;
        val[x].has_set = true;
        val[x].set_lazy = v;
        val[x].sum = (rx - lx) * v;
    }
    void apply_add(int x, int lx, int rx, i64 v) {
        if (val[x].has_set)
            val[x].set_lazy += v;
        else
            val[x].add_lazy += v;
        val[x].sum += (rx - lx) * v;
    }
    void push(int x, int lx, int rx) {
        if (rx - lx == 1) return;
        int m = (lx + rx) / 2;
        if (val[x].has_set) {
            apply_set(2 * x + 1, lx, m, val[x].set_lazy);
            apply_set(2 * x + 2, m, rx, val[x].set_lazy);
            val[x].has_set = false;
        }
        if (val[x].add_lazy) {
            apply_add(2 * x + 1, lx, m, val[x].add_lazy);
            apply_add(2 * x + 2, m, rx, val[x].add_lazy);
            val[x].add_lazy = 0;
        }
    }
    void pull(int x) {
        val[x].sum = val[2 * x + 1].sum + val[2 * x + 2].sum;
    }
    void add(int L, int R, i64 v, int x, int lx, int rx) {
        if (R <= lx or rx <= L) return;
        if (L <= lx and rx <= R) {
            apply_add(x, lx, rx, v);
            return;
        }
        push(x, lx, rx);
        int m = (lx + rx) / 2;
        add(L, R, v, 2 * x + 1, lx, m);
        add(L, R, v, 2 * x + 2, m, rx);
        pull(x);
    }
    void add(int L, int R, i64 v) {
        add(L, R, v, 0, 0, sz);
    }
    void set(int L, int R, i64 v, int x, int lx, int rx) {
        if (R <= lx or rx <= L) return;
        if (L <= lx and rx <= R) {
            apply_set(x, lx, rx, v);
            return;
        }
        push(x, lx, rx);
        int m = (lx + rx) / 2;
        set(L, R, v, 2 * x + 1, lx, m);
        set(L, R, v, 2 * x + 2, m, rx);
        pull(x);
    }
    void set(int L, int R, i64 v) {
        set(L, R, v, 0, 0, sz);
    }
    i64 calc(int L, int R, int x, int lx, int rx) {
        if (R <= lx or rx <= L) return 0;
        if (L <= lx and rx <= R) return val[x].sum;
        push(x, lx, rx);
        int m = (lx + rx) / 2;
        auto s1 = calc(L, R, 2 * x + 1, lx, m);
        auto s2 = calc(L, R, 2 * x + 2, m, rx);
        return s1 + s2;
    }
    i64 calc(int L, int R) {
        return calc(L, R, 0, 0, sz);
    }
};
