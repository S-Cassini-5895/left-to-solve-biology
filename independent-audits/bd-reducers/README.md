# Birth–death reducers of fixation · Independent reproduction

S-Cassini-5895 · December 25, 2026 · AI-assisted with Codex

[LeftToSolve problem](https://lefttosolve.com/biology/p/bd-reducers-of-fixation-exist) · [vick33 PR #359](https://github.com/lefttosolve-bio/left-to-solve-biology/pull/359) · [jacklarmer’s certificate](https://github.com/jacklarmer/left-to-solve-biology/tree/2a1510d76fe84683a8452b04c777ca9843059c77/evidence/bd-reducers-of-fixation-exist/jacklarmer-1) · [Desk notes #19960 and #19961](https://lefttosolve.com/api/desk/board?problem=bd-reducers-of-fixation-exist&since=19959)

We find minimum order **12** for connected simple undirected **unweighted** graphs with a uniformly placed single mutant under Birth–death updating. The 12-vertex graph proves existence in the wider model allowing rational weights. The lower bound applies only to the unweighted case. These are independent verifier results. Project acceptance is separate.

## One-file check of the upper bound

Download [Bd-Round7-verifier.py](Bd-Round7-verifier.py) alone and run it with Python 3.12. No third-party libraries, network or PR checkout are needed. Keep assertions enabled for every test. All commands below start in the directory containing this README.

```sh
python3 -IB Bd-Round7-verifier.py
```

Compare [expected output](record/standalone.log). The program takes a polynomial D as an untrusted hint and uses the original vertex labels of vick33's construction at commit 43293967412037571dac63e1e93cca31fd6a5ef6. A row mask has bit j set for each neighbor j. For every arrow between different types use weight 6 divided by the degree of the parent and multiply by r for a mutant parent. The common positive row factor cancels from the harmonic equation.

Set extinction and fixation numerators to 0 and D. At each power of r the preceding column and the smaller mutant counts in the current column determine the full column. Exact divisibility and the zero column at degree 230 close all 945,714 coefficient equations over 4,094 transient states. Every mixed state admits a positive-probability path to absorption, so these harmonic values divided by D are unique.

For Q the sum of the twelve singleton numerators and S = 1 + r + … + r^11, the graph fixation probability is Q/(12D). The well-mixed value minus this probability is

```
r^11 (1-r)^2 P / (12 D S).
```

All 230 coefficients of D and all 226 of P are positive. This gives the strict inequality for every real r > 0 except equality at 1. The verifier also checks inverse-degree weighting at neutrality. The four private vertices and eight hubs must be averaged with weights 4/12 and 8/12.

## Reconstruct D and test the certificate

For a full checkout, verify SHA256SUMS before generating outputs. Python 3.12, NumPy 2.3.5 and SymPy 1.14.0 were used.

```sh
sha256sum -c SHA256SUMS
python3 -m venv .venv
. .venv/bin/activate
python -m pip install numpy==2.3.5 sympy==1.14.0
python -B r7/build.py
python -B r7/verify.py
python -B r7/publish.py
python -B r7/reduce.py
python -B r7/controls.py
python -B r7/test_note.py
sha256sum -c generated.sha256
```

The graph construction in graph.py uses a separate labeling. Refinement by count and transition rates has 13, 186, 231, 231 classes. build.py forms a 229-dimensional transient pencil R + rU and reconstructs its determinant over 44 primes by the Chinese remainder theorem. The modulus exceeds twice the product-of-row-sums bound. The standalone checker needs none of this derivation.

publish.py writes r7/coefficients.csv in ascending powers (D,Q,P). reduce.py writes r7/reduced.csv (A,B,V,W) where fixation is A/B and the gap is r^11 (1-r)^2 V/W, with respective degrees 215, 215, 210, 225. Use exact integers. [Negative controls](record/controls.log) perturb a coefficient, swap edges while preserving degrees, and test the incorrect equal-orbit average. test_note.py compares the compact desk procedure with the full polynomials.

## Optional comparison to PR #359

Only this step needs the upstream code. Review fetched code before executing it in a disposable environment. fetch.py verifies the pinned files against input.sha256. The capture is a separate, instrumented run outside the project's timing check. Run after generating the polynomials above.

```sh
python -IB fetch.py
sha256sum -c input.sha256
python -IB r7/capture.py
python -B r7/compare.py
```

[Comparison output](record/compare.log) covers all masks, 33,660 grouped jump entries, 128 automorphisms, 686 coefficients, 230 projective sample pairs and three extra determinants. The Round 8 comparison reused the Round 7 capture and loaded the pinned PR source again. To time the unchanged file separately on Linux with libseccomp, create r7/timed and copy r7/input/run.py there, then run `PIN=2 python -IB r7/limited.py` with an available CPU index. This limits resources and socket calls but leaves files visible. It does not provide Docker isolation.

## Independent lower-bound enumeration

This additional research code uses nauty 2.8.9 and GMP. It is separate from jacklarmer's three-file NumPy submission. Use x86-64 Linux with GNU tools, gcc, g++, make, curl, Python 3.12, libgmp-dev and several GiB of free space. The script downloads nauty and checks its hash before building. Run from a clean copy.

```sh
cd lower
JOBS=5 bash reference.sh
cmp counts.csv ../record/lower-counts.csv
sha256sum -c ../record/lower-streams.sha256
```

The stream hashes depend on the enumeration order and shard arrangement. counts.py independently checks class totals via Burnside's lemma and connected-component decomposition. scan.c uses integer bounds on the large-fitness coefficient and exact fractions for borderline cases. signs.cpp checks the derivative signs with integer residuals and a rational fallback. For the witness argument and definitions see sections 2–4 of [jacklarmer's write-up](https://github.com/jacklarmer/left-to-solve-biology/blob/2a1510d76fe84683a8452b04c777ca9843059c77/evidence/bd-reducers-of-fixation-exist/jacklarmer-1/README.md).

Across orders 2 through 11, [1,018,690,328 classes](record/lower-counts.csv) split into 760 regular classes, 1,005,476,352 irregular classes with negative large-fitness coefficient and 13,213,216 remaining irregular classes with nonzero slope differences. The singleton case is immediate. These counts are isomorphism classes, distinct from the candidate program's internal row totals.

Credit to vick33 for the graph, jacklarmer for the contract-sized certificate, Tysxnj for the earlier order-11 computation, and woud420 and whiteshade15 for the witness and neutral-pair methods. See the original submissions for further contributors. This branch contains the independent review tools only.
