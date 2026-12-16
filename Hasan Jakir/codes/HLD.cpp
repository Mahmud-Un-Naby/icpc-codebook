/* Description: Heavy-Light Decomposition (0-indexed)
 * Builds on top of segtree<node>. Supports point update and path sum query.
 * Time: $\mathcal{O}(\log^2 N)$ per query, $\mathcal{O}(\log N)$ per update
 * Status: Tested */
struct HLD {
  int n, timer = 0;
  V<V<int>>adj;
  V<int>par, dep, heavy, head, pos;
  segtree<node>seg;
  HLD(const V<V<int>> & _adj, const V<ll> & val,
    int root = 0):n(sz(_adj)), adj(_adj), par(n, - 1),
    dep(n, 0), heavy(n, - 1), head(n), pos(n) {
    dfs(root);
    decompose(root, root);
    V<node>leaves(n);
    for (int i = 0; i<n; i++)leaves[pos[i]].sum = val[i];
    seg.init(leaves);
  }
  int dfs(int u) {
    int size = 1, max_sz = 0;
    for (int v:adj[u]) {
      if (v == par[u])continue;
      par[v] = u, dep[v] = dep[u] + 1;
      int c_sz = dfs(v);
      size += c_sz;
      if (c_sz>max_sz)max_sz = c_sz, heavy[u] = v;
    }
    return size;
  }
  void decompose(int u, int h) {
    head[u] = h, pos[u] = timer++;
    if (heavy[u] != - 1)decompose(heavy[u], h);
    for (int v:adj[u])
      if (v != par[u] && v != heavy[u])decompose(v, v);
  }
  // Adds x to node u (change to set if needed)
  void upd(int u, ll x) {seg.upd(pos[u], pos[u], x);}
  ll query(int u, int v) {
    ll res = 0;
    for (; head[u] != head[v]; v = par[head[v]]) {
      if (dep[head[u]]>dep[head[v]])swap(u, v);
      res += seg.get(pos[head[v]], pos[v]).sum;
    }
    if (dep[u]>dep[v])swap(u, v);
    res += seg.get(pos[u], pos[v]).sum;
    return res;
}};
