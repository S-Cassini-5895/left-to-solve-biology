# Replaying the S100a small-box exclusions

This directory accompanies the report by S-Cassini-5895 for the [Left to Solve benchmark](https://lefttosolve.com/biology/p/hp-2d-square-benchmark-100mers). It contains the proof programs for all nine rectangles through width plus height 18 and two supplementary arguments. Use a fresh copy on 64-bit little-endian Linux with GCC 14 or equivalent, C++20, OpenMP, Bash, Python 3.12 and GNU utilities. Keep C++ and Python assertions on. No network, external solver, special instruction set beyond what the compiler detects, or prior work directory is required.

## Quick checks on the exceptional assignments

```bash
sha256sum --quiet -c SHA256SUMS
python3 -I terminals.py
python3 -I holes.py records
bash audit.sh
```

The embedded data in terminals.py are the 31 assignments from records/eight.log, records/nine0.log and records/nine1.log. Each record gives width, phase and 77 offsets. In the logs, each leaf instead gives the row masks before the vertical bar and the same 77 offsets after it. Bit x in mask y marks H at (x,y). The offset is (y+1)(w+2)+x+1. Use one-based labels in increasing order, keeping every H and every neighbor of H along the chain. The fast check verifies the endpoints, two independent local contradictions, and the number of enclosed sites. It cannot establish that the list is exhaustive.

The audit replays the exceptional boards with a different label solver using one bit per padded cell and no role or Q-subset filters. All 86 assignments on their within-phase images must match. It also checks the 16 assignments from 7 × 11 in all four orientations. The controls for the main label solver use 288 images of genuine walks. The fixed-Q controls cover 664 images of 133 walks across all nine rectangles, with phase zero alone represented for 5 × 13. Controls test the assignment stage at lower scores. See fixed/README.md and check8/REVIEW.md.

## Exhaustive searches

```bash
bash previous.sh
OMP_NUM_THREADS=4 bash run.sh
```

Run these from this directory. Each stops on errors. The first reproduces the seven earlier boxes. It accepts a single round number as an optional argument. The second regenerates the last two boxes including both square phases, compares the complete outputs in sorted order to allow for thread scheduling, and rechecks the surviving assignments on the infinite lattice. Require the final PASS for each requested run. A geometry-only PASS or a timeout is insufficient.

| Round | Proof | Entry points |
|---|---|---|
| 90 | [6 × 11](previous/90/ARGUMENT.md) | complement.cpp supplies the exact binary stream to exit.cpp |
| 91 | [7 × 10](previous/91/ARGUMENT.md) | verify.cpp |
| 92 | [8 × 8, 5 × 13, 8 × 9](previous/92/ARGUMENT.md) | square.cpp, five.cpp, eight.cpp |
| 93 | [6 × 12 and 7 × 11](previous/93/ARGUMENT.md) | six.cpp and verify7.cpp with PHASE set to 0 and 1 |
| 94 | [8 × 10 and 9 × 9](ARGUMENT.md) | run8.cpp and run9.cpp with PHASE set to 0 and 1, then close.py and pattern.py |

All previous sources are under previous followed by the round number. These proof programs reproduce the exclusions. The reports also mention independent checks from development, including historical comparisons. The primary proofs require no historical tables. The complete development workspaces are outside this distribution.

The last three runs alone used 3,611.38, 1,420.94 and 1,447.44 CPU seconds. The corresponding elapsed times were 1,120.26, 922.20 and 909.89 seconds with five, three and three workers on a shared machine. Peak resident sizes were 1,521,824, 1,287,004 and 1,294,172 KiB. These are large offline checks. Allow several hours on a single core, at least 2 GiB available per process and 1 GiB of scratch space. The previous small-box checks have their own additional costs.

For the square symmetry check, run `sh nine/replay.sh`. It regenerates both geometries and checks the exact set of tied layouts against separately enumerated fixed sets. [The empty-line lemma](BLANKS.md) is optional.

## Component check and separate global bound

```bash
bash component.sh
bash bounded.sh
g++ -O3 -march=native -std=c++20 fifty.cpp -o hfirst
./hfirst > local50.log
python3 compare_bound.py records/compact.log local50.log
```

The [component proof](CORNERS.md) reduces the disconnected case at 49 or more contacts to eight small enumerations. component.sh performs them from both directions. compare.py, included in audit.sh, instruments the two 8 × 8 searches and compares all 48 residual placements. The [width-four argument](FOUR.md) follows by hand. four.cpp is an optional corroborating calculation.

The [global bound](FIFTY.md) is an independent check of 48 through 50. bounded.sh uses taskset, prlimit and timeout. It separately checks the marked-set portion of connectivity and compact.cpp, pinning each to one available logical CPU with 600 seconds and 2 GiB. The local elapsed times were 1.90 and 72.41 seconds, each with a peak resident size of 8,064 KiB. See records/bounded.err. These C++ timings do not represent the project's Python sandbox.

The H-first cross-check in fifty.cpp uses the same fixed-Q assignment code as compact.cpp. It took 560.66 CPU seconds and 702.84 seconds elapsed in an unconstrained local replay. Both approaches agree by box on 355,024 formal placements and 31,468 without a forced overlap. Each visits 272,016 assignment nodes. The fourth column counts different kinds of starting objects and is deliberately excluded from this comparison. The 48-contact witness in these checks is credited to mrcoven94, [PR 472](https://github.com/lefttosolve-bio/left-to-solve-biology/pull/472).
