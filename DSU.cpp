#include <bits/stdc++.h>
using namespace std;

// Road Construction (1676). DSU d(n); components -= d.unite(u, v);
// size(u), max(). O(n) space, amortized O(alpha(n)) per operation.
struct DSU {
    vector<int> par, sz;
    int mx;
    DSU(int n) : par(n), sz(n, 1), mx(n > 0) {
        iota(par.begin(), par.end(), 0);
    }
    int find(int a) {
        if (par[a] == a) return a;
        return par[a] = find(par[a]);
    }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;

        if (sz[a] < sz[b]) swap(a, b);
        par[b] = a;
        sz[a] += sz[b];

        mx = ::max(mx, sz[a]);

        return true;
    }
    int size(int a) { return sz[find(a)]; }
    int max() {
        return mx;
    }
};
