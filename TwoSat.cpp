#include "Kosaraju.cpp"

// Giant Pizza (1684). two_sat(2, {{1,2}}) solves x0 OR !x1.
// O(variables + clauses) time and space. Requires increasing SCC order.
// False = 2*i, true = 2*i+1, negate with ^1. Force u with {u,u}.
optional<vector<char>> two_sat(int m, const vector<pair<int,int>>& clauses) {
    vector<vector<int>> g(2 * m);
    for (auto [u, v] : clauses) {
        g[u ^ 1].push_back(v);
        g[v ^ 1].push_back(u);
    }
    auto [cnt, comp] = kosaraju(g);
    vector<char> ans(m);
    for (int i = 0; i < 2 * m; i += 2) {
        if (comp[i] == comp[i ^ 1]) return nullopt;
        ans[i / 2] = comp[i] < comp[i ^ 1] ? '+' : '-';
    }
    return ans;
}
