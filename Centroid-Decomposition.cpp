#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Fixed-Length Paths I (2080). count_paths(t, k) counts unordered pairs of
// distinct vertices k edges apart in an unweighted tree. O(n log n) time, O(n) space.
i64 count_paths(const vector<vector<int>>& t, int k) {
    int n = t.size();
    if (!n || k <= 0) return 0;
    vector<int> cr(n), sz(n);

    auto fill_size = [&](auto&& self, int i, int par = -1) -> void {
        sz[i] = 1;

        for (auto j : t[i]) {
            if (j == par) continue;
            if (cr[j]) continue;

            self(self, j, i);
            sz[i] += sz[j];
        }
    };

    auto get_c = [&](auto&& self, int i, int par, int lim) -> int {
        for (auto j : t[i]) {
            if (j == par) continue;
            if (cr[j]) continue;

            if (sz[j] > lim)
                return self(self, j, i, lim);
        }
        return i;
    };

    i64 ans = 0;

    auto cd = [&](auto&& self, int root) -> void {
        fill_size(fill_size, root);
        int nc = get_c(get_c, root, -1, sz[root] / 2);

        cr[nc] = true;

        vector<int> cnt(sz[root]), aux;
        cnt[0] = 1;

        auto dfs = [&](auto&& celf, int u, int par, int cur) -> void {
            if (cur > k) return;
            aux.push_back(cur);

            for (auto v : t[u]) {
                if (v == par) continue;
                if (cr[v]) continue;
                celf(celf, v, u, cur + 1);
            }
        };

        for (auto j : t[nc]) {
            if (cr[j]) continue;
            aux.clear();

            dfs(dfs, j, -1, 1);

            // Count across different child subtrees before inserting these depths.
            for (auto d : aux) {
                if (0 <= k - d and k - d < sz[root]) {
                    ans += cnt[k - d];
                }
            }
            for (auto d : aux) {
                cnt[d]++;
            }
        }

        for (auto j : t[nc]) {
            if (cr[j]) continue;
            self(self, j);
        }
    };

    cd(cd, 0);
    return ans;
}
