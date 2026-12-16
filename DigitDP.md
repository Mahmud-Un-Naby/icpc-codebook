# Digit DP

[DigitDP.cpp](DigitDP.cpp) runs [CSES Counting Numbers](https://cses.fi/problemset/task/2220). Input `123 321` gives `171`. Keep the includes, `i64` and `digit_dp`. Copy one wrapper and change the call in `work()`.

## Three things to change

`digit_dp(l, r, states, step, accept)` counts nonnegative integers in the inclusive interval `[l,r]`. Every number starts in state 0.

1. Choose `states` so the current state remembers everything about the prefix that can affect the remaining digits.
2. In `step(state, d, started)`, return the new state in `[0, states)` or `-1` to reject this prefix. `started` says whether an earlier real digit exists.
3. In `accept(state)`, return a boolean for the completed number.

| Condition | States | Next state for digit `d` | Accept |
| --- | --- | --- | --- |
| A. No equal neighbors | 10 | Reject if `started && prev == d`, else store `d` | Always |
| B. Digit sum divisible by positive `k` | `k` | `(rem + d) % k` | `rem == 0` |
| Number divisible by positive `k` | `k` | `int((10LL * rem + d) % k)` | `rem == 0` |
| Contains a 7 | 2 | `seen || d == 7` | `seen` |

For multiple conditions, combine the states. With a previous digit and a sum remainder, store `prev * k + rem` in `10 * k` states. Recover the fields with `state / k` and `state % k`.

### Example C. All digits distinct

Bit `d` records whether digit `d` has appeared. The explicit `int` return type keeps rejection and the mask in the same type.

```cpp
uint64_t count_distinct(i64 l, i64 r) {
    auto step = [](int mask, int d, bool) -> int {
        if (mask >> d & 1) return -1;
        return mask | (1 << d);
    };
    return digit_dp(l, r, 1 << 10, step, [](int) { return true; });
}
```

`count_distinct(98, 102) == 2` because only 98 and 102 qualify.

## What the core handles

- **Bounds.** Count through `r` and subtract the count through `l - 1` when `l > 0`. A tight prefix still matches the upper bound. Choosing a smaller digit frees every later position.
- **Leading zeros.** Under bound 321, the path `007` calls `step(0, 7, false)` once. The number zero calls `step(0, 0, false)` once. In 100, both zeros are real. Use `max(1LL, l)` for positive numbers only.
- **Memoization.** Only unrestricted, started prefixes reuse `dp[i][state]`. A tight prefix and an all-padding prefix each have only one possible history at position `i`. Each bound gets a fresh table.
- **Limits.** Signed 64-bit bounds have at most 19 digits. The result uses `uint64_t` because `[0, LLONG_MAX]` contains 2⁶³ numbers. With D digits, S states and constant-time transitions, budget O(10DS) time and O(DS) space. Check the product before combining states.

Use the [stress test](Stress.cpp) to compare a new condition against direct enumeration. Include `[0,0]`, single numbers, and ranges crossing a power of ten.
