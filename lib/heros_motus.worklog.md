# heros_motus worklog

## 2026-12-30 - poses as targets, the rest computed

A cycle is a list of notes "at this time this part has this value". Only
pelvis, trunk, head, wrists, ankles and the stick are written; elbows and
knees come from `membrum_flectere`. Walk and run are formulas, so the foot on
the ground moves back at an even speed.

Tail, tail tip, pack, sack, coat skirts, kerchief, ears and cap are damped
springs. Looping cycles are simulated for four seconds and more before the
last round is kept, so that the end meets the beginning. The walker has no
work with it: everything is baked at 30 keys per second.

The stick exists twice, in the hand and tied to the pack. Cycles that need
both hands (climbing, swimming, somersault, falling down) scale one to zero
and the other to one.

`ledge_climb` stays in place: `mundus` itself lifts the body over the edge.
The bought model also moved its root, and so moved twice.

Wrists have no rotation of their own besides pitch.

Riding: `sessor_posituram_locare` starts from the rest pose, not from the
matrices it is given, so parts hidden with `heros_partes_celare` come back
there. The rest pose has the stick on the pack, which suits riding. Whoever
takes the pack off for good must hide it after that call.

## 2026-12-30: the figure in the games

- `heros_plagula` bakes the figure to GLB bytes in memory, so walker,
  dungeon and character menu need no model file. The GLB writer refuses a
  mesh without triangles; joints that a figure does not use (the fox has
  no `mandibula`) therefore lose their mesh there (`_sine_vacuis`).
- `INCOLA_ARTICULI_MAXIMI` was 32 and the brass pan was joint 33: the
  factory then returns nothing at all. It is 40 now.
- `mundus_latus_personam_propriam_addere`: a character the volume does not
  list, but whose bytes the source gives.
- The pan is a pendulum clamped to the outer side of the crate.

## 2026-12-30: the raccoon

- Same cycles as the fox. His jacket is wider than the fox's hips, so the
  hands vanished in it: `heros_motus_vestiti_addere` takes half the width
  of the garment and keeps lowered hands outside an ellipse around the
  body. The cycles themselves stay untouched.
- The spark at the wand's tip is a joint of its own (`scintilla`), size
  zero except around `ictus`. Its origin is where a light belongs.
- `TRIANGULA_MAXIMA` of the factory was 8192; about fifty raised stars
  needed more. Past the limit the factory returns nothing at all.
- The walker registered the figures only when fighting was on; now they
  are there in every start.
