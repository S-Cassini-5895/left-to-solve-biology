#!/usr/bin/env bash
# Regenerate the three main logs, then check all complete retained placements.
set -euo pipefail
cd "$(dirname "$0")"
src=$PWD
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-1}
flags=(-march=native -O3 -std=c++20 -fopenmp)
for name in eight nine0 nine1;do
    if [[ $name == eight ]]; then
        g++ "${flags[@]}" run8.cpp -o "$d/$name"
    else
        g++ "${flags[@]}" -DPHASE="${name:4}" run9.cpp -o "$d/$name"
    fi
    python3 timecheck.py "$d/$name" word.txt > "$d/$name.log"
    diff -u <(LC_ALL=C sort "records/$name.log") <(LC_ALL=C sort "$d/$name.log")
    tail -1 "$d/$name.log"
done
cp word.txt records/round93.log "$d"
cd "$d"
python3 -B "$src/close.py"
python3 -B "$src/pattern.py"
echo 'PASS both tight H boxes excluded at 49+'
