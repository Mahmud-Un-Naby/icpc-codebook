#include<bits/stdc++.h>
#define enl '\n'
#define all(x) begin(x), end(x)
using namespace std;
using i64 = long long;
using i128 = __int128;

// incomplete

void work() {
    int n;
    cin >> n;

    vector<vector<pair<int, int>>> t(n);
    
    for (int i = 0; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;

        t[u].emplace_back(v, w);
        t[v].emplace_back(u, w);
    }

    vector<int> sub(n), removed(n), cd_parent(n);

    auto calc_size = [&](auto&& self, int i, int par) -> void {
        sub[i] = 1;

        for (auto [j, w] : t[i]) {
            if (j == par) continue;
            if (removed[j]) continue;

            self(self, j, i);
            sub[i] += sub[j];
        }
    };

    auto get_centroid = [&](auto&& self, int i, int par, int lim) -> int {
        for (auto [j, w] : t[i]) {
            if (j == par) continue;
            if (removed[j]) continue;

            if (sub[j] > lim) {
                return self(self, j, i, lim);
            }
        }

        return i;
    };

    auto decompose = [&](auto&& self, int entry, int par) -> int {
        calc_size(calc_size, entry, -1);
        int c = get_centroid(get_centroid, entry, -1, sub[entry] / 2);

        removed[c] = true;
        cd_parent[c] = par;

        for (auto [j, w] : t[c]) {
            if (j == par) continue;
            if (removed[j]) continue;

            self(self, j, c);
        }

        return c;
    };

    int root = decompose(decompose, 0, -1);

    int q;
    cin >> q;

    while (q--) {
        char op;
        cin >> op;

        if (op == 'A') {
            
        }
        else {
            int v;
            cin >> v;
            v--;

        }
    }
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