# terrenum_umor worklog

## 2026-12-30 - first version

- The sheets drop toward the horizontal part of their normal. A face
  that looks that way lets water out; the opposite face stays drier.
  Everything (moss, streaks, springs) hangs on that one number.
- Moss follows the real joints between bundles (joint order II of
  terrenum_petrae_iuncturae), so the green lines tilt with the rock.
- A seep is a column along the strike plus a joint index, chosen by a
  hash. It depends only on world position and seed, so neighbouring
  tiles draw the same streak. The pool at the foot can be drawn twice
  where a column lies on a tile border; both copies are identical in
  place.
- The rock's own triangles are clipped and laid slightly in front. The
  rock mesh and the walking table do not change.
- `casus` is a macro (case). The field is called `descensus`.

## 2026-12-30 ivy genera

The struct now also carries ivy leaves (HEDERA_*), written by
terrenum_hedera.c on tuff walls. One struct, so the cliff job and
_umorem_vestire did not need a second path.
