# heros_corpus worklog

## 2027-01-01 - one standard body, bent per animal

All parts are written once, in the body the fox has (hip 1.20, shoulder
2.36, head 2.52). `incola_fabrica` bends every joint and every surface point
to the animal's proportions while painters still see standard coordinates, so
a checked pattern does not stretch. A part can therefore be borrowed by an
animal of any size without knowing it.

Things that cost time:

- A figure loaded from a GLB has only joints. The body is read back from
  them (`heros_corpus_ex_statua`); the staff, rigid and of known length,
  gives the unit. Limb thickness (`membra`) and tail thickness are not in
  the joints and come back as 1, so cloth capsules do not follow thick limbs.
- Goals of the moves are in the standard body. Scaling the ankle height by
  leg length alone pushed long feet into the ground when the toes carry the
  weight: the sole's lowest point is scaled by the leg, the foot itself by
  `pedes` (`_tali_meta` in heros_motus.c).
- A hand hanging beside a skirt must clear the skirt as widened by the hips,
  not as widened by the arms (`_carpi_meta`).
- With ordinary proportions nothing may change: `commune` keeps the old path,
  and the four figures come out byte for byte as before (checked on the mini
  with `heros_specimen -scribe`, old against new).
