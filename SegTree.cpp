#include<bits/stdc++.h>
#define enl '\n'
#define all(x) begin(x), end(x)
using namespace std;
using i64 = long long;
using i128 = __int128;

struct SegTree {
    int sz;
    vector<int> t;

    SegTree(int n) {
        sz = 1;
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, 0);
    }

    SegTree(vector<int> const& a) : SegTree(a.size()) {
        for (int i = 0; i < (int)a.size(); i++) t[sz + i] = a[i];
        for (int x = sz - 1; x >= 1; x--) t[x] = std::max(t[2 * x], t[2 * x + 1]);
    }

    void update(int i, int v) {
        int x = sz + i;
        t[x] = v;
        for (x >>= 1; x >= 1; x >>= 1) t[x] = std::max(t[2 * x], t[2 * x + 1]);
    }

    int query(int L, int R) {
        int res = 0;
        for (L += sz, R += sz; L < R; L >>= 1, R >>= 1) {
            if (L & 1) res = std::max(res, t[L++]);
            if (R & 1) res = std::max(res, t[--R]);
        }
        return res;
    }
};

void work() {

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while (t--) {
        work();
    }
}