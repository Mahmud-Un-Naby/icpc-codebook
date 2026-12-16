//https://cses.fi/problemset/result/18500332/

//task: print the maximum a[i] or the path(u, v) with update

#include<bits/stdc++.h>
#define enl '\n'
#define all(x) begin(x), end(x)
using namespace std;
using i64 = long long;
using i128 = __int128;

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
        int res = 0;
        for (L += sz, R += sz; L < R; L >>= 1, R >>= 1) {
            if (L & 1) res = std::max(res, t[L++]);
            if (R & 1) res = std::max(res, t[--R]);
        }
        return res;
    }
};

void work() {
    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (auto&& i : a) cin >> i;

    vector<vector<int>> t(n);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;

        t[u].push_back(v);
        t[v].push_back(u);
    }

    vector<int> heavy(n, -1), sub(n, 1), level(n), parent(n);

    auto dfs1 = [&](auto&& self, int i) -> void {
        int mx = 0;
        
        for (auto j : t[i]) {
            if (j == parent[i]) continue;

            level[j] = level[i] + 1;
            parent[j] = i;

            self(self, j);

            sub[i] += sub[j];

            if (sub[j] > mx) {
                mx = sub[j];
                heavy[i] = j;
            }
        }
    };

    dfs1(dfs1, 0);

    vector<int> head(n), pos(n), ord(n);
    int tame = 0;

    auto dfs2 = [&](auto&& self, int u, int h) -> void {
        pos[u] = tame++;
        ord[pos[u]] = u;
        head[u] = h;
        
        if (heavy[u] != -1) {
            self(self, heavy[u], h);
        }

        for (auto v : t[u]) {
            if (v == parent[u] or v == heavy[u]) {
                continue;
            }

            self(self, v, v);
        }
    };

    dfs2(dfs2, 0, 0);

    auto lca = [&](int u, int v) -> int {

        while (head[u] != head[v]) {
            if (level[head[u]] < level[head[v]]) {
                swap(u, v);
            }

            u = parent[head[u]];
        }

        if (level[u] > level[v]) {
            swap(u, v);
        }

        return u;
    };

    auto kth_ancestor = [&](int u, int k) -> int {
        while (true) {
            int h = head[u];
            int len = level[u] - level[h];

            if (k <= len) {
                return ord[pos[u] - k];
            }

            k -= len + 1;
            u = parent[h];
        }
    };

    vector<int> b(n);
    for (int i = 0; i < n; i++) {
        b[pos[i]] = a[i];
    }

    SegTree st(b);

    auto query = [&](int u, int v) -> int {
        int res = 0;

        while (head[u] != head[v]) {
            if (level[head[u]] < level[head[v]]) {
                swap(u, v);
            }

            res = max(res, st.query(pos[head[u]], pos[u] + 1));
            u = parent[head[u]];
        }

        if (level[u] > level[v]) {
            swap(u, v);
        }

        res = max(res, st.query(pos[u], pos[v] + 1));

        return res;
    };


    while (m--) {
        int op;
        cin >> op;

        if (op == 1) {
            int s, x;
            cin >> s >> x;
            s--;

            st.update(pos[s], x);
        }
        else {
            int u, v;
            cin >> u >> v;
            u--, v--;

            cout << query(u, v) << ' ';
        }
    }

    cout << enl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;

    while (t--) {
        work();
    }
}