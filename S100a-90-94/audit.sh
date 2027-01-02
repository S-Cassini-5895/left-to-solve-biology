#!/usr/bin/env bash
# Checks on the stored exceptional layouts, positive controls and implementation.
set -euo pipefail
cd "$(dirname "$0")"
src=$PWD
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
export PYTHONDONTWRITEBYTECODE=1
python3 terminals.py
python3 holes.py records
python3 compare.py component
python3 compare_bound.py
cp records/{eight,nine0,nine1,round93}.log word.txt controls/positive*.txt "$d"
cd "$d"
python3 "$src/close.py" >close.log
cmp "$src/records/close.log" close.log
grep CLOSED close.log
python3 "$src/pattern.py"
python3 "$src/diagram.py"
cmp "$src/detour.svg" detour.svg
cmp "$src/nine.cpp" "$src/nine/nine.cpp"
flags=(-std=c++20 -march=native -O3)
for v in 80 90 91;do
    w=${v:0:1};p=${v:1}
    g++ "${flags[@]}" -DWIDTH="$w" -DPHASE="$p" "$src/probe.cpp" -o "probe$v"
    python3 "$src/controls/planted.py" "$w" "$p" "./probe$v"
done
g++ "${flags[@]}" "$src/direct.cpp" -o direct
python3 "$src/replay_leaves.py" ./direct
bash "$src/check8/replay.sh" "$src"
python3 "$src/fixed/test.py" "$src/fifty.cpp"
echo 'PASS recorded outputs and assignment controls'
