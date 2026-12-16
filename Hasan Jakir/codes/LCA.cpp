/* Description: Data structure for computing lowest common ancestors in a tree
 * (with 0 as root). C should be an adjacency list of the tree, either directed
 * or undirected.
 * Time: $O(N \log N + Q)$
 * Status: stress-tested */
#include "../data-structures/RMQ.h"
struct LCA {
  int T = 0;
  vi time, path, ret;
  RMQ<int>rmq;
  LCA(vector<vi> & C):time(sz(C)),
    rmq((dfs(C, 0, - 1), ret)) {}
  void dfs(vector<vi> & C, int v, int par) {
    time[v] = T++;
    for (int y:C[v])
      if (y != par) {
        path.push_back(v), ret.push_back(time[v]);
        dfs(C, y, v);
  }}
  //dist(a,b){return depth[a] + depth[b] - 2*depth[lca(a,b)];}
  int lca(int a, int b) {
    if (a == b)return a;
    tie(a, b) = minmax(time[a], time[b]);
    return path[rmq.query(a, b)];
}};
