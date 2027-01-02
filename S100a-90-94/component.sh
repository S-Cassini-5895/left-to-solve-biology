#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
src=$PWD
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
cp "$src/word.txt" .
cmp word.txt "$src/corners/word.txt"
for pair in component/groups corners/blocks;do
    python3 -B "$src/$pair.py" >out
    cmp out "$src/$pair.log"
done
for pair in component/from_k corners/footprints component/from_h;do
    g++ -O3 -march=native -std=c++20 "$src/$pair.cpp" -o proof
    python3 "$src/timecheck.py" ./proof >out
    cmp out "$src/$pair.log"
    cat out
done
echo 'PASS disconnected marked sets excluded at 49+'
