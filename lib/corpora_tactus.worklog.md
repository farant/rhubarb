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

## 2026-12-28 - faster, with the same bits

- One corner of the other solid bounds the separation of every face from
  above, so most faces need one product instead of twenty. An edge axis
  lies between the normals of its two faces, so the same bound rules out
  edges; only edges that could beat the best face matter. Rock against
  rock (20 corners): 31 to 2.7 us on the Alienware under load, box
  against box 4.3 to 1.5.
- Sphere or capsule against a solid: any direction gives a lower bound of
  the distance to each edge. Two guesses are enough to leave a few edges.
- `corpora_tactus_tarde` (private header) skips nothing. The test
  compares both on every random pair; 300000 pairs, no difference.
- `corpora_vector_interna.h` holds static copies of the small vector
  functions. Calls across files cannot be inlined, and that alone cost a
  third of the time.
- Two capsules whose centre lines almost cross got a direction that was
  slightly off (1 of 300000): the difference of two nearly equal points
  is noise. The product of the two directions is used there now.

## 2026-12-29 - four numbers at once, same bits

- Coordinates of corners, normals and edges now lie in separate arrays
  (`Acies`), filled up to a multiple of four with the last one repeated.
  `corpora_quaterna_interna.h` works on four at once: SSE2 on x86-64,
  plain C elsewhere. Each lane is the old formula in the old order.
- MSVC does not vectorize loops over arrays that are members of a
  structure (reason 1200), so the layout alone gained nothing. Asking for
  the instructions did.
- Which face or edge drops out cannot be predicted, so those tests are
  done without branches; only the survivors are looked at.
- A minimum over four lanes may pick -0 where the old loop had +0. The
  index search takes the first equal value, as before.
- 2989 pairs (500 rocks in a heap), Alienware, one thread, best of 60
  passes, other work running: 2.31 to 1.41 ms.

## 2026-12-29 - NEON branch, and unused helpers

The first version fell back to plain C on every Mac. The private header
now has three branches: SSE2, NEON (arm64), plain C. `vminq_f32` is not
used: between +0 and -0 it always picks -0, while the other branches do
`a < b ? a : b`. Helpers that only some files use carry a GNU `unused`
attribute (clang -Wunused-function counts static functions in headers;
MSVC says nothing, so only the Mac build shows it).

## 2026-12-29 - the padding slots compete too

First four-at-a-time version had a real fault: `_facies_parare` added the
placement's offset to the plane distances of the true faces only, not to
the padding up to a multiple of four. `_limites_ponere` takes the maximum
over whole groups, so with a face count not divisible by four a padding
slot could win and become the "best face". 1 of 40,000 random contacts
came out different; every rock and box scene had agreed.

Found by section `fortuita` (reversed order, one disagreement) on the Mac.
Now that section also pins a digest over all its contacts in both orders;
the value comes from the code before the change. Rule: whoever pads an
array for groups of four must pad every array that is read with it.
Compared outside the suite, old against new: 240,000 random contacts, 24
random worlds (bodies added, removed, moved; hole; full pair table;
workers), all equal, also with the plain C branch.

The pinned digest first differed between Windows and the Mac: the test's
`_situs_craticulae` drew three random numbers inside one argument list,
and compilers evaluate those in different orders (`_vector_inter` already
warned of it). Drawn one by one now; the old code on Windows and the new
NEON code on the Mac both give 0x9A10E180.
