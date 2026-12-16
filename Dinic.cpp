#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Download Speed / Police Chase (1694, 1695). Dinic d(n); d.addEdge(u,v,c);
// d.maxFlow(s,t); d.residualReachable(s) gives the source side of a min cut.
// O(V^2 E) time, O(V+E) memory. Total flow must fit i64.
struct Dinic {
    struct Edge {
        int to, rev;
        i64 cap;
    };

    int n;
    vector<vector<Edge>> graph;
    vector<int> ptr, level;
    Dinic(int n) : n(n), graph(n), ptr(n), level(n) {}

    void addEdge(int a, int b, i64 c) {
        Edge forward = { b, (int)graph[b].size() + (a == b), c };
        Edge backward = { a, (int)graph[a].size(), 0 };

        graph[a].push_back(forward);
        graph[b].push_back(backward);
    }

    bool bfs(int source, int sink) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        q.push(source);
        level[source] = 0;

        while (!q.empty()) {
            int p = q.front();
            q.pop();

            for (auto const& [to, rev, cap] : graph[p]) {
                if (cap <= 0) continue;
                if (~level[to]) continue;

                level[to] = level[p] + 1;
                q.push(to);
            }
        }

        return ~level[sink];
    }

    i64 dfs(int u, int sink, i64 pushed) {
        if (pushed == 0) return 0;
        if (u == sink) return pushed;

        for (int& i = ptr[u]; i < (int)graph[u].size(); i++) {
            auto& [to, rev, cap] = graph[u][i];
            if (cap == 0) continue;
            if (level[to] != level[u] + 1) continue;

            i64 flow = dfs(to, sink, min(pushed, (i64)cap));

            if (!flow) continue;

            cap -= flow;
            graph[to][rev].cap += flow;

            return flow;
        }

        return 0;
    }

    i64 maxFlow(int source, int sink) {
        assert(source != sink);
        i64 flow = 0;

        while (bfs(source, sink)) {
            fill(ptr.begin(), ptr.end(), 0);

            while (i64 pushed = dfs(source, sink, LLONG_MAX)) {
                flow += pushed;
            }
        }

        return flow;
    }

    vector<int> residualReachable(int source) {
        vector<int> vis(n);
        queue<int> q;

        q.push(source);
        vis[source] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (auto const& [to, rev, cap] : graph[u]) {
                if (cap > 0 && !vis[to]) {
                    vis[to] = true;
                    q.push(to);
                }
            }
        }

        return vis;
    }
};
