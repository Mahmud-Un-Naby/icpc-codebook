/* Description: Sack / Small-to-Large on trees for offline
 * subtree queries. Call dfsSz(1, 0) then dsu(1, 0, 0).
 * Time: O(N log N) */
const int N = 1e5 + 9;
vi g[N];
int ans[N], col[N], sub[N], cnt[N];
bool big[N];
void dfs_sz(int u, int p) {
  sub[u] = 1;
  for (int v:g[u])if (v != p)dfs_sz(v, u), sub[u] += sub[v];
}
void add(int u, int p, int x) {
  cnt[col[u]] += x;
  for (int v:g[u])if (v != p && !big[v])add(v, u, x);
}
void dsu(int u, int p, bool keep) {
  int bc = - 1, mx = - 1;
  for (int v:g[u])if (v != p && sub[v]>mx)mx = sub[v], bc = v;
  for (int v:g[u])if (v != p && v != bc)dsu(v, u, 0);
  if (bc != - 1)dsu(bc, u, 1), big[bc] = 1;
  add(u, p, 1);
  // answer queries for subtree of u here
  ans[u] = cnt[col[u]];
  if (bc != - 1)big[bc] = 0;
  if (!keep)add(u, p, - 1);
}
