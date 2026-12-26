# mundus worklog

## 2026-11-10 - bodies and the step (mundus-plan T5)

A body has a place, a facing and an intent; `mundus_gradi` advances
every body by a slice of time. Nothing here knows about keys, pixels
or a clock, so the suite runs on numbers alone, on the hand-made
level in `probationes/mundus_locus_fictus.h` (new, shared; the T4
suite still carries its own copy of the same level and can move over
when it is next touched).

**Movement in pieces.** A step's travel is cut into pieces of at most
`MUNDUS_PASSUS` (1/8 unit, half a map cell). Each piece is tried
whole, then along x only, then along z only. That is what makes a
body slide along a wall and what keeps a long step from jumping over
a thin obstacle. The time step itself is capped at 0.1 s, so a stall
of seconds moves a body 0.4 units, not 20.

**Found while testing: the wall was bumpy.** Sliding along the cliff
base failed: the body stuck. `mundus_solum_stare` measured the body's
footprint from its exact position against cell centres, so whether a
wall cell fell inside the radius changed as the body moved a fraction
of a cell ALONG the wall. A straight wall became a row of teeth. Fix
(in `lib/mundus_solum.c`): measure the footprint from the centre of
the body's own cell. The verdict is then the same anywhere inside a
cell and a straight wall is straight. Cost: positions are judged on a
quarter-unit grid; nobody will see that.

**Facing.** 0 degrees looks along +z and grows toward +x (atan2 of x
over z). It turns the short way round at 720 degrees a second and
keeps turning while the body is blocked, so pushing against a wall
still shows which way the player is pushing.

**`tempus_motus`** counts seconds of unbroken movement and is the
clock for the walk clip; it returns to 0 when the body stops, so the
walk always starts from its first frame.

Plants, six red: no normalizing of the intent; no cap on the time
step; no single-axis retry; turning the long way round (this one was
green at first: the test only turned 350 -> 10, which never has a raw
difference above 180; the case 10 -> 350 was added); a blocked body
that does not turn; footprint measured from the point.

## 2026-12-19 - charge, jump, air jump, ledges, rocks

**Charge.** `currere_vult` moves the body along its FACING; the intent
only turns the facing (200 degrees a second). First version crept
sideways when charging head-on into a wall: sin(90 degrees) is not
exactly 1 in f32, so a 1e-8 z component let the single-axis retry
"slide". Direction components under 1e-5 are snapped to zero.

**`status` replaces `movetur` as the animation switch.** The
cross-fade starts when `status` changes. `mundus_corpus_locare` still
derives rest/walk from `movetur` for the ground states, because older
tests (and callers) build a `MundusCorpus` by hand with only `movetur`
set.

**Jump.** Closed-form step (y += v dt - g dt^2 / 2), so the arc does
not depend on the frame rate. 2.4 units, 0.73 s (Fran asked for 50%
over the first 1.6). Height follows the button: `saltum_dimisit` cuts
the upward speed to 6.5 while rising. The field is "released", not
"held", so that a caller who never touches it gets the full jump.

**Air rule is `mundus_solum_patet`,** not `stare`: lower cells never
block. A body already in a place that is not clear (falling beside a
wall) may still leave it, or it would hang there.

**Ledges.** A step the walking rule refuses but that is clear in the
air is taken with `in_aere` set. While the centre is still on its own
ground the body lands again in the same step (no state change: falls
under 0.12 s are silent); once the centre passes the edge it falls.
First version required the new place to be LOWER, which never fired:
the footprint overhangs long before the centre leaves the top. This
changes old levels: bodies used to stop at a cliff edge.

**Rocks.** Solid cells store their top height. In the air a solid
cell is allowed when its top is under the feet; the body lands on it
(`_solum_sub`), and from there every move goes through the ledge rule,
so walking on and off a rock needs no extra state. Trees stay walls
only because their tops are high. The top is flat per cell even where
the rock is drawn pointed.

