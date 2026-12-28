# corpora_index - worklog

## 2026-12-28 - tree of boxes

- One block of memory, node numbers instead of pointers: `memcpy` of
  `corpora_index_magnitudo` bytes is a full copy. The test moves the
  original and the copy alike and compares the bytes.
- Pairs come out sorted by the callers' numbers, so results do not
  depend on the shape of the tree. Therefore the numbers must differ.
- A thousand boxes inserted in a sorted line give height 10, thanks to
  the rotations; without them the test turns red.
