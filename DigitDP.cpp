#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Count nonnegative integers in [l,r]. Edit the examples below the core.
// State starts at 0. step(state, digit, started) returns -1 to reject,
// otherwise a state in [0, states). accept(state) tests the finished number.
// D digits and S states cost O(10 * D * S) time and O(D * S) space.
template<class Step, class Accept>
uint64_t digit_dp(i64 l, i64 r, int states, Step step, Accept accept) {
    if (l > r || r < 0) return 0;
    assert(states > 0);

    auto up_to = [&](i64 x) -> uint64_t {
        string s = to_string(x);
        int n = s.size();
        vector dp(n, vector<uint64_t>(states, UINT64_MAX));

        auto dfs = [&](auto&& self, int i, int state, bool tight, bool started) -> uint64_t {
            if (i == n) return accept(state);
            // Only started, unrestricted prefixes can repeat with this state.
            bool memo = started && !tight;
            if (memo && dp[i][state] != UINT64_MAX) return dp[i][state];

            int hi = tight ? s[i] - '0' : 9;
            uint64_t ans = 0;
            for (int d = 0; d <= hi; d++) {
                bool same = tight && d == hi;
                // Skip padding. The number zero still gets one real digit.
                if (!started && d == 0 && i + 1 < n) {
                    ans += self(self, i + 1, 0, same, false);
                    continue;
                }
                int next = step(state, d, started);
                if (next == -1) continue;
                assert(0 <= next && next < states);
                ans += self(self, i + 1, next, same, true);
            }
            if (memo) dp[i][state] = ans;
            return ans;
        };
        return dfs(dfs, 0, 0, true, false);
    };
    return up_to(r) - (l <= 0 ? 0 : up_to(l - 1));
}

// A. CSES Counting Numbers (2220). State = previous digit.
uint64_t count_numbers(i64 l, i64 r) {
    auto step = [](int prev, int d, bool started) {
        return started && prev == d ? -1 : d;
    };
    return digit_dp(l, r, 10, step, [](int) { return true; });
}

// B. Digit sum divisible by k, including zero. State = sum modulo k.
uint64_t count_digit_sum(i64 l, i64 r, int k) {
    assert(k > 0);
    if (k > 19 * 9) return l <= 0 && 0 <= r; // only zero has sum zero
    auto step = [k](int rem, int d, bool) { return (rem + d) % k; };
    return digit_dp(l, r, k, step, [](int rem) { return rem == 0; });
}

#if __INCLUDE_LEVEL__ == 0
void work() {
    i64 l, r;
    if (!(cin >> l >> r)) return;
    cout << count_numbers(l, r) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    work();
}
#endif
