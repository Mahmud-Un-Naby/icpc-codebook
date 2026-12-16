#include <bits/stdc++.h>
using namespace std;

// Manacher m(s); m.pal(l,r) tests [l,r) in O(1). Build O(n) time and space.
// Max lengths at i are 2*odd[i]-1 and 2*even[i] (gap before i).
struct Manacher {
    vector<int> odd, even;
    Manacher(const string& s) {
        int n = s.size();
        odd.resize(n);
        even.resize(n);
        for (int gap : {0,1}) {
            auto& d = gap ? even : odd;
            int l = 0, r = -1;
            for (int i = 0; i < n; i++) {
                int k = i > r ? 1-gap : min(d[l+r-i+gap], r-i+1);
                while (i-k-gap >= 0 && i+k < n && s[i-k-gap] == s[i+k]) k++;
                d[i] = k;
                if (i+k-1 > r) l = i-k+1-gap, r = i+k-1;
            }
        }
    }
    bool pal(int l, int r) const {
        if (l == r) return true;
        int m = (l+r)/2;
        return (r-l)%2 ? odd[m] > (r-l)/2 : even[m] >= (r-l)/2;
    }
};
