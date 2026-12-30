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
