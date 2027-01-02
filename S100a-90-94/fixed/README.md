# Positive controls for the fixed-Q verifier

Run `python3 test.py PATH/TO/fifty.cpp` with GCC and Python 3. The harness uses the assignment part of the supplied source. It restricts each branch to the exact known placement and requires a complete matching leaf. A missing placement fails the check. The build enables undefined-behavior sanitization and standard library assertions.

The input comprises 133 injective 100-site walks. Each line of walks.txt gives 99 unit moves from the origin, with U increasing y. The script translates each tight H box to the origin and constructs the prescribed Q and all 77 retained positions separately. The first 131 walks come from our Rounds 90–94 controls. The last two were constructed in this audit for the dense 5 × 13 and 8 × 8 boxes. Applying four axial images for rectangles and eight symmetries for squares gives 664 tests across all nine boxes. Both checkerboard phases are represented except for 5 × 13, where these controls cover phase zero.

This tests preservation of actual placements by the fixed-Q sequence filters. The walks have lower scores and enter directly at the assignment stage. The test does not exercise the score cutoff or establish completeness of the geometry enumeration.
