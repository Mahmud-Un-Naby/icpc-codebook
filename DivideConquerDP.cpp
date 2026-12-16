#include <bits/stdc++.h>
using namespace std;

// Subarray Squares (2086). k nonempty groups. cost(i,m) is 1-based inclusive.
// new_dp[m] = min over i <= m of dp[i-1] + cost(i,m). Require nondecreasing
// leftmost minimizer in m for each layer. O(kn log n) with O(1) cost, O(n) space.
// For nonnegative input and i64 prefix p, call
// partition_dp(n,k,[&](int i,int m){ auto x=p[m]-p[i-1]; return x*x; });
template<class F>
long long partition_dp(int n, int k, F cost) {
    vector<long long> dp(n + 1, LLONG_MAX);
    dp[0] = 0;
    vector<long long> new_dp;

    auto dfs = [&](auto&& self, int L, int R, int optL, int optR) {
        if (L > R) return;
        int m = (L + R) >> 1;
        int optM = optL;

        for (int i = optL; i <= min(m, optR); i++) {
            if (dp[i - 1] == LLONG_MAX) continue;
            long long cand = dp[i - 1] + cost(i, m);
            if (cand < new_dp[m]) {
                new_dp[m] = cand;
                optM = i;
            }
        }

        self(self, L, m - 1, optL, optM);
        self(self, m + 1, R, optM, optR);
    };

    for (int i = 1; i <= k; i++) {
        new_dp.assign(n + 1, LLONG_MAX);
        dfs(dfs, i, n, i, n);
        swap(dp, new_dp);
    }
    return dp[n];
}
