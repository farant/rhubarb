# muri worklog

## 2026-12-24 - step 1 of the castle plan: the decay

Spec: `project-specs/castella-spec.md` (sequence IX step 1), general
method `project-specs/aedificia-spec.md`. Reference material lives in
`exemplaria/castella/` (the JavaScript workbench Fran approved, a
plain C reference `decay.c.txt`, 50 test walls in `aurea/`, pictures).
When the spec and the JavaScript disagree, the JavaScript wins.

What exists: `muri_creare`, `muri_incipere`, `muri_aetatem_agere`,
`muri_sustinere`, `muri_numerare`, `muri_digestum`. The caller hands
over FINISHED cells (kinds, first states, resistances, the two places
each place rests on). The plan, the path and the building of cells
(`raise` in `muri.js`) are step 2 and use floating point; the test
walls begin where the decay begins.

Port notes:

- `decay.c` uses `double` as its wide type; here the products are
  `s64` (and `fixus_duc`). Both truncate toward zero, and all values
  in question are non-negative, so they agree. All 50 walls matched
  on the first run on Windows.
- The slow line's node count is round(places / step), written in
  integers as `(2n + step) / (2 step)`.
- The half shift of odd courses appears in two places: in the data
  (`MuriLocus.sub`, from the caller) and in the weather step, which
  asks which two cells lie ABOVE a cell. The second is in this
  library and must change with the first if the bond ever changes.
- `muri_incipere` does not run support. Per the spec (C10) what could
  never have stood is removed from the plan by the builder, before
  round 1; the test walls' `first` states already have that applied.
- A buried cell (`MURI_SEPULTA`) carries load and never changes.

Tests (`probationes/probatio_muri.c`): the 50 walls, every round
(counts, digest, and the full states the files give for rounds 8 and
16); the properties of spec X; hand-built cases for the three support
rules. 18 deliberate breakages, all caught (one only after a test was
added: a wall started a second time must forget its old damage).

Not done here: rubble counts per place (spec C12; they are derived
from fallen cells and belong with the drawing step), leaning (C11,
drawn only), plan and path.

The reference `decay.c` from the bundle is stored as
`exemplaria/castella/decay.c.txt`: as a `.c` file its English
identifiers were 29 new words to the Latin word check (which blocks
commits) and the formatter rewrote it. The content is unchanged.

## 2026-12-24 - paths and building (castle step 2)

The library now also BUILDS a wall. `muri_viam_ducere` turns a plan
(corners with an optional tower radius, or one round tower) into a
path of straight and arc segments with openings; `muri_struere` walks
that path, sets places over a ground-height callback, and fills
kinds, first states and resistances. This is a port of `trace` /
`raise` in `exemplaria/castella/fabrica/muri.js`, in `f64` where the
page used numbers, so the results can be compared byte for byte.

- The ground callback (`MuriAltitudo`) is the only tie to terrain.
  In step 6 it must be a prepared region, never the live terrain
  query (castella-spec C16).
- A wall with 60 places or fewer gets a third of the big collapses
  (rounded up). The page does this inside decay; here it is done once
  at build time and stored in `Murus.ruinae`, which is the value the
  test walls carry in their headers.
- A course-below neighbour farther than 0.75 x the place spacing is
  not a support. This is what leaves the ends of an open wall with
  one support instead of two.
- After the cells are placed, one support pass runs and whatever fell
  is removed (`MURI_LAPSA -> MURI_NULLA`): what could never have stood
  was never built.
- `Murus.latus` records which way a collapse threw its stones
  (outward / inward). Nothing reads it yet; the drawing step will.
- Sandstone and limestone numbers (`muri_lapis_arenarius`,
  `muri_lapis_calcarius`) are the page's guesses. They exist because
  three test walls were made with them.
- The test-wall reader moved out of the test into `lib/muri_aureum.c`
  so the site test can use it too.

## 2026-12-24 — muri_rudera

`muri_rudera(m, copia, foris, intus)`: rubble height per place on each
side, a port of `rubble` in muri.js. Only FALLEN cells count; each
gives its share to the side the collapse threw it (`Murus.latus`) or
by its layer; three smoothing passes over neighbours (wrapping on a
closed wall); height = min(8, sqrt(sum * 2 * 1.35 * copia/100 * 0.7)).
Used by castella_statua for the heaps. Tested in
`probatio_castella_statua.c` (section rudera).

