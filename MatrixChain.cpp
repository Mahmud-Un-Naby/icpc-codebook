#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Matrix i has dimensions d[i] x d[i+1]. matrix_chain({10,20,30}) costs 6000.
// O(n^3) time, O(n^2) memory. Assume positive dimensions and optimal costs fit i64.
pair<i64,string> matrix_chain(const vector<int>& d) {
    int n = (int)d.size()-1;
    if (n <= 0) return {0, ""};
    vector dp(n, vector<i64>(n));
    vector split(n, vector<int>(n));
    for (int len = 2; len <= n; len++) {
        for (int l = 0, r = len-1; r < n; l++, r++) {
            dp[l][r] = LLONG_MAX;
            split[l][r] = l;
            for (int k = l; k < r; k++) {
                __int128 cost = (__int128)d[l]*d[k+1]*d[r+1] + dp[l][k] + dp[k+1][r];
                if (cost <= dp[l][r]) dp[l][r] = cost, split[l][r] = k;
            }
        }
    }
    auto order = [&](auto&& self, int l, int r) -> string {
        if (l == r) return "A" + to_string(l);
        int k = split[l][r];
        return "(" + self(self,l,k) + "*" + self(self,k+1,r) + ")";
    };
    return {dp[0][n-1], order(order,0,n-1)};
}
