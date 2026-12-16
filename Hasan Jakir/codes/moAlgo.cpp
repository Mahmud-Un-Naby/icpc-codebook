/* Description: Offline range queries on [l, r] (0-indexed).
 * Always expand (l--, r++) before shrinking (l++, r++).
 * Time: O((N + Q) * sqrt(N)) */
const int B = 440;
// ~N / sqrt(Q)
struct Query {
  int l, r, id;
  bool operator<(const Query & o)const {
    if (l / B != o.l / B)return l<o.l;
    return((l / B) & 1)?r>o.r:r<o.r;
}};
// inline void add(int idx) { ... }
// inline void rem(int idx) { ... }
void solveMo(vector<Query> & qs, vector<ll> & ans) {
  sort(all(qs));
  int l = 0, r = - 1;
  for (auto & q:qs) {
    while (l>q.l)add(--l);
    while (r<q.r)add(++r);
    while (l<q.l)rem(l++);
    while (r>q.r)rem(r--);
    ans[q.id] = cur_ans;
}}
