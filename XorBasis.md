# Range XOR basis

Use [XorBasis.cpp](XorBasis.cpp) to ask whether **some subset** of the values at indices `[l, r]` has XOR `x`. The indices are zero-based and inclusive. The selected indices may have gaps.

## Queries in any order

Copy `IndexedXorBasis` and `RangeXorBasis` with the standard includes. The array is static.

```cpp
vector<int> a = {6, 5, 6};
RangeXorBasis b(a);
b.contains(1, 1, 3); // false, only 5 is available
b.contains(1, 2, 3); // true, 5 ^ 6 = 3
b.contains(2, 2, 3); // false, only 6 is available
b.maximum(1, 2);     // 6
b.rank(1, 2);        // 2 independent pivots
```

## Why swap both the value and its position?

A pivot's tag `pos[i]` is the smallest index used to form it. For two values with the same highest bit, keep the one with the **larger tag**. XOR it into the older value and continue inserting the result with the older tag.

This preserves every suffix. If both values qualify for a given `l`, replacing one by their XOR preserves their span. If only the newer one qualifies, it stays available unchanged. If neither qualifies, both tags stay below `l`.

| After inserting | Pivot at bit 2 (value, tag) | Pivot at bit 1 (value, tag) |
| --- | --- | --- |
| 6 at index 0 | (6, 0) | empty |
| 5 at index 1 | (5, 1) | (3, 0) |
| 6 at index 2 | (6, 2) | (3, 1) |

The last 6 adds no rank, but now 3 can be formed using only indices 1 and 2. **Insert even linearly dependent values.** To query, take the basis saved just after index `r` and use only pivots with `pos[i] >= l`. If the highest remaining bit of the target lacks an eligible pivot, lower pivots cannot cancel it.

## Save memory when queries are known in advance

Copy just `IndexedXorBasis` and group queries by right endpoint. Each bucket holds triples `(l, x, id)` so answers come back in input order.

```cpp
vector<vector<tuple<int, uint64_t, int>>> at(n);
for (int id = 0; id < q; id++) {
    int l, r;
    uint64_t x;
    cin >> l >> r >> x;
    at[r].emplace_back(l, x, id);
}
IndexedXorBasis b;
vector<int> ans(q);
for (int r = 0; r < n; r++) {
    b.insert(a[r], r);
    for (auto [l, x, id] : at[r]) ans[id] = b.contains(l, x);
}
```

Both methods take $O(64(n+q))$ time. Saving all prefixes costs about 146 MiB at $n=200000$. The sweep keeps one 768-byte basis on a system with 32-bit `int`, plus the buckets and answers.

## Variations

- **Nonempty subset.** Zero is always reachable by the empty subset. A nonempty subset reaches zero iff `b.rank(l, r) < r - l + 1` for the static version.
- **Counting.** With length $m$ and rank $k$, there are $2^k$ distinct XORs. Each reachable target has $2^{m-k}$ subsets including the empty subset when the target is zero. Use modular powers if required.
- **Maximize with a seed.** `b.maximum(l, r, x)` maximizes `x ^ subset_xor` using unsigned 64-bit ordering.
