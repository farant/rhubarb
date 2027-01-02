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

## 2026-12-30 - bow (heros_sagittarius)

- The pose is an overlay, not a cycle: legs keep walking, the chest turns,
  both hands are placed by membrum_flexum on the handle and the string that
  harena_iactus_pictura draws. One function (_arcum_invenire) answers both
  "where is the bow drawn" and "where are the hands", so they cannot drift.
- House figures hold the bow 0.16 to the right, 0.04 further forward and
  0.12 higher; otherwise the string runs through the chest. Shots still
  start where they did: speed, damage and aim are unchanged.
- Bought models are recognised by their bones (heros_figura_est) and stay
  as they were.
- Preview: heros_specimen -habitus arcus -tempus T (0..1 draw, above 1:
  seconds after release + 1).

## 2026-12-30 - the mushroom traveller

- His jacket is one stiff piece on `corpus`. With swinging flaps (as on the
  raccoon's coat) a short jacket opened a step at the waist in every stride.
- The satchel first hung from the left flap; in a strike it swung off its
  strap. It has its own joint now, `HEROIS_PERA`, at the end of the list,
  child of `corpus`, pivot where the strap ends.
- Cap: rim and height are two functions (`_ora_pilei`, `PILEUS`), so warts sit
  on the skin wherever they fall. 84 warts share four painted patches.

## 2026-12-31 - the draw comes from the body (heros_tractus)

- Fran saw the right arm in the body and guessed the cause: bow place and
  draw length were fixed numbers for everybody. Now `heros_tractum_metiri`
  searches chest turns, arrow lines, draw lengths, elbow directions, bow
  tilts and bow sizes once per figure and scale, and scores contact of arms,
  string, arrow and bow tips with body and hat over four stages of the draw.
- `sceletus`' outline of the head leaves out joints that move by
  themselves, so it does not know hats, and it calls the room under a brim
  "inside". heros_tractus keeps its own lowest/highest map of the hat.
- The mushroom found his own answer: a smaller bow, nearly flat under the
  cap, raised while he draws.
- Running failed at first: the cycle leans the chest forward while the bow
  stays with the player. The chest and head now go to their standing
  direction while the bow is up; legs keep the cycle.
- After release the tension is 0 at once; the bow jumped back 0.24 and
  took the hands with it. `heros_tractus_emissio` lets it stay, then return.
- probatio_heros_tractus records draw and release over idle, walk and run
  and gives them to motus_iudex. A new figure needs one line there.

2026-12-31 - our figures are now the only fox, raccoon and mushroom

- The list keeps the saved names "fox", "raccoon", "mushroom" and points them
  at the -remade figures; "vulpes", "procyon", "fungus" are read as the same.
- A volume still holds the bought statues. `mundus_latus_personam_propriam_addere`
  takes the title that is replaced: our figure stands in its place in the list
  and a stored "persona" with the old title gives ours. Vicus' own `$world`
  pane adds no figures, so there the volume is shown as it is.

## 2026-12-31 - the rabbit seamstress

`heros_cunicula`, from Fran's two pictures. A full skirt counts as "closed"
like the mushroom's jacket: the flaps do not swing on their own, or the
seams open. The rule looks at `stola_ant`. Without cloth a knee comes
through the front when she runs. Headband ends and tape end use the
springs of `petasi_apex` and `focale`; their joints sit elsewhere than in
`heros.c`, which is fine because the cycles only turn those joints.
Strips of the skirt are whole columns, painted by angle, so the edges are
straight whatever the ring.

The bow: when the arm went back to the cycle, `heros_sagittarius` blended
the pole as a direction. For the rabbit (long sleeve swing, pole level)
that crossed over the shoulder for one or two frames (153 and -159
degrees; limits 150 and -125). Now the angle in the torso's terms is
blended, as `sceletus` measures it. A wider margin in the search
(POLUS_MAXIMUS 2.42) only made it choose a worse line.

## 2027-01-01: any body, any temper

`heros_motus_morati_addere` takes a `HerosMores` (bouncy, heavy, sneaky, tail)
and `<gestus>` notes that replace parts of one move. The ordinary body with no
temper keeps the old path exactly: the four approved animals stay byte for byte
the same. Check with `bin/heros_specimen -scribe` and `cmp`.

What the test stage (tools/heros_theatrum.sh) found on other bodies:

- Very short legs fold past the knee limit when the foot passes under the hip.
  The ankle is kept away from the hip by lowering it straight down, not by
  pushing it along the hip-ankle line: that line turns quickly and the foot
  jumped. Short moves are baked at 60 keys per second for these bodies, because
  the shin turns too far between two keys at 30.
- A long tail tip had two resting places, forward under the feet and behind.
  The spring target itself must lie above the ground (`_supra_humum` on the
  target too), and the more it is lifted, the more it is turned backward.
- Cloth capsules came from a table of ordinary limbs. `heros_pannus` measures
  the painted limb and uses it where it is clearly thicker.

2027-01-01. `bin/motus_officina heroes/X.stml` serves the motion inspector
with a button "Change this move"; each change is written into the
character's own `<gestus>` (only the changed part), and a game started with
`-figura heroes/X.stml` shows it at once. Mirrored moves are stored as their
left original, so the page swaps sides when it writes.

## 2027-01-01 Otia (flavor idle moves)

- An idle move is one more cycle in the statue, titled `otium_NAME`, after the
  shared ones. The game file needs nothing else: `otium_lusoris` finds them by
  the prefix, so a character from disk, from C or from `-figura` all work.
- Parts without notes follow "idle". The idle clock is stretched so that a whole
  number of idle rounds fits the move, else the breathing would jump at the end.
- Parts with notes get an idle note at 0 and at the end by themselves. Not for
  the staff and the poker when their mode differs (planted against direction):
  halfway between the two modes the vector means nothing. The pose blend in
  `otium_lusoris` (0.45 s in, 0.22 s out) covers that case.
- `focale` v[3] is a weight, not a mode, so it may be blended.
- Checked: the five figures without `<otium>` lines are byte for byte as before.

## 2027-01-01: the fox's jacket swung too high (lib/heros_pannus.c)

- The kit measures the painted legs and lets them replace the table when they
  are clearly thicker (`CRASSIUS`). At 1.06 the fox's knee (1.075 of the table)
  replaced 0.300 by 0.3225, so the legs pushed the jacket up in attack and climb.
- Now 1.09: the approved four use their tables exactly. Checked against the
  playtest 6f826f3af: 496 frames (four figures; idle, run, attack_1, climb; 31
  each, `heros_specimen -pannus -gyrus 60`), byte for byte equal.
- Salamander: right knee 0.1775 -> 0.1696; the stage reports the same spots.

## 2027-01-01: the hood joint had no pose, so sometimes no character at all

- 466ea1647 added the joint HEROIS_CUCULLUS, but `_corpus_ponere` never set its
  `Sedes`. `Officina` comes from a piscina, which hands out leftover memory, so
  garbage went into the rotation channel of that joint in every figure.
- Mostly harmless (nobody but the arctic fox paints that joint). But if the
  leftovers were NaN or infinite, statua_glb_scriptor refused the whole figure,
  `heros_plagula` came back empty and the walker showed "the character's data is
  missing from the volume" until it was closed.
- Now the hood follows its parent, and Officina is cleared first. A new joint
  must be placed in `_corpus_ponere` or be a pendulum.
- Proof: filling Officina with 0xFF gives the MacBook's picture byte for byte.
  Test "cucullus quietus" in probatio_heros fills freed memory with 0xFF first.
