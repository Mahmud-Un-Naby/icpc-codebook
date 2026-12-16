#ifndef ICPC_MINT_CPP
#define ICPC_MINT_CPP
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// O(1) arithmetic and memory. Division uses Fermat and takes O(log MOD).
// Use a prime modulus and a nonzero denominator for division.
template<i64 MOD>
struct Mint {
    static_assert(0 < MOD && MOD < (1 << 30));

    i64 value;

    Mint(long long x = 0) {
        value = (i64)(x % MOD);
        if (value < 0) value += MOD;
    }

    explicit operator i64() const {
        return value;
    }

    Mint operator-() const {
        return Mint(-value);
    }

    Mint& operator+=(const Mint& other) {
        value += other.value;
        if (value >= MOD) value -= MOD;
        return *this;
    }

    Mint& operator-=(const Mint& other) {
        value -= other.value;
        if (value < 0) value += MOD;
        return *this;
    }

    Mint& operator*=(const Mint& other) {
        value = (i64)(1LL * value * other.value % MOD);
        return *this;
    }

    Mint pow(long long exponent) const {
        assert(exponent >= 0);
        Mint base = *this;
        Mint result = 1;

        while (exponent > 0) {
            if (exponent & 1) result *= base;
            base *= base;
            exponent >>= 1;
        }
        return result;
    }

    // MOD must be prime, and value must be non-zero.
    Mint inverse() const {
        assert(value != 0);
        return pow(MOD - 2);
    }

    Mint& operator/=(const Mint& other) {
        return *this *= other.inverse();
    }

    friend Mint operator+(Mint left, const Mint& right) {
        return left += right;
    }

    friend Mint operator-(Mint left, const Mint& right) {
        return left -= right;
    }

    friend Mint operator*(Mint left, const Mint& right) {
        return left *= right;
    }

    friend Mint operator/(Mint left, const Mint& right) {
        return left /= right;
    }

    friend bool operator==(const Mint& left, const Mint& right) {
        return left.value == right.value;
    }

    friend bool operator!=(const Mint& left, const Mint& right) {
        return !(left == right);
    }

    friend istream& operator>>(istream& in, Mint& number) {
        long long x;
        if (in >> x) number = Mint(x);
        return in;
    }

    friend ostream& operator<<(ostream& out, const Mint& number) {
        return out << number.value;
    }
};

// Example:
// constexpr i64 MOD = 998244353;
// using mint = Mint<MOD>;

#endif
