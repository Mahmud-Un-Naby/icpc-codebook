#include <bits/stdc++.h>
using namespace std;

// kmp("aaaa","aa") gives {0,1,2}. Nonempty pattern. O(n+m) time, O(m) extra space.
vector<int> prefix_function(const string& s) {
    vector<int> pi(s.size());
    for (int i = 1; i < (int)s.size(); i++) {
        int j = pi[i-1];
        while (j && s[j] != s[i]) j = pi[j-1];
        pi[i] = j + (s[i] == s[j]);
    }
    return pi;
}

vector<int> kmp(const string& s, const string& p) {
    assert(!p.empty());
    auto pi = prefix_function(p);
    vector<int> pos;
    int m = p.size(), j = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        while (j && s[i] != p[j]) j = pi[j-1];
        j += s[i] == p[j];
        if (j == m) {
            pos.push_back(i + 1 - m);
            j = pi[j-1];
        }
    }
    return pos;
}
