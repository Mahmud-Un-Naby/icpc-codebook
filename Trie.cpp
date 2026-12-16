#include <bits/stdc++.h>
using namespace std;

// Word Combinations (1731). Lowercase a-z. Trie t; t.insert("abc");
// t.count("abc") for exact, t.count("ab", true) for prefix, duplicates count.
// O(length) per operation, 26 pointers per node.
struct Node {
    int ep = 0, pass = 0;
    Node* a[26];
    Node() {
        memset(a, 0, sizeof a);
    }
};

struct Trie {
    deque<Node> pool; // stable addresses, released with the trie
    Node* root;
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    Trie() {
        root = &pool.emplace_back();
    }

    void insert(string const &s) {
        Node* it = root;
        it->pass++;
        for(auto i : s) {
            int x = i - 'a';
            if(it->a[x] == nullptr)
                it->a[x] = &pool.emplace_back();
            it = it->a[x];
            it->pass++;
        }
        it->ep++;
    }
    int count(const string& s, bool prefix = false) const {
        Node* it = root;
        for (char c : s) {
            it = it->a[c - 'a'];
            if (!it) return 0;
        }
        return prefix ? it->pass : it->ep;
    }
};
