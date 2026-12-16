#include <bits/stdc++.h>
using namespace std;

// Tree Distances II (1133). Reroot r(t); r.total_distance[u]; O(n) time and space.
// Moving to child j makes sz[j] nodes closer and n-sz[j] farther.
// For a merge without inverses, pass merge(pref[j], suf[j+1]) to child j,
// where pref excludes j and everything after it, and suf includes its start.
struct Reroot {
    const vector<vector<int>>& tree;
    int n;
    vector <int> subtree_size;
    vector <long long> total_distance;

    int fill_subtree_size(int i, int par = -1) {
        int res = 1;
        for(auto j : tree[i]) {
            if(j != par) {
                res += fill_subtree_size(j, i);
            }
        }
        return subtree_size[i] = res;
    }

    long long fill_dist_for_root(int i, int par = -1) {
        long long res = subtree_size[i] - 1;
        for(auto j : tree[i]) {
            if(j != par) {
                res += fill_dist_for_root(j, i);
            }
        }
        return res;
    }

    void fill_dist_for_all(int i, int par = -1) {
        for(auto j : tree[i]) {
            if(j == par) continue;
            total_distance[j] = total_distance[i] + n - 2 * subtree_size[j];
            fill_dist_for_all(j, i);
        }
    }
    Reroot(const vector<vector<int>>& t) : tree(t), n(t.size()),
            subtree_size(n), total_distance(n) {
        if (!n) return;
        fill_subtree_size(0);
        total_distance[0] = fill_dist_for_root(0);
        fill_dist_for_all(0);
    }
};
