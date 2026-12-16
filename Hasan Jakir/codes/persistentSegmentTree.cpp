/* Description: Point-update Persistent Segment Tree.
 * query(pre, cur, b, e, k) finds k-th smallest in (pre, cur].
 * Time: O(log N) time and memory per update. */
const int N = 1e5 + 9;
struct PST {
  struct Node {int l = 0, r = 0, val = 0;}t[25 * N];
  int T = 0;
  int build(int b, int e) {
    int cur = ++T;
    if (b == e)return cur;
    int m = (b + e)>>1;
    t[cur].l = build(b, m);
    t[cur].r = build(m + 1, e);
    t[cur].val = t[t[cur].l].val + t[t[cur].r].val;
    return cur;
  }
  int upd(int pre, int b, int e, int i, int v) {
    int cur = ++T;
    t[cur] = t[pre];
    if (b == e) {
      t[cur].val += v;
      return cur;
    }
    int m = (b + e)>>1;
    if (i <= m)t[cur].l = upd(t[pre].l, b, m, i, v);
    else t[cur].r = upd(t[pre].r, m + 1, e, i, v);
    t[cur].val = t[t[cur].l].val + t[t[cur].r].val;
    return cur;
  }
  int query(int pre, int cur, int b, int e, int k) {
    if (b == e)return b;
    int cnt = t[t[cur].l].val - t[t[pre].l].val;
    int m = (b + e)>>1;
    if (cnt >= k)return query(t[pre].l, t[cur].l, b, m, k);
    return query(t[pre].r, t[cur].r, m + 1, e, k - cnt);
}};