## 2026-12-30 - the walls become a kit of their own

Stratum `supellex`, family `muri`: `muri`, `muri_aureum`, and, renamed,
`muri_statua` (was `castella_statua`) and `muri_materia` (was
`castella_materia`), with all their names (`MuriStatua...`,
`MURI_LAPIS_...`). Entries before this date use the old names. Family
`castella` (stratum `ludus`) keeps what only a castle needs: plan, sites,
ground, plants.

A pure move: no line of behaviour changed. Checked against the untouched
base 957d204f2: all 603 values of tools/mundi_vestigia equal; pictures see
the commit's report. What is still a castle's in here, and becomes the
caller's data next: the list of three stones, their strength, gate and
arrow slits, battlements, tower height.

## 2026-12-30 - the stone is the caller's data

`MuriLapis` (length and strengths) gains `fascia` and `limen`, until now
3300 and 3000 inside muri_struere. Colours are a record `MuriColores`
(face, core, corner, band, brick, moss, lichen, how much of the last two,
and whether the site's own rock sets the tone). Three stones stay ready
made (`muri_lapis_*`, `muri_statua_colores`), any other can be written out
by the caller; mixtures of 0 switch moss off. Castles now carry
`colores` instead of a number from the list.

Not offered, because nothing would come of it yet: the course height (one
unit is one course everywhere: ground, windows, rubble, plants) and the
tilt of stones (castella-spec C11 is not drawn).

## 2026-12-30 - openings, gate, battlements and bands are data

`muri_praecepta_ordinaria` still gives the castle's values; everything can
be changed by the caller:

- gate: half width, lintel overhang, height (was 2.9, 2.3, 6);
- slits: a list for corner towers and one for a lone tower, as parts of
  the arc, width in places (was fixed inside muri_viam_ducere);
- doors and windows in straight runs: `MuriConsilium.fenestrae`, width in
  units. One outside its run, or a seventh in one run, makes muri_struere
  return NIHIL instead of leaving it out in silence;
- battlement gaps every n-th place (0 or 1: none), extra courses on corner
  towers, bands every n-th course.

`probatio_muri` section "domus" is a small house: four corners, no towers,
thin walls, a door and two windows. It stands and falls by the same rules.

Only straight lintels exist, so there is no setting for arches. The bond
(half a stone's shift) stays inside: `MuriLocus.sub` is the only place
that would have to know another one.

Seen in pictures of that house: openings take away whole stones, so their
sides are toothed by half a stone, as at the castle gate. In a wall of
1.2 unit stones a door two units wide looks ragged, and the clear width
can be one stone less than asked for. Straight sides need cut half stones
at the opening (cells, support and model); not built.

## 2026-12-30: round arches, course height, squared tuff

`MuriConsilium.arcus` (off by default) opens round arches; see
`muri_arcus.h` and its worklog. `MuriPraecepta.ordo_altitudo` sets the
height of a course (0: one unit as before) and `fines_recti` makes the
ends of an open wall straight. `muri_materia_quadrata_generare` makes a
tile of even squared blocks in which every drawn block is one real cell,
with the joint width as a parameter.

Round openings have straight sides: their stones are cut. Windows with
lintels still take whole stones and stay toothed.

## 2026-12-30 - closed houses (MuriStatuaClausura, muri_statua.h)

- For houses nobody enters: only the outer layers of stone are drawn,
  and one dark panel per run stands behind them, so doors and windows
  are dark recesses. A house with corner stones and three arches went
  from 11184 to 2666 triangles, one with straight openings from 10060
  to 2200. Layer II (0.8 of the thickness) is the good default.
- Most of the saving was not the inside: joints between cut stones did
  not count as covered (their neighbour looked "lowered"), and each
  cut stone's front was three pieces to keep the mortar width exact.
  In a whole wall both can go; `iuncta` accepts joints that are a
  little uneven.
- COLLAPSE: the choice holds for a whole wall only. One stone lost, or
  one age run, and the wall is drawn in full, without panels.
- probatio_muri_clausura shoots 2500 rays from outside at seven houses
  and compares the first hit with the full wall. It found the panels
  of round towers facing inwards (segment direction instead of the
  local normal). It also showed that in the FULL drawing a hidden
  joint face sticks out 6 thousandths at corners that are not square;
  left alone, since old walls keep their bits.
- The rays do not see textures: a stone crossing the start of the wall
  had its joints in the wrong place, found in a picture.
