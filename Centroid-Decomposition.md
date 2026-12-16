# Centroid decomposition

[Open the standalone C++17 file](Centroid-Decomposition.cpp). Copy the includes and `CentroidDecomposition`, then pick the example that fits. All vertex indices in the template are zero-based. Only the sample driver reads one-based edges.

| Goal | What to copy | What to edit |
| --- | --- | --- |
| Build the centroid tree | Core | Call `CentroidDecomposition cd(t); cd.build();` and use `cd.root` and `cd.parent`. |
| Count pairs exactly k edges apart | Core + A | Call `count_paths(t, k)`. The driver already solves Fixed-Length Paths I. |
| Change which pairs count | Core + A | Edit the table, the two loops and the limits at the end of `cd.build`. |
| Mark vertices and query the nearest mark | Core + B | Use `mark` and `nearest`. Replace the sample driver with your input loop. |

Use an undirected adjacency list `vector<vector<int>> t` or create `CentroidDecomposition cd(n)` and call `cd.addEdge(u, v, w)` **once** per edge. The default weight is one. Finish adding edges before building. Both examples call `build` internally.

## How a centroid splits the work

Removing a centroid leaves branches with at most half the vertices of the current component. Each vertex therefore participates in at most O(log n) components. The core uses iterative walks, including on a chain.

At each centroid `c`, the callback receives one list per surviving branch. Each entry `[u, d]` gives the original vertex and its distance from `c`. The centroid itself has distance zero and is handled separately. Copy any information that must survive the callback. A full build gives `parent[root] == -1`. A pruned build leaves skipped vertices at `-2`.

## A. Count pairs once

For the path `0 — 1 — 2 — 3 — 4` and `k = 2`, the centroid is 2.

1. Seed `cnt[0] = 1` for vertex 2.
2. Query branch `{1, 0}` at distances 1 and 2. This finds pair `(0, 2)`. Now insert both distances.
3. Query branch `{3, 4}`. This finds `(1, 3)` and `(2, 4)`. The answer is 3.

**Keep the query loop before the insert loop.** A path between two vertices in the same branch avoids this centroid. A later split handles it.

### Only red endpoints

Add `const vector<int>& red` as the third argument to `count_paths`. Replace the block from `cnt[0] = 1` through the end of the branch loop. Other vertices can still lie on the path.

```cpp
cnt[0] = red[c] ? 1 : 0;
for (const auto& b : branches) {
    for (auto [u, d] : b) if (red[u]) ans += cnt[k - d];
    for (auto [u, d] : b) if (red[u]) cnt[d]++;
}
```

### Weighted paths

The last arguments `k + 1, k` in A skip components too small to hold a k-edge path and ignore distances above k. **These bounds assume unit edges.** A single heavy edge can reach a large target and distinct vertices can be zero distance apart. For nonnegative weights, copy this function after the core. The map keeps O(n) working storage and gives O(n log² n) time.

```cpp
i64 count_weighted_paths(CentroidDecomposition& cd, i64 k) {
    if (k < 0) return 0;
    i64 ans = 0;
    cd.build([&](int, const auto& branches) {
        map<i64, int> cnt{{0, 1}};
        for (const auto& b : branches) {
            for (auto [u, d] : b) {
                auto it = cnt.find(k - d);
                if (it != cnt.end()) ans += it->second;
            }
            for (auto [u, d] : b) cnt[d]++;
        }
    }, 1, k);
    return ans;
}
```

## B. Nearest marked vertex

```cpp
CentroidDecomposition cd(3);
cd.addEdge(0, 1, 7);
cd.addEdge(1, 2, 4);
NearestMarked q(cd);
cout << q.nearest(2) << '\n'; // -1, initially empty
q.mark(0);
cout << q.nearest(2) << '\n'; // 11
q.mark(1);
cout << q.nearest(2) << '\n'; // 4
```

Each vertex stores distances to its centroid ancestors, including itself. Marking updates the minimum distance at each ancestor. A query tries the route through each ancestor. Nonnegative weights make each route an upper bound, and the first centroid separating the two endpoints gives the exact distance.

Repeated marks are safe. To support unmarking, replace each minimum with a multiset of distances, track which vertices are active, and erase one occurrence per ancestor. For farthest-vertex queries a maximum can overcount a detour through the centroid. Exclude candidates in the query vertex's own branch.

| Operation | Time | Extra storage |
| --- | --- | --- |
| Full centroid tree or example A | O(n log n) | O(n) |
| Example B preprocessing | O(n log n) | O(n log n) |
| Mark or query in example B | O(log n) | O(1) per call |
