#include "Mint.cpp"

// Binomial Coefficients (1079). Prime MOD, 0 <= n <= bound < MOD.
// Combinations<1000000007> c(1000000); c.C(8,3) == 56;
// O(bound + log MOD) setup, O(bound) space, O(1) per query.
template<i64 MOD>
struct Combinations {
    using mint = Mint<MOD>;
    vector<mint> fact, inv_fact;
    Combinations(int bound) : fact(bound+1), inv_fact(bound+1) {
        assert(bound < MOD);
        fact[0] = 1;
        for (int i = 1; i <= bound; i++) fact[i] = fact[i-1] * i;
        inv_fact[bound] = fact[bound].inverse();
        for (int i = bound; i; i--) inv_fact[i-1] = inv_fact[i] * i;
    }
    mint C(int n, int k) const {
        if (k < 0 || k > n) return 0;
        assert(n < (int)fact.size());
        return fact[n] * inv_fact[k] * inv_fact[n-k];
    }
};
