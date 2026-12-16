/* Description: Suffix Automaton for lowercase 'a'-'z'.
 * Each state represents substrings of lengths (len[link], len].
 * Max 2N-1 states. Distinct substrings = sum(len - len[link]).
 * Use map<char, int> for nxt if alphabet is large.
 * Time: O(N * 26) */
struct SAM {
  struct Node {int len = 0, link = - 1, nxt[26] = {};};
  vector<Node>st;
  int last = 0;
  SAM(int n = 0) {
    st.reserve(2 * n + 1);
    st.push_back({});
  }
  void extend(char ch) {
    int c = ch - 'a', cur = sz(st), p = last;
    st.push_back({st[p].len + 1, 0});
    for (; p != - 1 && !st[p].nxt[c]; p = st[p].link)
      st[p].nxt[c] = cur;
    if (p != - 1) {
      int q = st[p].nxt[c];
      if (st[p].len + 1 == st[q].len)st[cur].link = q;
      else {
        int cl = sz(st);
        Node copy = st[q];
        copy.len = st[p].len + 1;
        st.push_back(copy);
        for (; p != - 1 && st[p].nxt[c] == q; p = st[p].link)
          st[p].nxt[c] = cl;
        st[q].link = st[cur].link = cl;
    }}
    last = cur;
}};
