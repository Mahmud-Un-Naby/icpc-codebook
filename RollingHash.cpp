#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// RH h(s); h.get(l,len) hashes s[l..l+len). O(n) build/space, O(1) query.
// Shared randomized base. Compare lengths too. Collisions are possible.
struct RH {
    static constexpr int M1 = 1000000007, M2 = 1000000009;
    inline static const int base = 257 + uint64_t(
        chrono::steady_clock::now().time_since_epoch().count()) % (M1 - 258);
    vector<int> p1{0}, p2{0}, pow1{1}, pow2{1};

    RH(const string& s) {
        for (unsigned char c : s) {
            p1.push_back((i64(p1.back()) * base + c + 1) % M1);
            p2.push_back((i64(p2.back()) * base + c + 1) % M2);
            pow1.push_back(i64(pow1.back()) * base % M1);
            pow2.push_back(i64(pow2.back()) * base % M2);
        }
    }
    pair<int,int> get(int l, int len) const {
        int r = l + len;
        return {(p1[r] - i64(p1[l]) * pow1[len] % M1 + M1) % M1,
                (p2[r] - i64(p2[l]) * pow2[len] % M2 + M2) % M2};
    }
};

// rabin_karp(s,p) verifies hits exactly. O(n+m) plus O(m) per hash hit.
// Use KMP for worst-case linear matching on repetitive input.
vector<int> rabin_karp(const string& s, const string& p) {
    int n = s.size(), m = p.size();
    RH h(s);
    auto target = RH(p).get(0,m);
    vector<int> pos;
    for (int i = 0; i+m <= n; i++)
        if (h.get(i,m) == target && s.compare(i,m,p) == 0) pos.push_back(i);
    return pos;
}
