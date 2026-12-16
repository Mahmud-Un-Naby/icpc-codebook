/* Description: 2D Segment Tree (0-indexed)
 * Supports single cell update and submatrix sum query.
 * Space: $\mathcal{O}(NM)$, Time: $\mathcal{O}(\log N \log M)$
 * Status: Tested */
struct segtree2D {
  int n, m;
  V<V<ll>>t;
  void init(int _n, int _m) {
    n = _n, m = _m;
    t.assign(2 * n, V<ll>(2 * m, 0));
  }
  void init(const V<V<ll>> & a) {
    n = sz(a), m = sz(a[0]);
    t.assign(2 * n, V<ll>(2 * m, 0));
    for (int i = 0; i<n; i++)
      for (int j = 0; j<m; j++)t[i + n][j + m] = a[i][j];
    for (int i = 0; i<n; i++)
      for (int j = m - 1; j>0; j--)
        t[i + n][j] = t[i + n][j<<1] + t[i + n][j<<1 | 1];
    for (int i = n - 1; i>0; i--)
      for (int j = 1; j<2 * m; j++)
        t[i][j] = t[i<<1][j] + t[i<<1 | 1][j];
  }
  // Sets grid[x][y] = val (change = to += for add)
  void upd(int x, int y, ll val) {
    assert(0 <= x && x<n && 0 <= y && y<m);
    t[x + n][y + m] = val;
    for (int j = (y + m)>>1; j>0; j >>= 1)
      t[x + n][j] = t[x + n][j<<1] + t[x + n][j<<1 | 1];
    for (int i = (x + n)>>1; i>0; i >>= 1)
      for (int j = y + m; j>0; j >>= 1)
        t[i][j] = t[i<<1][j] + t[i<<1 | 1][j];
  }
  // Sum over [x1..x2][y1..y2] inclusive
  ll get(int x1, int y1, int x2, int y2) {
    assert(0 <= x1 && x1 <= x2 && x2<n);
    assert(0 <= y1 && y1 <= y2 && y2<m);
    ll res = 0;
    for (x1 += n, x2 += n + 1; x1<x2; x1 >>= 1, x2 >>= 1) {
      if (x1 & 1)res += get_y(x1++, y1, y2);
      if (x2 & 1)res += get_y(--x2, y1, y2);
    }
    return res;
  }
  private:
  ll get_y(int vx, int y1, int y2) {
    ll res = 0;
    for (y1 += m, y2 += m + 1; y1<y2; y1 >>= 1, y2 >>= 1) {
      if (y1 & 1)res += t[vx][y1++];
      if (y2 & 1)res += t[vx][--y2];
    }
    return res;
}};
