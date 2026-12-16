#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// auto [cost,col] = hungarian(a); row i gets column col[i]. Complete n by m,
// n <= m. Transpose if needed. O(n*n*m) time, O(n+m) extra memory.
// Keep reduced costs, potentials and total well inside +/- 2^62.
pair<i64, vector<int>> hungarian(const vector<vector<i64>>& a) {
    if (a.empty()) return {0,{}};
    int n = a.size(), m = a[0].size();
    assert(n <= m);
    const i64 inf = 1LL << 62;
    vector<i64> u(n+1), v(m+1);
    vector<int> row(m+1), prev(m+1), col(n);
    for (int i = 1; i <= n; i++) {
        row[0] = i;
        vector<i64> slack(m+1, inf);
        vector<int> used(m+1);
        int j = 0;
        do {
            used[j] = true;
            int r = row[j], nxt = 0;
            i64 delta = inf;
            for (int k = 1; k <= m; k++) if (!used[k]) {
                i64 d = a[r-1][k-1] - u[r] - v[k];
                if (d < slack[k]) slack[k] = d, prev[k] = j;
                if (slack[k] < delta) delta = slack[k], nxt = k;
            }
            for (int k = 0; k <= m; k++) {
                if (used[k]) u[row[k]] += delta, v[k] -= delta;
                else slack[k] -= delta;
            }
            j = nxt;
        } while (row[j]);
        while (j) {
            row[j] = row[prev[j]];
            j = prev[j];
        }
    }
    for (int j = 1; j <= m; j++)
        if (row[j]) col[row[j]-1] = j-1;
    return {-v[0], col};
}
