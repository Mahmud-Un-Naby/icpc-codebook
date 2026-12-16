#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Copy the core and ONE example below. Vertices are 0-based.
// A counts paths. B answers nearest-marked queries. Only edit your example.
// Input is an undirected tree. Edge weights default to 1 and must be nonnegative.
// CentroidDecomposition cd(t); cd.build(); then use cd.root and cd.parent.
// All walks are iterative. O(n log n) time and O(n) space before user work.

struct CentroidDecomposition {
    using Branch = vector<pair<int, i64>>; // (vertex, distance from centroid)
    using Process = function<void(int, const vector<Branch>&)>;

    vector<vector<pair<int, int>>> g;
    vector<int> parent; // centroid tree. Root has -1, skipped vertices have -2.
    int root = -1;

    explicit CentroidDecomposition(int n) : g(n) {}
    explicit CentroidDecomposition(const vector<vector<int>>& t) : g(t.size()) {
        for (int u = 0; u < (int)t.size(); u++)
            for (int v : t[u]) if (u < v) addEdge(u, v);
    }
    void addEdge(int u, int v, int w = 1) {
        assert(w >= 0);
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }

    // process(c, branches) runs once per centroid. Each branch comes from a
    // different neighbor of c. Handle c separately at distance zero.
    // The lists live only during this call. Copy anything needed later.
    // minSize skips whole components. limit only filters the branch lists.
    void build(Process process = {}, int minSize = 1, i64 limit = LLONG_MAX) {
        int n = g.size();
        root = -1;
        parent.assign(n, -2);
        if (!n) return;

        vector<int> par(n), sub(n), order; // par is temporary, for the input tree
        vector<char> removed(n);
        vector<pair<int, int>> todo = {{0, -1}};
        while (!todo.empty()) {
            auto [start, p] = todo.back();
            todo.pop_back();

            // Root this component at start. Parents appear before children.
            order.assign(1, start);
            par[start] = -1;
            for (int i = 0; i < (int)order.size(); i++) {
                int u = order[i];
                sub[u] = 1;
                for (auto [v, w] : g[u]) {
                    if (removed[v] || v == par[u]) continue;
                    par[v] = u;
                    order.push_back(v);
                }
            }
            int m = order.size();
            if (m < minSize) continue;

            // First subtree larger than half in reverse order. Every child
            // has at most half, and the part above this vertex is smaller.
            int c = start;
            for (int i = m - 1; i > 0; i--) {
                int u = order[i];
                if (sub[u] > m / 2) {
                    c = u;
                    break;
                }
                sub[par[u]] += sub[u];
            }

            if (p == -1) root = c;
            parent[c] = p;
            removed[c] = true;
            vector<Branch> branches;
            for (auto [v, w] : g[c]) {
                if (removed[v]) continue;
                todo.emplace_back(v, c); // decompose even if this edge exceeds limit
                if (!process || w > limit) continue;

                Branch& b = branches.emplace_back();
                b.emplace_back(v, w);
                par[v] = c;
                for (int i = 0; i < (int)b.size(); i++) {
                    auto [u, d] = b[i];
                    for (auto [x, cost] : g[u]) {
                        if (removed[x] || x == par[u] || d + cost > limit) continue;
                        par[x] = u;
                        b.emplace_back(x, d + cost);
                    }
                }
            }
            if (process) process(c, branches);
        }
    }
};

// A. STATIC PAIRS (CSES 2080). Count unordered pairs k edges apart.
// O(n log n) time, O(n) space. For a new task also revisit the two limits.
// Edit the table and the two loops below for a different path condition.
i64 count_paths(const vector<vector<int>>& t, int k) {
    if (k <= 0 || k >= (int)t.size()) return 0;
    CentroidDecomposition cd(t);
    i64 ans = 0;
    cd.build([&]([[maybe_unused]] int c, const auto& branches) {
        vector<int> cnt(k + 1);
        cnt[0] = 1; // the centroid can be one endpoint
        for (const auto& b : branches) {
            // Query previous branches first. Pairs inside b belong to a later centroid.
            for (auto [u, d] : b) ans += cnt[k - d];
            for (auto [u, d] : b) cnt[d]++;
        }
    }, k + 1, k); // unit edges only. Need k+1 vertices, ignore depths above k.
    return ans;
}

// B. ONLINE QUERIES. CentroidDecomposition cd(t); NearestMarked q(cd);
// q.mark(u); cout << q.nearest(v);  Insert only. No marks gives -1.
// Weighted input works here. Use cd(n) and call cd.addEdge(u, v, w) per edge.
// O(n log n) build and storage, O(log n) per operation.
struct NearestMarked {
    vector<vector<pair<int, i64>>> path; // path[u] holds (centroid ancestor, distance)
    vector<i64> best;

    explicit NearestMarked(CentroidDecomposition& cd)
        : path(cd.g.size()), best(cd.g.size(), LLONG_MAX) {
        cd.build([&](int c, const auto& branches) {
            path[c].emplace_back(c, 0);
            for (const auto& b : branches)
                for (auto [u, d] : b) path[u].emplace_back(c, d);
        });
    }

    // best[c] is the nearest mark among vertices with c on their chain.
    // Edit best and these two methods for other update/query rules.
    void mark(int u) {
        for (auto [c, d] : path[u]) best[c] = min(best[c], d);
    }
    i64 nearest(int u) const {
        // The first centroid separating u and its nearest mark lies on their path.
        i64 ans = LLONG_MAX;
        for (auto [c, d] : path[u])
            if (best[c] != LLONG_MAX) ans = min(ans, best[c] + d);
        return ans == LLONG_MAX ? -1 : ans;
    }
};

// Standalone driver for A. Replace this part with the problem's input/output.
#if __INCLUDE_LEVEL__ == 0
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<vector<int>> t(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    cout << count_paths(t, k) << '\n';
}
#endif