**Mac compiler caught twice** what MSVC let through: passing -I to an
`i32` (unsigned) parameter, and comparing a `Mora` (64 bit) through
CREDO_AEQUALIS_S32.

Not tested: which clip is picked for each state (the fixture model
has none of the jump clips); nothing here was watched on screen by
Claude - Fran played it.

## 2026-12-19 - wading and surface swimming

**No swim state is stored.** A body swims when its centre is over a
water cell of a table with beds and it is not in the air; `y` then
comes from the surface, not the ground. Everything else (status,
speed, turn rate, no charge) follows from that one test (`_aqua`).

**Shallow water is ordinary ground.** The chunk filler marks water
under 0.9 deep as walkable at the bed's height, so wading needed no
new rule in `mundus_solum`; "wading" is only a speed change once the
water level is 0.3 above the feet.

**Why `mundus_solum_natandi` exists.** `stare` refuses any footprint
that touches a water cell, so a wading body stopped one radius short
of deep water, and a swimmer could never get its centre onto the
shore. `natandi` accepts a footprint of water cells and low walkable
cells and ignores the step rule; `_ire_licet` uses it only when the
body is in water or the new footprint touches water, so it cannot be
used to climb a step on dry land.

**Jumping into water** lands at the float height (the body dips 1.3
under the surface and stops), with no landing clip.

Fran asked whether one can run in the shallows: yes now, capped at
6.5.

