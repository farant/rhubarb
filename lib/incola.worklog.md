# incola worklog

## 2026-12-30 parts, atlas, movements

- Every villager is one Statua with 23 joints, whatever the kind or the
  clothes, so the three shared cycles in incola_motus fit all of them.
- The texture atlas is 512 wide and grows to 1024 high when the clothes
  need it. When it overflows, incola_struere returns NIHIL; that is how
  the first widow failed.
- INCOLAE_VESTIS_* uses all 32 bits. New garments go in INCOLAE_ORNATUS_*.
- Cloth that lies over the arms (shawl) is cut into a body piece and two
  arm pieces that turn with the arm joints. The coachman's cape is one
  stiff piece on the body, which works because his hands stay in his
  pockets.
- Stripes and pleats on a flaring skirt are painted by angle around the
  body, not by texel column, or they lean over near the seams.
- `incolae_specimen` runs one process per picture and keeps the renderer's
  memory in its own arena. Resetting the frame arena under it gave white
  models.

## 2026-12-30 (horn and umbrella)

- The coachman's horn is modelled twice: under the belt on his back (joint
  `INCOLAE_SACCUS`) and in the right fist (`INCOLAE_MANUS_DEXTRA`). Exactly
  one has scale 1 at a time; the "horn" cycle switches them between two keys.
  The built figure has the fist at scale 0, so a figure without cycles is
  right as well.
- `_manum_ducere` puts a hand at a point (two-bone solution, elbow down and
  out). When the point is out of reach the held thing moves the rest of the
  way, not the arm. The umbrella uses it to keep the tip on one spot of the
  ground during half of the walk cycle.
- One panel of the coachman's cape belongs to the right upper arm, so that
  the arm can rise out of it. At rest it lies in the same surface.
- The foot test used to sample across the lift, where a key already raises
  the foot. It now samples inside the stance only, with a tighter limit.
