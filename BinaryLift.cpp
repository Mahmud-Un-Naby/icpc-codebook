#include <bits/stdc++.h>
using namespace std;

// Counting Paths (1136). BinaryLift b(tree); b.lca(u, v); b.kth_ancestor(u, k);
// Root 0, up[k][v], -1 above root. O(n log n) build/space, O(log n) queries.
struct BinaryLift {
    int n, logn;
    vector<int> level;
    vector<vector<int>> up;

    BinaryLift(vector<vector<int>> const& tree) : n(tree.size()) {
        level.resize(n);
        logn = 32 - __builtin_clz(n);
        up.resize(logn, vector<int>(n));
        up[0][0] = -1;
        build(tree, 0);
    }
    void build(vector<vector<int>> const& tree, int i) {
        for (auto j : tree[i]) {
            if (j == parent(i)) continue;
            up[0][j] = i;
            level[j] = level[i] + 1;
            for (int k = 1; (1 << k) <= level[j]; k++) {
                up[k][j] = up[k - 1][up[k - 1][j]];
            }
            build(tree, j);
        }
    }
    int kth_ancestor(int a, int k) {
        if (k > level[a]) return -1;
        for (int i = 0; i < logn; i++) {
            if (k >> i & 1)
                a = up[i][a];
        }
        return a;
    }
    int lca(int a, int b) {
        if (level[a] < level[b])
            swap(a, b);
        a = kth_ancestor(a, level[a] - level[b]);
        if (a == b) return a;
        for (int i = logn - 1; i >= 0; i--) {
            if (up[i][a] != up[i][b])
                a = up[i][a], b = up[i][b];
        }
        return parent(a);
    }
    int distance(int a, int b) {
        return level[a] + level[b] - 2 * level[lca(a, b)];
    }
    int parent(int a) {
        return up[0][a];
    }
};
