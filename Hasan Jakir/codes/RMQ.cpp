/* Description: Range Minimum Queries on an array. Returns
 * min(V[a], V[a + 1], ... V[b - 1]) in constant time.
 * Usage:
 *  RMQ rmq(values);
 *  rmq.query(inclusive, exclusive);
 * Time: $O(|V| \log |V| + Q)$
 * Status: stress-tested */
template<class T>
struct RMQ {
  V<V<T>>jmp;
  RMQ(const V<T> & V):jmp(1, V) {
    for (int pw = 1, k = 1; pw * 2 <= sz(V); pw *= 2, ++k) {
      jmp.emplace_back(sz(V) - pw * 2 + 1);
      rep(j, 0, sz(jmp[k]))jmp[k][j] = min(jmp[k - 1][j],
        jmp[k - 1][j + pw]);
  }}
  T query(int a, int b) {
    assert(a<b);
    // or return inf if a == b
    int dep = 31 - __builtin_clz(b - a);
    return min(jmp[dep][a], jmp[dep][b - (1<<dep)]);
}};
