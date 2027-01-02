#!/bin/sh
set -eu
src=$(CDPATH='' cd -- "$(dirname "$0")" && pwd)
: "${1:?supply the directory containing labels.hpp, grow.hpp, box8.hpp and word.txt}"
t=$(mktemp -d)
trap 'rm -rf -- "$t"' EXIT
g++ -std=c++20 -O2 -march=native -I"$1" "$src/check8.cpp" -o "$t/check8"
"$t/check8" "$1/word.txt" > "$t/result"
cmp "$src/check8.log" "$t/result"
cat "$t/result"
