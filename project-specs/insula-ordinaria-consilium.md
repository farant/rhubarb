# New island as the default world: plan (2026-12-30)

Status: PLAN, no switch code written. Defaults change only on the
coordinator's word. The old island stays behind `-insula 0`.

## Base

Branch ginger-ale/insula-ordinaria (local): stones with save steps VII and
VIII (26e1e1990, contains the island e4e55e953) + flowers (6856c8a3d, by
merging e22cef7ca) + granite places and hollows (7b1e0bf0e and its two
parents, picked; the picks conflicted in strata.stml, joined by hand) +
the hollows carved at world creation (2f2a1023f). The all-in-one build
27fc77118 has no `-insula` option: it does not contain the new island.

## 1. Which world

- `insula` starts as -1 (unset). `_electionem_iudicare` settles it to 0 or 1
  before anything reads it (stones, saves, regions).
- No world named: unset or 1 -> new island (seed 1, 512, calor 50 unless
  given, start 174 1735, gyrus 330). 0 -> old island, all values as today.
- A world named (`-terrenum`, `-mundus`, `-genitor`...): unset -> 0. So
  `-terrenum 7 -orbis 256` stays the old island.
- `-insula 1` alone is refused today; it becomes legal (= default).
- The two default worlds become one small table in a module of its own with
  tests: seed, size, kind, calor, start, gyrus.

## 2. Save, step IX

- `possessiones.locus` stays as it is, old island only.
- New value `possessiones.locus_insulae`, same line format, size written by
  `stelae_orbis_clavis` (-512).
- `mundus_communis` becomes "which default world, or none". `_locum_notare`,
  `_locus_valet`, `_positionem_incipere` and `_positionem_curare` use the
  place of the world being played; the other place is written back
  unchanged. No place yet: the good start.
- The first opening by step IX copies the save beside itself (.ante-N), as
  every step does.

## 3. What else is tied to a place

In the save: only `locus` and the stones (own key, -512). Purse, things,
pets, skills, bow, melee, figure, name, hour/season/day, letters and words
belong to the character. Stones: up to 393 on the new island and 44 on the
old one; the table holds 512. Not saved at all: chests, bosses, slimes,
castle damage. On disk besides: editiones.volumen (settings), defectus.acta
(log), portus.txt.

## 4. Safe ground

`mundus_lusor_ponere` takes the nearest standable point of the loaded window
around the place when the place itself is blocked; if there is none, the
start. Height is never saved, so "in the air" cannot happen. TO TEST: a
place that is now lake, and a place inside a new rock model.

## 5. Tests

- probatio_possessiones: VIII -> IX, IX read by step VIII and back, each
  place survives playing the other island, broken line.
- the world table: every combination of section 1.
- hidden walker with copies of saves: old place, new place, no place, place
  in a lake, place in rock.
- mundi_vestigia: old worlds bit for bit the same.

## 6. Order

1 world table + option, default unchanged; 2 save step IX; 3 safe-ground
tests; 4 full suites on both machines; 5 the default itself, one line, on
the coordinator's word.
