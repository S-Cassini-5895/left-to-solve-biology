#!/bin/sh
# From any working directory. Logs stay small. Transient binary files stay local.
set -eu
src=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
: "${CXX:=g++}" "${OMP_NUM_THREADS:=2}"
export OMP_NUM_THREADS
python3 "$src/subset.py" > subset.cpp
"$CXX" -O3 -std=c++20 -march=native -Wall -Wextra -fopenmp subset.cpp -o subset
"$CXX" -O3 -std=c++20 -march=native -Wall -Wextra "$src/ties.cpp" -o ties
for p in 0 1
do
    ./subset "$p" tied.bin blank.bin > phase.log 2>progress
    cmp "$src/phase$p.log" phase.log
    tail -1 phase.log
    ./ties "$p" phase.log tied.bin blank.bin > check.log
    cmp "$src/check$p.log" check.log
    cat check.log
done
