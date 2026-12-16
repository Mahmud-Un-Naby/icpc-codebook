#include <bits/stdc++.h>
using namespace std;

// SuffixArray a(s); a.lcp(i,j); a.equal(i,j,len); a.compare(l1,r1,l2,r2);
// O(n log n) build/space with saved ranks. O(log n) LCP, O(1) equal-length comparisons.
struct SuffixArray {
    string s;
    int n;

    vector<int> sa;              // suffixes in lexicographic order
    vector<int> rank;            // rank[i] = position of suffix i in sa
    vector<vector<int>> level;   // level[k][i] ranks s[i..i+2^k)

    explicit SuffixArray(string str = "") : s(move(str)), n((int)s.size()) {
        build();
    }

    // A sparse-table-style key for s[l..l+len), where len > 0.
    // Keys of equal-length substrings can be compared lexicographically.
    pair<int, int> key(int l, int len) const {
        int k = 31 - __builtin_clz(len);
        int block = 1 << k;
        return {level[k][l], level[k][l + len - block]};
    }

    bool equal(int i, int j, int len) const {
        return len == 0 || key(i, len) == key(j, len);
    }

    // Compares two equal-length substrings. Returns -1, 0, or 1.
    int compare_equal(int i, int j, int len) const {
        if (len == 0) return 0;

        auto left = key(i, len);
        auto right = key(j, len);
        return (left > right) - (left < right);
    }

    // LCP of suffixes i and j, optionally capped by limit.
    int lcp(int i, int j, int limit = INT_MAX) const {
        limit = min({limit, n - i, n - j});
        int answer = 0;

        for (int k = (int)level.size() - 1; k >= 0; k--) {
            int block = 1 << k;
            if (block <= limit - answer &&
                level[k][i + answer] == level[k][j + answer]) {
                answer += block;
            }
        }
        return answer;
    }

    // Compares s[l1..r1) and s[l2..r2). Returns -1, 0, or 1.
    int compare(int l1, int r1, int l2, int r2) const {
        int len1 = r1 - l1;
        int len2 = r2 - l2;
        int common = lcp(l1, l2, min(len1, len2));

        if (common == min(len1, len2))
            return (len1 > len2) - (len1 < len2);

        unsigned char c1 = s[l1 + common];
        unsigned char c2 = s[l2 + common];
        return c1 < c2 ? -1 : 1;
    }

private:
    static void counting_sort(vector<int>& order, const vector<int>& classes) {
        int size = (int)order.size();
        vector<int> count(size), sorted(size);

        for (int id : classes) count[id]++;
        for (int i = 1; i < size; i++) count[i] += count[i - 1];

        for (int i = size - 1; i >= 0; i--) {
            int id = classes[order[i]];
            count[id]--;
            sorted[count[id]] = order[i];
        }
        order = move(sorted);
    }

    void build() {
        string text = s;
        text.push_back('\0'); // s must not contain '\0'
        int size = (int)text.size();

        sa.resize(size);
        iota(sa.begin(), sa.end(), 0);
        sort(sa.begin(), sa.end(), [&](int i, int j) {
            return (unsigned char)text[i] < (unsigned char)text[j];
        });

        vector<int> classes(size);
        for (int i = 1; i < size; i++) {
            classes[sa[i]] = classes[sa[i - 1]]
                           + (text[sa[i]] != text[sa[i - 1]]);
        }
        level.push_back(classes);

        for (int block = 1; block < size; block *= 2) {
            for (int& start : sa)
                start = (start - block + size) % size;

            counting_sort(sa, classes);

            vector<int> next_classes(size);
            auto group = [&](int start) {
                int second = (start + block) % size;
                return pair{classes[start], classes[second]};
            };

            for (int i = 1; i < size; i++) {
                next_classes[sa[i]] = next_classes[sa[i - 1]]
                                    + (group(sa[i]) != group(sa[i - 1]));
            }

            classes = move(next_classes);
            level.push_back(classes);
        }

        sa.erase(sa.begin()); // remove the empty suffix

        rank.resize(n);
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
    }
};
