#include <bits/stdc++.h>
using namespace std;

// Static Range Minimum Queries (1647). SparseTable<int> st(a); st.fastQuery(L, R);
// Inclusive [L, R]. Overlap requires an idempotent merge (min/max/gcd).
// O(n log n) build and space, O(1) query.
template <typename T>
struct SparseTable {
    vector<vector<T>> table;

    int my_log(int n) {
        return 31 - __builtin_clz(n);
    }

    T merge(T a, T b) {
        return min(a, b); // Modify this if using for other purposes like max or GCD
    }

    SparseTable(vector<T> const &a) {
        if (a.empty())
            return;

        int n = a.size();
        int Log = my_log(n);

        table.assign(Log + 1, vector<T>(n));

        for (int i = 0; i < n; i++) {
            table[0][i] = a[i];
        }

        for (int i = 1; i <= Log; i++) {
            for (int j = 0; j + (1 << i) <= n; j++) {
                table[i][j] = merge(table[i - 1][j], table[i - 1][j + (1 << (i - 1))]);
            }
        }
    }

    T fastQuery(int L, int R) {
        assert(0 <= L && L <= R && R < (int)table[0].size());
        int j = my_log(R - L + 1);
        return merge(table[j][L], table[j][R - (1 << j) + 1]);
    }
};
