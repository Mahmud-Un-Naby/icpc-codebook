// Path Queries II (2134). O(n) build and memory, O(log^2 n) path query.
// Store an edge at its deeper endpoint. In the final chain only, skip the LCA
// by querying [pos[u] + 1, pos[v] + 1). An empty maximum returns INT_MIN.
#include "SegTree.cpp"
#define enl '\n'
#define all(x) begin(x), end(x)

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

    [[maybe_unused]] auto lca = [&](int u, int v) -> int {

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

    [[maybe_unused]] auto kth_ancestor = [&](int u, int k) -> int {
        if (k < 0 || k > level[u]) return -1;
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
        int res = INT_MIN;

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
