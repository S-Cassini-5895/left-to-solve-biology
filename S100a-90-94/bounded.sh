#!/usr/bin/env bash
# Replay two small proofs on one logical CPU each, with explicit resource caps.
set -euo pipefail
cd "$(dirname "$0")"
cpu=${1:-$(awk '/^Cpus_allowed_list/{print $2}' /proc/self/status|cut -d, -f1|cut -d- -f1)}
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
echo "CPU $cpu, AS limit 2147483648, time limit 600 seconds per run"
for name in component/from_k compact;do
    g++ -O3 -std=c++20 -march=native "$name.cpp" -o "$d/proof"
    python3 timecheck.py timeout 600 taskset -c "$cpu" prlimit --as=2147483648 --cpu=600 -- "$d/proof" >"$d/out"
    if [[ $name == compact ]];then cmp records/compact.log "$d/out";else cmp component/from_k.log "$d/out";fi
    echo "PASS $name"
done
