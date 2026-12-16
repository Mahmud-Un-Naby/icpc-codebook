#include <bits/stdc++.h>
using namespace std;

// Finding Borders (1732). O(n) time/space, z[0] = 0 for nonempty s.
// auto z = find_z(p + s); nonempty p matches at i iff z[p.size()+i] >= |p|.
vector <int> find_z(string const &s) {
    int n = s.size();

    vector <int> z(n);
    int L = 0, R = 0;
    for(int i = 1; i < n; i++) {
        if(i < R)
            z[i] = min(R - i, z[i - L]);
        while(i + z[i] < n and s[z[i]] == s[i + z[i]])
            z[i]++;
        if(i + z[i] > R)
            L = i, R = i + z[i];
    }
    return z;
}
