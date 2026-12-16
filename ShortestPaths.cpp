#include <bits/stdc++.h>
using namespace std;

// Shortest Routes I (1671). auto [d, par] = dijkstra(g, s); weights >= 0.
// O(n + m log(m+1)) time, O(n+m) space. If d[t] != LLONG_MAX, follow
// par[t] to -1 then reverse to recover the path.
using Graph = vector<vector<pair<int, int>>>;
pair<vector<long long>, vector<int>> dijkstra(const Graph& graph, int s) {
    int n = graph.size();
    vector<long long> dist(n, LLONG_MAX);
    priority_queue<pair<long long, int>> pq;

    vector<int> parent(n, -1);
    dist[s] = 0;
    pq.emplace(0, s);

    while (!pq.empty()) {
        auto [cost, node] = pq.top();
        pq.pop();
        cost *= -1;
        if (cost > dist[node])
            continue;
        for (auto [nxt, w] : graph[node]) {
            if (cost + w < dist[nxt]) {
                parent[nxt] = node;
                dist[nxt] = cost + w;
                pq.emplace(-(cost + w), nxt);
            }
        }
    }
    return {dist, parent};
}

// 0-1 BFS only. Push weight 0 to the front, weight 1 to the back. O(n+m).
vector<long long> bfs01(const Graph& graph, int s) {
    vector<long long> dist(graph.size(), LLONG_MAX);
    deque<pair<int,long long>> q;
    dist[s] = 0;
    q.emplace_back(s, 0);
    while (!q.empty()) {
        auto [u, d] = q.front();
        q.pop_front();
        if (dist[u] != d) continue;
        for (auto [v, w] : graph[u]) {
            if (dist[v] <= d + w) continue;
            dist[v] = d + w;
            if (w) q.emplace_back(v, d + w);
            else q.emplace_front(v, d);
        }
    }
    return dist;
}
