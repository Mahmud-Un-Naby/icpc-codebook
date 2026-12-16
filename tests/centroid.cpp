#include "../Centroid-Decomposition.cpp"

// Independent shortest distances on small weighted trees.
void check_tree(CentroidDecomposition& cd) {
    int n = cd.g.size();
    const i64 inf = LLONG_MAX / 3;
    vector d(n, vector<i64>(n, inf));
    for (int u = 0; u < n; u++) {
        d[u][u] = 0;
        for (auto [v, w] : cd.g[u]) d[u][v] = w;
    }
    for (int k = 0; k < n; k++)
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                d[u][v] = min(d[u][v], d[u][k] + d[k][v]);

    // Independently reconstruct the components left by removing c.
    vector<int> removed(n), expected_parent(n, -1);
    cd.build([&](int c, const auto& branches) {
        assert(!removed[c] && cd.parent[c] == expected_parent[c]);
        if (cd.parent[c] == -1) assert(c == cd.root);
        removed[c] = 1;
        vector<int> group(n, -1);
        int size = 1, groups = 0;
        for (auto [v, w] : cd.g[c]) if (!removed[v]) {
            vector<int> todo{v};
            group[v] = groups++;
            while (!todo.empty()) {
                int u = todo.back();
                todo.pop_back();
                assert(expected_parent[u] == cd.parent[c]);
                expected_parent[u] = c;
                size++;
                for (auto [x, cost] : cd.g[u]) if (!removed[x] && group[x] == -1) {
                    group[x] = group[u];
                    todo.push_back(x);
                }
            }
        }
        assert((int)branches.size() == groups);
        vector<int> seen(n), used(groups);
        int visited = 1;
        for (const auto& b : branches) {
            assert(!b.empty() && 2 * (int)b.size() <= size);
            int id = group[b[0].first];
            assert(id >= 0 && !used[id]);
            used[id] = 1;
            for (auto [u, dist] : b) {
                assert(!seen[u] && group[u] == id && d[c][u] == dist);
                seen[u] = 1;
                visited++;
            }
        }
        assert(visited == size);
    });
    assert(count(removed.begin(), removed.end(), 1) == n);
    auto parent = cd.parent;
    cd.build();
    assert(parent == cd.parent);

    NearestMarked q(cd);
    vector<i64> want(n, inf);
    for (int u = 0; u < n; u++) assert(q.nearest(u) == -1);
    for (int v = n - 1; v >= 0; v--) {
        q.mark(v);
        q.mark(v);
        for (int u = 0; u < n; u++) {
            want[u] = min(want[u], d[u][v]);
            assert(q.nearest(u) == want[u]);
        }
    }
}

int main() {
    CentroidDecomposition empty(0);
    empty.build();
    assert(empty.root == -1 && empty.parent.empty());
    assert(count_paths({}, 1) == 0 && count_paths({{}}, -1) == 0);

    mt19937 rng(2080);
    for (int n = 1; n <= 40; n++) {
        for (int rep = 0; rep < 8; rep++) {
            CentroidDecomposition cd(n);
            for (int i = 1; i < n; i++) {
                int w = rep == 0 ? 0 : (rep == 1 ? INT_MAX : int(rng() % 20));
                cd.addEdge(i, rng() % i, w);
            }
            check_tree(cd);
        }
    }

    // A long edge filters the branch list, but its far side still decomposes.
    CentroidDecomposition cd(4);
    cd.addEdge(0, 1, 5);
    cd.addEdge(1, 2, 5);
    cd.addEdge(2, 3, 5);
    int calls = 0;
    cd.build([&](int, const auto& b) {
        assert(b.empty());
        calls++;
    }, 1, 2);
    assert(calls == 4);
    cd.build({}, 3);
    assert(count(cd.parent.begin(), cd.parent.end(), -2) == 3);
    check_tree(cd);

    const int n = 200000;
    vector<vector<int>> t(n);
    for (int i = 1; i < n; i++) {
        t[i - 1].push_back(i);
        t[i].push_back(i - 1);
    }
    assert(count_paths(t, 1) == n - 1);
    assert(count_paths(t, n / 2) == n / 2);
    assert(count_paths(t, n - 1) == 1);
    assert(count_paths(t, n) == 0);

    for (auto& v : t) v.clear();
    for (int i = 1; i < n; i++) {
        t[0].push_back(i);
        t[i].push_back(0);
    }
    assert(count_paths(t, 2) == 1LL * (n-1) * (n-2) / 2);
    cout << "Centroid decomposition passed\n";
}
