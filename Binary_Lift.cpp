#include <bits/stdc++.h>
using namespace std;

// Distance Queries (1135). Binary_Lift b(tree); b.distance(u, v); b.kth_Ancestor(u, k);
// Root 0, up[v][k], returns -2 above root so printing answer+1 gives -1.
// O(n log n) build/space, O(log n) queries.
struct Binary_Lift {
    int n, Log;
    vector <vector <int>> up;
    vector <int> level;

    void build(int i, const vector <vector <int>> &tree) {
        for(auto j : tree[i]) {
            if(j != up[i][0]) {
                up[j][0] = i;
                level[j] = level[i] + 1;
                for(int k = 0; (1 << (k + 1)) <= level[j]; k++) {
                    up[j][k + 1] = up[up[j][k]][k];
                }
                build(j, tree);
            }
        }
    }

    Binary_Lift(const vector <vector <int>> &tree) {
        n = tree.size();
        Log = 63 - __builtin_clzll(n);
        level.resize(n);
        up.assign(n, vector <int>(Log + 1));
        build(0, tree);
    }

    int kth_Ancestor(int x, int k) {
        if(k > level[x]) return -2;

        for(int i = 0; i <= Log; i++) {
            if(k >> i & 1) {
                x = up[x][i];
            }
        }

        return x;
    }

    int lca(int a, int b) {
        int dif = level[a] - level[b];
        if(dif < 0)
            swap(a, b), dif *= -1;

        a = kth_Ancestor(a, dif);
        if(a == b)
            return a;

        for(int i = Log; i >= 0; i--) {
            if(up[a][i] != up[b][i]) {
                a = up[a][i];
                b = up[b][i];
            }
        }

        return up[a][0];
    }

    int distance(int a, int b) {
        int x = lca(a, b);
        return level[a] + level[b] - 2 * level[x];
    }
};
