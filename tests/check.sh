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
