#include <bits/stdc++.h>
using namespace std;
using i128 = __int128;

// Fraction(-2,4) represents -1/2. Finite ratios only. Both cross products
// and absolute values must fit signed i128. O(log max(|num|,|den|)) time, O(1) space.
struct Fraction {
    i128 num, den;
    Fraction(i128 _num = 0, i128 _den = 1) : num(_num), den(_den) {
        normalize();
    }
    void normalize() {
        assert(den != 0);
        i128 g = gcd(num, den);

        if (g)
            num /= g, den /= g;

        if (den < 0) {
            den *= -1;
            num *= -1;
        }
    }
    bool operator<(Fraction const& other) const {
        return this->num * other.den < this->den * other.num;
    }
};
