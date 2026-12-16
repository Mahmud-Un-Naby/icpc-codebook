#include "Mint.cpp"

// convolution({1,2},{3,4}) gives {3,10,8} modulo 998244353.
// O(N log N) time and O(N) storage for padded power of two N <= 2^23.
using Z = Mint<998244353>;
void ntt(vector<Z>& a, bool inverse) {
    int n = a.size();
    assert(n > 0 && !(n & (n-1)) && n <= (1 << 23));
    for (int i = 1, j = 0; i < n; i++) {
        int b = n >> 1;
        while (j & b) j ^= b, b >>= 1;
        j ^= b;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        Z root = Z(3).pow(998244352 / len);
        if (inverse) root = root.inverse();
        for (int i = 0; i < n; i += len) {
            Z w = 1;
            for (int j = i; j < i + len/2; j++) {
                Z u = a[j], v = a[j + len/2] * w;
                a[j] = u + v;
                a[j + len/2] = u - v;
                w *= root;
            }
        }
    }
    if (inverse) {
        Z inv = Z(n).inverse();
        for (Z& x : a) x *= inv;
    }
}
vector<Z> convolution(vector<Z> a, vector<Z> b) {
    if (a.empty() || b.empty()) return {};
    int len = a.size()+b.size()-1, n = 1;
    assert(len <= (1 << 23));
    while (n < len) n <<= 1;
    a.resize(n);
    b.resize(n);
    ntt(a,false);
    ntt(b,false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    ntt(a,true);
    a.resize(len);
    return a;
}
