# ICPC Dhaka Regional codebook

[Topic index and review checklist](PLAN.md) · [On-site debugging](Debugging.md) · [CSES Mathematics](CSESMath.md) · [Number theory](NumberTheory.md) · [Combinatorics](Combinatorics.md)

The templates target GNU C++17. Copy the snippet you need into a solution. Most files contain reusable functions or structs. [HLD](HLD.cpp) runs Path Queries II and [centroid decomposition](Centroid-Decomposition.cpp) runs Fixed-Length Paths I. The [centroid guide](Centroid-Decomposition.md) shows what to edit for pair counting and nearest-marked queries.

[Digit DP](DigitDP.cpp) runs Counting Numbers. The [adaptation guide](DigitDP.md) explains the state, transition and acceptance test for other digit restrictions. Practice [finding and replaying a counterexample](Debugging.md#find-a-counterexample-offline) with [Stress.cpp](Stress.cpp), or use [Debug.cpp](Debug.cpp) for local tracing with `-DLOCAL`.

### Before copying

- Local includes at the top of an entry show its dependencies. Copy each dependency once when submitting a single file.
- Indices start at zero. Segment tree ranges are half-open. The sparse table, Fenwick sums and [range XOR basis](XorBasis.md) include both endpoints. Divide-and-conquer DP uses one-based inclusive intervals.
- The four trees with updates below all define `SegTree`. The static [merge sort tree](MergeSortTree.cpp) defines `MergeSortTree`.
- Tree and graph templates use recursive DFS in several places. Check stack capacity for path-shaped inputs.
- Keep raw personal submissions in `cses/` locally. Only the adapted entries belong in the shared codebook.

| File | Update | Query |
| --- | --- | --- |
| [Iterative](SegTree.cpp) | Assign a point | Maximum |
| [Recursive](SegTreeRecursive.cpp) | Assign a point | Sum |
| [Recursive chmax](SegTreeChmax.cpp) | Raise a point if larger | Maximum, initially zero |
| [Lazy](SegTreeLazy.cpp) | Add to or assign a range | Sum |
| [Merge sort tree](MergeSortTree.cpp) | Static | Count by value or find the kth smallest |

For `MergeSortTree st(a);`, index ranges are half-open and value bounds are inclusive.

```cpp
st.count_less(l, r, x);         // a[i] < x
st.count_leq(l, r, x);          // a[i] <= x
(r - l) - st.count_leq(l, r, x); // a[i] > x
st.query(l, r, lo, hi);         // lo <= a[i] <= hi
st.kth(l, r, 1);                // smallest value in a nonempty range
```

### Run checks

Run `bash tests/check.sh` in this directory with GCC installed. The script builds into the ignored `build/` directory. It runs [deterministic and randomized comparisons](tests/check.cpp), [centroid tests](tests/centroid.cpp) including 200,000-node trees, and the standalone solution drivers. It also checks the stress tester's failure and replay behavior and [debug logging](tests/debug.cpp) with and without `-DLOCAL`. Use the team checklist for practice and final selection.
