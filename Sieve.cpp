#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Counting Coprime Pairs (2417). Call fill_spf(); mobius(); once, in order.
// O(N log log N) time, O(N) memory. factor_small(x) O(log x), coprime_pairs O(N log N + n).
const int N = 1e6 + 1;
int spf[N], mob[N], phi[N];

void fill_spf() {
    for(int i = 2; i * i < N; i++) {
        if(spf[i]) continue;
        spf[i] = i;
        for(int j = i * i; j < N; j += i) {
            if(!spf[j])
                spf[j] = i;
        }
    }
}

void mobius() {
    phi[1] = mob[1] = 1;
    for(int i = 2; i < N; i++) {
        if(!spf[i])
            spf[i] = i;
        int q = i / spf[i];
        phi[i] = phi[q] * (spf[i] - (spf[q] != spf[i]));
        if(spf[q] == spf[i])
            mob[i] = 0;
        else
            mob[i] = -1 * mob[i / spf[i]];
    }
}
// Positive values < N only. Repeated factors included.
vector<int> factor_small(int x) {
    vector<int> f;
    while (x > 1) {
        f.push_back(spf[x]);
        x /= spf[x];
    }
    return f;
}

i64 coprime_pairs(const vector<int>& a) {
    vector<int> freq(N);
    for (int x : a) freq[x]++;
    i64 ans = 0;
    for(int i = 1; i < N; i++) {
        if(!mob[i]) continue;
        i64 d = 0;
        for(int j = i; j < N; j += i) {
            d += freq[j];
        }
        ans += d * (d - 1) / 2 * mob[i];
    }
    return ans;
}
