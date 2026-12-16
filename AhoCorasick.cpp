#include <bits/stdc++.h>
using namespace std;

// AhoCorasick ac; int id = ac.insert("abc"); ac.build(); auto cnt = ac.count(s);
// cnt[id] includes overlaps. Nonempty lowercase patterns, insert before build.
// O(total length + 26 * nodes) build/space. O(nodes + |s| + patterns) per text.
struct AhoCorasick {
    struct Node {
        int a[26]{}, link = 0;
    };
    vector<Node> t{Node()};
    vector<int> ord, terminal;

    int insert(const string& s) {
        assert(!s.empty() && ord.empty());
        int u = 0;
        for (char c : s) {
            int x = c - 'a';
            if (!t[u].a[x]) {
                t[u].a[x] = t.size();
                t.emplace_back();
            }
            u = t[u].a[x];
        }
        terminal.push_back(u);
        return (int)terminal.size() - 1;
    }
    void build() {
        assert(ord.empty());
        ord.push_back(0);
        for (int i = 0; i < (int)ord.size(); i++) {
            int u = ord[i];
            for (int x = 0; x < 26; x++) {
                int v = t[u].a[x], f = t[t[u].link].a[x];
                if (v) {
                    t[v].link = u ? f : 0;
                    ord.push_back(v);
                } else t[u].a[x] = f;
            }
        }
    }
    vector<int> count(const string& s) const {
        assert(!ord.empty());
        vector<int> cnt(t.size()), ans;
        int u = 0;
        for (char c : s) {
            u = t[u].a[c-'a'];
            cnt[u]++;
        }
        for (int i = (int)ord.size() - 1; i > 0; i--) {
            int v = ord[i];
            cnt[t[v].link] += cnt[v];
        }
        for (int v : terminal) ans.push_back(cnt[v]);
        return ans;
    }
};
