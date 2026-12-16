#include <bits/stdc++.h>
using namespace std;

// auto [bridge,cut] = low_link(n,edges); flags by edge ID and vertex.
// Undirected, disconnected OK. Skip the parent edge to handle parallel edges.
// O(n+m) time and memory.
pair<vector<int>,vector<int>> low_link(int n, const vector<pair<int,int>>& edges) {
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u,v] = edges[i];
        g[u].emplace_back(v,i);
        g[v].emplace_back(u,i);
    }
    vector<int> tin(n), low(n), cut(n), bridge(edges.size());
    int timer = 0;
    auto dfs = [&](auto&& self, int u, int par) -> void {
        tin[u] = low[u] = ++timer;
        int children = 0;
        for (auto [v,id] : g[u]) {
            if (id == par) continue;
            if (tin[v]) {
                low[u] = min(low[u], tin[v]);
                continue;
            }
            children++;
            self(self, v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) bridge[id] = 1;
            if (par != -1 && low[v] >= tin[u]) cut[u] = 1;
        }
        if (par == -1 && children > 1) cut[u] = 1;
    };
    for (int u = 0; u < n; u++) if (!tin[u]) dfs(dfs, u, -1);
    return {bridge, cut};
}
