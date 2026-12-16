#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using i128 = __int128;

// LiChao t(-1000000000,1000000000); t.add({m,b}); i128 best = t.query(x);
// Min on inclusive integer domain [L,R]. O(log width) per operation, O(lines) space.
struct LiChao {
    struct Line {
        i64 m, b;
        i128 operator()(i64 x) const { return (i128)m*x + b; }
    };
    struct Node {
        Line f;
        int left = -1, right = -1;
    };
    vector<Node> t;
    i64 L, R;
    int root = -1;
    LiChao(i64 l, i64 r) : L(l), R(r) { assert(L <= R); }

    int add(Line g, int u, i64 l, i64 r) {
        if (u == -1) {
            t.push_back({g});
            return (int)t.size()-1;
        }
        i64 m = l + ((i128)r-l)/2;
        if (g(m) < t[u].f(m)) swap(g, t[u].f);
        if (g(l) < t[u].f(l)) t[u].left = add(g, t[u].left, l, m);
        else if (g(r) < t[u].f(r)) t[u].right = add(g, t[u].right, m+1, r);
        return u;
    }
    void add(Line g) { root = add(g, root, L, R); }

    i128 query(i64 x) const {
        assert(root >= 0 && L <= x && x <= R);
        int u = root;
        i64 l = L, r = R;
        i128 ans = t[u].f(x);
        while (u != -1) {
            ans = min(ans, t[u].f(x));
            if (l == r) break;
            i64 m = l + ((i128)r-l)/2;
            if (x <= m) u = t[u].left, r = m;
            else u = t[u].right, l = m+1;
        }
        return ans;
    }
};
