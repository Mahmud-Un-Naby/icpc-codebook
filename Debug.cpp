#include <bits/stdc++.h>
using namespace std;

// Paste this block above work(). Compile with -DLOCAL to enable it.
// dbg(i, a, edges); dcheck(0 <= i && i < n);  Keep arguments side-effect free.
#ifdef LOCAL
namespace local_debug {
template<class T, class = void> struct Printable : false_type {};
template<class T> struct Printable<T, void_t<decltype(cerr << declval<const T&>())>>
    : true_type {};

template<class T> void show(const T& x);
template<class A, class B> void show(const pair<A, B>& p) {
    cerr << '('; show(p.first); cerr << ", "; show(p.second); cerr << ')';
}

template<class T> void show(const T& x) {
    if constexpr (is_same_v<T, __int128> || is_same_v<T, __uint128_t>) {
        __uint128_t v = x;
        if constexpr (is_signed_v<T>) {
            if (x < 0) cerr << '-', v = 0 - v;
        }
        string digits;
        do {
            digits += char('0' + v % 10);
            v /= 10;
        } while (v);
        cerr << string(digits.rbegin(), digits.rend());
    } else if constexpr (is_array_v<T> && is_same_v<remove_extent_t<T>, char>) {
        for (char c : x) { // fixed buffers may have no terminating zero
            if (!c) break;
            cerr << c;
        }
    } else if constexpr (Printable<T>::value && !is_array_v<T>) {
        cerr << x;
    } else {
        cerr << '{';
        const char* sep = "";
        for (const auto& item : x) {
            cerr << sep;
            show(item);
            sep = ", ";
        }
        cerr << '}';
    }
}

template<class... T> void log(int line, const char* names, const T&... xs) {
    cerr << "L" << line << " [" << names << "]";
    ((cerr << "  ", show(xs)), ...);
    cerr << '\n';
}
}
#define dbg(...) local_debug::log(__LINE__, #__VA_ARGS__, __VA_ARGS__)
#define dcheck(...) assert((__VA_ARGS__))
#else
#define dbg(...) ((void)0)
#define dcheck(...) ((void)0)
#endif

// Demo. Only the answer goes to stdout.
#if __INCLUDE_LEVEL__ == 0
int main() {
    vector<int> a = {7, -2, 4};
    int l = 1, r = 3;
    dcheck(0 <= l && l <= r && r <= (int)a.size());
    dbg(make_pair(l, r), a);
    cout << accumulate(a.begin() + l, a.begin() + r, 0LL) << '\n';
}
#endif
