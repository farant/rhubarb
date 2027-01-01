# heros_vestiarium worklog

## 2027-01-01: any garment on any body

Each garment was modelled around its own animal. When another animal wears it,
both bodies are measured per height band (side, front, back) and the cloth is
scaled by the difference, so the gap between skin and cloth stays what the
maker drew. Same trunk and legs: nothing is touched, and the five approved
figures stay byte for byte the same (`bin/heros_specimen -scribe` and `cmp`).

Found while fitting:

- Legs are squarish and garments are round. Measuring only the widest x and z
  left the corners of the mushroom's shorts outside the apron; the second pass
  measures against the ellipse instead.
- Widening the whole garment to hide walking legs makes barrels. The cloth
  simulation does that job (leg capsules in `heros_pannus` widened where the
  painted limb bulges), so judge a garment with `-pannus`, never rigid.
- Whether a garment is closed, long or a skirt is read from its panels
  (`heros_vestem_agnoscere`), not from the animal. The mushroom's jacket is
  open in front but swings as one bell, and counts as closed.
- A bag hanging on one side must not count as garment width: the narrower of
  the two sides is taken.
- Cloth that starts from a pose far from the last one is jumped through by the
  legs. The test stage therefore blends into the first pose of every scene.

2027-01-01. Painted limb width must not be applied to FEET (`heros_pannus`):
a long foot is long, not thick, and the rabbit's skirt was pushed out to
twice its room. Trousers are recognised by two things: cloth on the inner
side of the leg axis, and none in front of or behind the middle of the body.
