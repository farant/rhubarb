# orbis_terrenum worklog

## 2026-12-28 moved out of tools/ambulator.c

- Before this the wiring lived in the walker (`_orbem_parare` and four
  small callbacks). The walker keeps what is its own: the piscina, the
  printed lines, the lake level texture, the start point.
- One order changed: the region is written only after everything is
  computed, so a failure leaves it as it was. On success the result is
  the same.
- The biome weights reach the terrain by index: ORBIS_PLAGA_* is the
  position in the TERRENUM_LOCI_MAXIMI array.

## 2026-12-28 rivers

- The region's height, water level and smooth level now include the
  rivers (orbis_alveus). `libra` is computed first and then edited by
  orbis_alveos_parare, so the walker's level texture has the cuts too.
