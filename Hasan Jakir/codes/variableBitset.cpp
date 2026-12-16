/* Description: */
template<int N>
void solve(int n) {
  // Now solving with bitset<N>;
  if (n>N) {
    solve<min(2 * N, 1'000'000)>(n);
    return;
}}
// call solve<1>(n)
