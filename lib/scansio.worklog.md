# scansio worklog

## 2026-12-30

First version: `membrum_flexum` (two-bone limb), `scansio_ansae` (holds read from triangles), `scansio` (the climber), shown by `bin/scansor` (`-fabula`, `-domus`, `-ansae`). Not used by the walker.

- One climber for rock and houses. The only difference is the `liberae` flag per material: rock can be gripped anywhere, plaster only at holds. Feet may press on any wall.
- Limbs lead, the body follows: a limb that holds never moves; the chest is pulled towards where the limbs want it and then pushed back until every bone reaches (`_corpus_retinere`).
- Hold test for solid models built of overlapping boxes: a ray outward from just in front of the edge must not hit a back face first. The ray has to be long (`INTUS_PROCUL` 12). With 3 the ends of a beam sunk into a wall counted as holds inside the wall.
- Feet must stay `PEDES_INFRA_MANUS` below the hands. Without that the feet kept walking up while the hands could not move, and the figure hung in a ball under the sill.
- `StatuaOculus.gyrus`: a camera at angle g around its target sits at `(-sin g, cos g)`.
- Not covered: corners, ceilings, walking, stamina, moving bodies, cost in a big level.

## 2026-12-30 - the climber finds the way itself

Fran: aim is Assassin's Creed, not a puzzle. Holding a direction is
enough: when creeping stops (`haesio`), the climber tries in order a
corner, a drop (down), a leap straight that way, a leap roughly that way.

- **Inside of walls.** Real houses are nested solids (a belt course is a
  slab through the whole building). Its top inside the wall looked like
  ground, and the climber pulled itself into the wall. `_emergere` now
  asks for a free line from outside (`_via_patet`) at two heights.
- **Corner or beam end?** The side of a rafter end faces sideways like a
  corner. A corner counts only if there is wall under the new hold at
  chest and at hip height.
- **Reach error in the crouch.** Feet and hands can demand different
  bodies. After five passes a foot that cannot follow lets go, after
  eight the further hand; never both hands.
- A leap ends with half the waiting time already used, so chained leaps
  do not pause.

## 2026-12-30 (evening): real houses and cliffs, and a judge

`bin/scansio_iudicare` loads any GLB models as one place, sends a climber
up every outside wall and reports how many it tops, and what it costs.

- Three measuring mistakes to remember: the "next edge" was first taken
  from the feet (so it found the edge already in the hands); climbers
  were started on the ground INSIDE solid houses (`_intra_solidum` now
  drops those); feet shuffling in place counted as progress, so the
  climber never looked for a leap (`notatum` / PROFECTUS fixes that).
- Leaps test three paths, straight and swung out by 0.5 and 1.0, so a
  projecting roof or cornice no longer stops them. Longest leap 3.3.
- Path tests are the dear part: only a hold that would win is tested, and
  a failed search waits MORA_QUAERENDI before the next one.
- Generated cliffs: 89 to 98% of walls topped. Generated towns: 15 to
  25%, because window sills, lintels and door frames are flat panels.
  With real sills, lintels, stone courses and quoins (trial patch to
  oppidum_statua, not in this branch): 48 to 55%.

## 2026-12-30: pedes et genua

Fran saw it in the film: the feet looked backwards. They were. The knee
pole had +foras (away from the wall), so shins folded back, and the foot
was drawn FROM the hold inwards, so the ankle sat on the hold and the
toes went into the wall, or hung wrong when free.

- The end of the leg is now the ANKLE. `ScansorPositura.pedes[]` gives
  toes, up and contact point; the sole's contact is `membra[].locus`.
- `ScansorManus.digiti/planus` are eased in `_digitos_curare`: toes press
  the wall, a free foot hangs toes down, flat when standing.
- `_crus_flectere`: knees go in front and to the side, as far in front
  as the wall allows (bisection, GENU_A_MURO).
- SCANSOR_STATURA 1.24 -> 1.30, the ankle height; else it stands crouched.
- Test: digiti, genua, gradus_pedis in EVERY step of every climb. Plants
  (knees back, feet reversed) turn it red.

## 2026-12-30: muri oppidi (round 3)

Rows of small stones (old scaffold holes) every 2.2 up / 2.6 along give
more than cornerstones and cost less: towns 1 to 3 go 25/27/16% -> 74/75/68%
of outside walls topped, triangles x1.5. Judge `-solum`: only the next
model is rock. The town thread puts the stones in.

## 2026-12-30: ScansorCorpus, scansor_figura

Body sizes left the #defines: `Scansor.corpus` (ScansorCorpus), kept by
scansor_ponere, reset by scansor_initiare. `scansor_figura` fills it from
a Statua's joints and meshes. The remade fox has arms of 0.52 against
0.88 of the stand-in, and climbs house, cliff and alley without tuning.
Short arms pull the chest nearer to the wall (`distantia`).
Tail, bag, ears are rigid while climbing. `scansor -figura GLB`.
Trap: after planting a fault, touch the restored source, or the old
object file stays and the suite reports the plant.

## 2026-12-30: in solo (walking between climbs)

`_in_solo_gradi`: forward, back, turning, with planted feet that step in
turn; no cycle. The foot furthest BEHIND the direction of travel steps
(the nearest-to-rest rule made one foot hop). A planted foot more than
0.27 behind holds the body, except when backing over an edge, where the
foot cannot follow: without that exception both waited for each other.
The chest sinks to the lower foot (roof slopes). Backwards over an edge
the body drops facing the wall and catches the edge or the next hold.
Known: the trailing foot lifts up to 0.2 for a moment there.

2026-12-30, later: the lifted trailing foot is gone. When a planted leg
is too long for its reach the chest sinks (up to 0.14); if more is
missing the foot lets go. defectus is 0 in the house, cliff and alley
runs, for the stand-in and the fox.

## 2026-12-31 — joined with the playtest branch, town checked again

Merged f3a102920, 616a8cd7d and the playtest branch (ab9fa646f). Fox,
raccoon and mushroom each climb the house at -24/-136 (`-terrenum 7
-oppidum 1`, `-gyrus 45`) from street to roof; the fox also with gyrus 0.
From the other six directions there is no hold in reach of the ground.
Castle 3 only a low step (mushroom), castles 1 and 2 none.

Open: where a roof crowds the space behind the climber (about 12 to 13 s
into that climb) the camera swings nearly underneath the figure for a
second or two. That is the ordinary camera's search for a free place
(`mundus_oculi_situs`), which knows nothing about hanging on a wall.
