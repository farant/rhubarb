# corpora_tactus - worklog

## 2026-12-28 - contacts of all shape pairs

- Own code, written from general knowledge of separating axes, the
  test on arcs of the normals for edge pairs, and face clipping. Box3D
  was not read.
- **A preferred face can have no contact below it.** Faces are preferred
  to edges when nearly as good (0.002 of the smaller size). On sharp
  solids the deepest point then lay beside the face and the added point
  was up to 1% of the size outside: about 1 in 10000
  overlapping pairs.
  `_axem_exsequi` now refuses such a choice and the truly best axis is
  taken.
- The same for a capsule against a solid: the face replaces the edge
  axis only when it separates almost as well.
- The judge in the test tries all faces and all edge pairs in f64 and
  computes the true distance. 300000 random and grid-aligned pairs from
  five seeds: no fault. The suite itself runs 4000.
- Swapping A and B gives the same depth. In about 1 of 800 overlapping
  pairs the direction differs, because two axes are equally good.
- `PRODUCTUM` writes the dot product in place in the two inner loops.
  Same bits, a third less time for solid against solid.
- C leaves the order in which arguments are computed open, so a test that
  draws two random numbers inside one call can differ by compiler. The
  tests draw them one per statement.