Test pond is tiny (2 x 2): three assertions failed at first only
because the swimmer had already crossed it and climbed out the far
side. Not tested: which clip is picked; rocks standing in water.
Nothing seen on screen by Claude; Fran played it ("everything is
looking good").

## 2026-12-19 - dash with five recharging charges

Fran: an air/sword dash as another movement verb, "a little orb
display of 5 circles and each dash uses a circle and then circles
recharge"; it must not reset the double jump; B (or right shoulder).
Then, after playing: 2.5 times the distance (5 -> 12.5 units, 0.4 s),
refill twice as fast (1 s per charge), "should not be sensitive to
how long you hold it down", and a fast refill (3 per second) once the
player has not dashed for 2 seconds.

**The dash takes its part of the step first.** `_ictum_gradi` runs
before everything else, returns the seconds it used, and the rest of
the step runs normally with what is left. So a coarse step that ends
a dash still walks or falls for the remainder, and a jump asked for
during a dash happens the moment it ends.

**One clock, not two.** `ictus_quies` counts seconds since the last
dash started; the refill delay (0.5) and the idle threshold (2.0) are
both read off it. It stops growing at 2.0.

**A graze does not end a dash.** At first any impeded particle ended
it, as with the charge; in a forest that made dashes end at random
lengths. Now it ends only when the step made less than half its
distance; sliding continues.

**B used to switch renderers** in the walker tool (a debug toggle
from GPU step 3). Fran asked for it off; P on the keyboard still
switches.

Not tested: which clip is picked; dash on a rock top; dash off a
ledge (same code as walking off one). Claude saw the markers in
pictures taken from its own run, not the dash pose; Fran played it.

## 2026-12-21 - climbing (scansio)

Fran's controls: hold the jump button to grip, release to drop, X to
lunge up. No stamina. Only generated rock is climbable.

How a grab starts. The body must be in the air, NOT rising, with the
button still held and intent towards a climbable wall. "Not rising"
is what makes one button serve both jumps and climbing: a full jump
(2.4 units) that clears a ledge lands on it as before, and only a
jump that cannot clear the wall turns into a grab at its top. So a
two-unit outcrop sheet is still jumped, and climbing shows up on
faces of two sheets or more. From the ground the player hops first.

The wall query (`mundus_solum_murus`) reads the height grid: cells
flagged climbable that rise more than a step above the feet, within
radius + 0.5. The normal is the opposite of the summed directions to
those cells, so it is exact for a straight wall and only roughly
right at a corner. The table gained `scandibilia`; `genitor_scaena`
fills it for generated rock (the same mask it already kept).

On the wall: 2 units/s up and down, 1.5 sideways, lunge 1.5 units in
0.35 s. Feet stop 1.7 below the top (hands on the edge). Pushing up
there starts the pull-up if a standing place exists just past the
edge: one second, up for the first 60%, then in. A wall one cell
thick has no standing place, so the body hangs at the limit.
Shuffling does not go past the end of a wall (the step is refused
when the query fails at the new place); I first wrote the test
expecting a fall there and kept the behaviour instead.

A body climbs only if `scandere_potest` is set. The pane sets it
when the character has a "hang" clip, so today only the fox climbs.
Clips by name: hang, grab, climb (not ledge_climb), shuffle_left,
shuffle_right, lunge, ledge. Climbing down plays the climb clip
backwards.

X on the gamepad was the camera toggle. It still is, except while
the character holds a wall, where it lunges.

Seen on Windows in my own run (keys posted to my own window, fox,
world `rupes` of the outcrop project): grab, hang, climb, lunge,
pull-up over the top, walk across the top, fall off the far side.

Not tested or not seen: the shuffle and climb-down poses in a
picture; a corner between two walls; a wall whose top is a leaning
face; grabbing after a dash or from a cannon flight; the gamepad
(keys only). The pull-up moves the body in two straight segments and
the clip was not checked against that path. The body hangs half a
unit or more from the wall face (its radius) and the clip was not
adjusted for it.

## 2026-12-22 - climbing a wall that leans (terrain cliffs)

Fran, on the first terrain cliffs: "i think there might be some
climbing issues going forward doesn't go up".

Cause. The wall query took the wall's top (`MundusMurus.summum`) from
the climbable cell nearest the body, or one cell beyond. That is right
for an outcrop, whose climbable cells all hold the rock's top height.
A terrain cliff is a height field: its face rises across several
cells, so the nearest cell is the foot of the slope, the "top" came
out about one unit above the feet, the hand limit (top minus
`MUNDUS_MANUS`) was already reached, and the body hung.

Three changes:

1. `mundus_solum_murus` marches on from the nearest cell along the
   wall's inward direction, a quarter unit at a time for up to 4
   units, while each climbable cell is at least 0.2 higher than the
   last. A non-climbable cell just above the end of the rise (no more
   than 2.5 higher) is the ledge and becomes the top. A vertical wall
   (cells of equal height, ground behind) comes out as before.
2. A climbing body follows the wall: if the nearest wall cell is
   farther than radius + 0.3 it moves in, at climbing speed at most,
   where `mundus_solum_patet` allows. Without it the hands lose a
   face that leans back one unit over nine.
3. When the wall query fails within one unit below the hand limit
   (the last face cells are no longer 0.75 above the feet), the body
   tries to pull up onto the ledge before it lets go.

Also in the generator: ledges between steps of a cliff are at least
`TERRENUM_RUPIS_CREPIDO` (3 units) wide. With thresholds 0.02 apart
they could be half a unit wide: too narrow for the standing test
(radius 0.5), so there was nowhere to pull up onto.

Tests: probatio_mundus "scansio" (hand-made leaning face 0 -> 9 over
one unit, flat top: top reported as 9, body ends standing at 9);
probatio_terrenum_tesserae "rupes" (a body finds a standing spot
facing a generated cliff, grips, climbs and stands on top: 6.72 ->
14.91 on seed 2).

Not done: climbing DOWN a leaning face ends as soon as the feet meet
the slope under the body (it then stands on the steep face); a tree
or rock on a ledge can still block the pull-up straight ahead; a
steep face with no flatter cell above it within 4 units has no ledge
to find; the numbers (0.2, 2.5, 4, 0.3, 1.0, 3.0) are Claude's.
