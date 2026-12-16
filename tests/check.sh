#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
flags=(-std=gnu++17 -Wall -Wextra -O2 -D_GLIBCXX_ASSERTIONS)
g++ "${flags[@]}" tests/check.cpp -o build/check
build/check
g++ "${flags[@]}" HLD.cpp -o build/hld
result=$(build/hld <<'INPUT'
5 6
-3 -5 -9 -2 -8
1 2
1 3
2 4
2 5
2 4 3
2 5 5
1 4 -12
2 4 3
1 1 7
2 5 3
INPUT
)
[[ $(xargs <<<"$result") == "-2 -8 -3 7" ]]
echo "HLD passed"

g++ "${flags[@]}" tests/centroid.cpp -o build/centroid-check
build/centroid-check
g++ "${flags[@]}" Centroid-Decomposition.cpp -o build/centroid
result=$(build/centroid <<'INPUT'
5 2
1 2
2 3
3 4
3 5
INPUT
)
[[ "$result" == 4 ]]
echo "Centroid driver passed"

g++ "${flags[@]}" DigitDP.cpp -o build/digit
[[ $(build/digit <<<"123 321") == 171 ]]
g++ "${flags[@]}" Stress.cpp -o build/stress
build/stress 2220 > build/stress.out
[[ ! -s build/stress.out ]]

# The practice bug must produce a replayable input and a failing exit status.
g++ "${flags[@]}" -DDEMO_BUG Stress.cpp -o build/demo
status=0
build/demo 2220 > build/demo.in 2> build/demo.log || status=$?
[[ $status == 1 && $(cat build/demo.in) == "0 0" ]]
grep -Fq 'seed=2220 test=0 got=0 expected=1' build/demo.log
[[ $(build/digit < build/demo.in) == 1 ]]
echo "Digit DP and mismatch replay passed"

g++ "${flags[@]}" -DLOCAL -D_GLIBCXX_DEBUG tests/debug.cpp -o build/debug-local
[[ $(build/debug-local 2> build/debug.log) == answer ]]
grep -Fq '[a, x]  {(1, {(2, 3), (4, 5)})}  -1267650600228229401496703205376' build/debug.log
grep -Fq '[buf, raw]  abc  {1, 2}' build/debug.log
g++ "${flags[@]}" tests/debug.cpp -o build/debug-release
[[ $(build/debug-release 2> build/release.log) == answer ]]
[[ ! -s build/release.log ]]
echo "Debug helpers passed"
