#!/usr/bin/env bash
# Replay the other seven boxes. Use 'bash previous.sh 90' etc. to separate the runs.
set -euo pipefail
cd "$(dirname "$0")"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
compile(){ g++ -O3 -march=native -std=c++20 "$@"; }
run(){ compile "previous/$1/$2.cpp" -o "$d/test"; "$d/test"; }
case ${1:-all} in 90|91|92|93|all) ;; *) exit 2;; esac
for r in 90 91 92 93; do
    if [[ ${1:-all} != all && "${1:-all}" != "$r" ]];then continue;fi
    case $r in
    90)
       compile previous/90/complement.cpp -o "$d/gen"
       compile previous/90/exit.cpp -o "$d/exit"
       "$d/gen" "$d/k.bin"
       printf '%s  %s\n' 8f061bbc30f99f20e4fc826e12be0d38a59fd308bdb82660248b3a02330ef78a "$d/k.bin" | sha256sum -c - --quiet
       "$d/exit" word.txt "$d/k.bin"
       ;;
    91) run 91 verify ;;
    92) run 92 square; run 92 five; run 92 eight ;;
    93)
       run 93 six
       for p in 0 1;do
          compile -DPHASE="$p" previous/93/verify7.cpp -o "$d/test"
          "$d/test"
       done
       ;;
    esac
    echo "PASS round $r"
done
