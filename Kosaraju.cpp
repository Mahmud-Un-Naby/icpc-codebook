#ifndef ICPC_Kosaraju_CPP
#define ICPC_Kosaraju_CPP
#include <bits/stdc++.h>
using namespace std;

// Planets and Kingdoms (1683). auto [cnt, comp] = kosaraju(g);
// Component IDs increase along edges between SCCs. O(n+m) time and space.
pair<int, vector<int>> kosaraju(const vector<vector<int>>& g) {
    int n = g.size();
    vector<vector<int>> rg(n);
    for (int i = 0; i < n; i++)
        for (auto j : g[i]) rg[j].push_back(i);
    vector<int> ord, vis(n);

    auto dfs = [&](auto&& self, int i) {
        if (vis[i]) return;
        vis[i] = true;

        for (auto j : g[i]) {
            self(self, j);
        }

        ord.push_back(i);
    };

    for (int i = 0; i < n; i++) {
        dfs(dfs, i);
    }
    reverse(ord.begin(), ord.end());

    vector<int> comp(n, -1);

    auto dfs2 = [&](auto&& self, int i, int id) {
        if (~comp[i]) return;
        comp[i] = id;
        for (auto j : rg[i]) {
            self(self, j, id);
        }
    };

    int cid = 0;
    for (auto i : ord) {
        if (comp[i] < 0) {
            dfs2(dfs2, i, cid);
            cid++;
        }
    }
    return {cid, comp};
}

#endif
