# corpora - worklog

## 2026-12-28 - the world and the solver

Written from general knowledge of the published "soft step" method (small
substeps, soft contacts, a second pass without softness). No other
engine's source was read.

- State is one block of arrays joined by index, plus the tree's block.
  Save is two copies and a checksum. The work memory is separate and
  holds nothing between steps. Allocation happens only at creation; with
  workers, opifices makes one arena per job.
- Shape pairs are kept sorted by shape number. New pairs come only from
  shapes whose wide box changed. A pair left out for lack of room marks
  its shape, so the next step looks again.
- Workers read the state and write to their own arena. The owner writes
  everything back in a fixed order. That is the whole reason why the bits
  do not depend on the number of threads.
- The softening gives back 2.9% of every normal impulse. Friction and
  rolling resistance limited by it were 2.9% too weak: a box on a ramp
  slid 3% too far. `onus` adds that part back, but only at points that
  carry load. Taking the larger of the old and new impulse instead gave
  friction to unloaded corners, and a stack of ten needed twice as long
  to settle.
- Fast bodies: conservative advancement against static shapes, with a
  lower bound of the distance along one axis. Shapes that already touch
  cannot use it (long bodies turn through a thin wall), so then a small
  sphere in the middle is stopped instead, and the speed into the wall is
  removed. Three earlier versions let 48, 32 and 6 of 200 bodies through.
  4000 random throws at a 2 cm wall, up to 190 m/s: none passes.
  Moving bodies can still pass through each other.
- The turn between two orientations is fastest in the middle of a
  straight blend, so the bound is chord / distance to the origin.
- Free spin about the unstable axis loses energy (39% left after ten
  seconds at 20 rad/s). The implicit step never gains any.
- `Nodus` holds the three numbers of a pair that every step reads. With
  5000 sleeping boxes a step fell from 0.55 to 0.10 ms.
- Tight boxes are compared before the contact search. The skipped result
  must be cleared: the threads test caught uninitialised bytes in the
  state.
- A ground box may be at most 1000 times wider than thick
  (corpora_forma refuses thinner solids).

## 2026-12-28 - ground with a hole (step 4)

- `corpora_solum` finds the contacts, the world keeps them in the common
  pool with `forma_b == FORMA_SOLI`, and the solver treats the ground as
  a massless body that moves only along the contact direction. That is
  why a moving hole gives no friction.
- Seen from a body the rim is concave, so a flat-faced solid can only
  touch it with corners and edges. No face test is needed and every
  contact is exact.
- The corner rule matters most: a bottom corner less than 15 mm in the
  ground always counts as ground, also when the rim passes over it. An
  earlier version let the vertical edge above such a corner touch the
  rim. The push was sideways, and a hole at 5 m/s threw a crate 1.2 m.
- A corner between the circle and the receding wall misses the circle.
  Its edges are clamped onto the rim (`_sub_ora`), else 3 of 3021 random
  solids had no contact at all.
- The judge in probatio_corpora_solum walks the rim in 2000 points and
  measures depth against every face. It finds a graze late by about 5 mm,
  so contacts reported up to 2 mm early are not errors.
- Crate on the rim: tips at 1.370 m from the middle, computed 1.414. The
  hole moves on while the crate starts to lean, and one degree of lean
  is what counts as tipped.
- The saved state grew (version II), so the fixed hash of probatio_corpora
  changed. Hash over placements and velocities alone, old and new
  library: both 0x2F516CB9. The motion did not change.
- Planted faults, each caught by a named scene: corner rule removed, cone
  test open, rim always up, no rim, ground always up, no waking, no top
  speed, no growth limit.

## 2026-12-29 - pairs and boxes without the big records, same bits

Two costs grew with sleeping bodies. `_iunctiones_purgare` opened every
`CorporaIunctio` (about 500 bytes, 27,000 of them with 5,000 bodies
asleep) to ask whether its shapes had moved; it now marks the bodies with
a moved shape in the step scratch (`opus.agunt`) and asks the 12-byte
`Nodus` first. Merging the new pairs walked the whole order twice; the
order is sorted, so `_locus_paris` gallops and bisects, and the tail moves
with memmove. The free list is popped in the same order as before, so
places and digests are identical.

`corpora_forma_capsa` turns four corners at a time. Only difference from
the old loop: between corners at exactly 0 and -0 either may win, which
adding a margin erases (with margin 0 only the sign of a zero in the box
could differ).

Alienware, one thread, other work running, minimum of three, 500 awake +
5,000 asleep: pairs 0.505 -> 0.175 ms, solve stage (contains the box
updates) 1.39 -> 1.23 ms, whole step 3.22 -> 2.72 ms.

## 2026-12-29 Why stacks of coins and plates sink (measured, nothing changed)

Five discs 12 cm x 2 cm sink 34.6 mm in total, with the default settings.
Two causes, both independent of the size of the things:

1. `laxitas` 5 mm. Between 0 and -5 mm a contact does not push out, but it
   is still soft, so gravity presses the pair in a little every substep.
   Overlap per surface after 1/5/20/80 steps: 0.13/1.56/4.19/7.39 mm.
   Cups and barrels do the same, only slower (barrels 5.2 mm per surface
   if they may not sleep); normally they fall asleep first.
2. The contact spring (`tactus_frequentia` 30 Hz) sags under the load above
   it by g / (2 pi f)^2 per body carried, twice that between two movers.
   Mass and thickness cancel out, so it grows with the square of the
   height. Rule: n * laxitas + g / w^2 * n^2; for 5 high 31.9 mm against
   34.6 measured, with laxitas 0.5 mm 9.4 against 10.9.

Not the cause: push direction (sideways drift under 1 mm for most), margo
(2 or 5 mm instead of 20: no better).

Total sinking in mm (laxitas / frequency / substeps):

| stack | 5 / 30 / 4 | 0.5 / 30 / 4 | 0.5 / 60 / 4 | 0.5 / 120 / 8 | 0.2 / 240 / 16 |
|---|---|---|---|---|---|
| 5 coins 120 x 20 | 34.6 | 10.9 | 7.9 | 3.5 | 1.1 |
| 10 coins 120 x 20 | 88.4 | falls over | falls over | 9.3 | 2.8 |
| 4 plates 220 x 20 | 27.3 | 9.0 | 5.4 | 2.7 | 0.9 |
| 5 coins 24 x 2 | 7.8 | 6.8 | 5.5 | 3.5 | 1.2 |

Frequency is capped at a quarter of the substep rate, so 120 Hz needs 8
substeps. Cost with 200 touching crates: 0.97 ms at 4, 1.47 at 8, 2.21 at
16 substeps. All three are fields of CorporaMores: a world of small things
can have them today, without any change to the kit.

### Same day: corpora_mores_minuti (12 substeps, not 8)

The table above ended after 15 s and hid something: with 8 substeps ten
coins never sleep and creep sideways, 21 mm after 30 s and 83 mm after two
minutes. With 12 substeps they sleep after 2.4 s and stay (2 mm). 15 coins
need 14 s and stay too; 20 are too many. Step time about double the
ordinary one (measured on a busy machine, 2.0 to 2.3 times). So the ready
settings use 0.5 mm / 120 Hz / 12. probatio_corpora_acervi demands sleep
after 30 s: that check fails with 8 substeps. LESSON: "awake 10" in a
table of resting stacks is a finding, not a remark.

## 2026-12-29 Joints, stage 1 (corpora_articuli.h)

Ball, distance, weld, free hinge, free slider. Stage 2 adds limits,
springs and motors; stage 3 long chains and heavy loads on light joints.

How it works. One code path for all kinds: two 3x3 effective-mass matrices,
one for force and one for torque, zero in the free directions. Only
`_geometria` knows the kinds. It is recomputed after each substep's motion,
so the soft push and the relax pass both see fresh errors. Joints are
solved before contacts, in the order of their places in the table.
Frequency is twice that of contacts, damping 2, never above a quarter of
the substep rate.

Choices worth knowing:

- The table is a separate block (`corpora_articulos_parare`), not a field of
  CorporaCapacitas. A world that never had a joint keeps its old hash and
  its old saved size.
- Kinds with a turning part solve torque and force twice per pass
  (`ITERATIONES`). Where the anchor is far from the balance point the two
  disturb each other. With one pass a weld at 1000:1 flew apart (12 m),
  with two it is off by 0.2 m; hard knocks went from 10 to 7 mm.
- A slider's error is measured at an arm that reaches from a's anchor to
  b's. If b were the fixed world that arm would grow with the travel, so
  the side that does not move is always made a.
- The force of a joint is the vector sum of its relaxed impulses over a
  whole step, divided by the step. A break comes at the end of the step:
  the joint still held during it.
- No friction in joints, no air drag: what swings freely keeps swinging and
  never sleeps. Damping belongs to the motors of stage 2.

Weight ratio (1 m arm with the light body, heavy box at its end, let go
from horizontal; largest error in mm, upper / lower joint):

| ratio | ball or hinge | weld |
|---|---|---|
| 1 | 1.4 / 6.5 | 0.3 / 0.8 |
| 3 | 0.8 / 1.5 | 0.6 / 1.2 |
| 10 | 4.0 / 5.0 | 2.1 / 2.6 |
| 30 | 13 / 13 | 6.5 / 6.6 |
| 100 | 32 / 32 | 22 / 20 |
| 300 | 73 / 73 | 63 / 58 |
| 1000 | 201 / 192 | 198 / 188 |

So: about 10:1 for 5 mm, 30:1 for 1.5 cm.

For stage 3, as it is now, nothing tuned:

- Shelf of half-metre boxes welded end to end: tip of 2 sinks 3.5 mm, of 5
  10.6 cm, of 8 67 cm. Force and torque at the wall agree with the
  computed ones within 2 %.
- Hanging chain of 0.2 m links, load at the end as a multiple of one link.
  Greatest depth reached against its length: 20 links (3.90 m) x1 3.99,
  x10 4.11, x100 5.79; 40 links (7.90 m) x1 8.24, x10 8.60, x100 13.28.
  Neither sleeps within 20 s.
- A slow pendulum near its rest can fall asleep slightly off the plumb line
  (the ordinary sleep rule of the kit).

34 planted faults, each caught by a scene of probatio_corpora_articuli. Five
escaped at first (neighbours not woken when a hook is moved, a fast ball
held back by the plate it hangs from, clearing, the sign of a quaternion,
"has any joint" taken for "is joined to this one"): scenes added.

### Same day: cost

Cost for a world without joints: none measurable. 500 awake bodies on the
mini, median step of eight runs each: old kit 1.947 ms at best, new kit
1.944. LESSON: that machine has two speeds, about 1.945 and 2.00 ms, and
stays in one for a while. Alternating two programs six times gave a clean
looking 2 % in favour of the old one that was not there. Compare more than
two builds, one of them a harmless change, before believing 2 %. And check
that the new program was really built: a failed build leaves the old one in
place, which compares very well with itself.

## 2026-12-29: joints, stage 2 (limits, springs, motors)

`corpora_articulum_regere` sets limits, a spring and a motor of one joint
(CorporaArticulusRegimen). They act on what the joint leaves free, one
number: angle, travel, length, or for the ball its twist; the ball also has
a cone.

- Records are a second table beside the joints (`CorporaRegimen`). It enters
  the hash only once a regimen was ever set, so worlds with plain joints
  keep their hash. It is always part of a saved state when joints are
  prepared: such saves are longer than in stage 1.
- Angles use the kit's own arc tangent of the relative rotation, and a
  count of whole turns. A sine/cosine test would be exact but cannot tell
  190 degrees from -170. The count assumes less than half a turn per
  substep (over 700 rad/s) and starts when the first regimen is set.
- A push row carries the REACTION of the locked directions with it
  (`Ordo.reactio`, found by a unit push on resting copies of the bodies).
  Two reasons. The spring needs the real inertia: a door hinged at its edge
  has four times that about its own middle. And with that larger mass but
  without the reaction the solver over-corrects: at 10:1 a stiff spring
  threw the bodies apart.
- Locked directions first, pushes after them. In the other order a body that
  came back from outside its limit kept 0.5 rad/s and drifted away.
- Return from outside a limit is a correction without speed (4 rad/s for
  angles, `velocitas_expellendi` for lengths), so to the sleep rule it looks
  like rest. The joint keeps its bodies awake while it makes progress. The
  same for slow motors and slow springs.
- At a limit the motor aims at the limit, not past it, and outside it does
  not resist the return. Otherwise motor and limit press against each other
  and the motor reports its greatest force.
- A limit still ahead is met with exactly the speed that reaches it in this
  substep, so there is no bounce and no overshoot at 45 rad/s. In the cone
  hard sideways knocks pass it by 0.011 rad for a moment (the direction
  turns within a substep).
- Springs are implicit: stable for 0.001 to 1000 Hz and damping 0 to 100,
  weights 1:10 either way. Measured with
  damping 0: the frequency is right within 0.2 % up to 5 Hz, 3 % low at 10,
  7 % at 20, 25 % at 40. The step adds damping of its own, a ratio of about
  0.012 times the frequency: at 1 Hz a swing keeps 93 % of the one before,
  at 5 Hz 68 %.

Known, not done: ball joints have no motor, so a hanging lantern still
swings on; twist is undefined when the ball is turned over by nearly 180
degrees, there its limit does nothing.

Test lesson: the first pinned hash held with gcc and MSVC and failed with
clang. The scene called `sors_f32` twice inside one argument list, and C
leaves the order of arguments to the compiler. Draw random numbers one per
statement in anything that is hashed.

35 planted faults, all caught by probatio_corpora_regimen. Four escaped at
first: two were code that did nothing (removed: a stiffness cap and an
initial angle), two got scenes (impulses of a removed spring, clearing a
world).

Cost on the mini, stage 1 kit against this one: 500 awake bodies without
joints 1.999 and 1.996 ms per step (median); the plain joints of
`-scaena articuli`, a million steps, 1.48 and 1.49 s. Nothing measurable.

## 2026-12-29: motor and stiff spring together, numbers without end

Found by the engine thread: a slider with a 1000 Hz spring and a motor of
1e9 N filled the world with non-finite numbers. A sweep showed it is wider:
light bodies diverged from 1e3 N, hinges too, and with steps of 1/1000 s
half of all runs at 1000 Hz.

Cause: the impulse of the spring is kept as one number along the direction
of the joint and given again in the next substep. If the body turns within
a substep, direction and reaction no longer fit, the hard rows take the
rest over only softly, and the leftover grows with the impulse itself. A
motor that holds against the spring keeps both impulses large. Nothing
bounded that loop.

Fix: in one substep a spring, a motor or (16 times as much) a limit gives
at most the impulse that turns the pair from the greatest speed one way to
the greatest speed the other way. Speeds are cut to that maximum anyway, so
an impulse beyond it had no meaning. For worlds with a greatest speed above
1000 m/s the ceiling stays at 1000. No existing hash changes.

Measured, random settings over everything `corpora_creare` and
`corpora_articulum_regere` accept (steps 1e-4 to 1 s, 1 to 16 substeps,
density 1e-3 to 1e5, motor to 1e9): 100,085 runs of 240 steps, all finite.
Without the ceiling on the motor alone, 6 of them diverge. A fixed grid of
34,560 runs with 64 substeps too and motors up to 1e12 is finite as well;
the public limit 1e9 therefore has a margin of 1000.

Finite is not the same as pretty: 1000 Hz with a step that turns the body
by half a radian per substep still shakes. For such springs take more
substeps.

## 2026-12-29: a saved world knows its ground

Uneven ground is not in the saved state; the game builds it again. If it
built another one, bodies woke up inside a hill and nothing said so. The
version word of the state now carries, for worlds with uneven ground only,
24 bits of a checksum: grid, heights and kinds, materials of the ground.
`corpora_restitutionis_causa` names the reason of a refusal.

What is honestly checked: a table completely. A height function has no
end, so only the cell under every body, plus grid position and cell size; a
change far from all bodies is not found. Two worlds with the same heights,
one from a table and one from a function, are different to the check.

A height function that gives other bits on another machine is now refused
there. The replay would have differed anyway, but a player's save would
not open: such games must keep their heights as a table.

States saved before this check (plain version 2) are accepted without it.
Saves without uneven ground are the same bytes as before.

## 2026-12-29: springs on long arms shook without end

A 0.5 m box one metre from its hinge, spring at 10 Hz: 170 rad/s for ever.
39 of 180 ordinary settings failed, and our tests only asked for finite
numbers.

The first guess was a wrong effective mass (the box's own inertia instead
of the inertia about the pivot). It was not that: `Ordo.moles` has always
been the response that is left after the hard equations are satisfied again.

The cause: a spring impulse comes with a reaction at the pivot, and that
reaction was added to the joint's own stored impulse. The hard equations
are soft, they give back a part of the stored impulse every substep (about
0.10 at 60 Hz and 240 substeps per second). So a tenth of the reaction was
taken away again, which turns the box about its own centre: m b^2 / I = 24
times easier than about the pivot. 0.10 x 24 = 2.5 times the spring itself,
one substep late. That diverges.

Now the reaction stays with its row: `_impulsus_regiminis` gives row and
reaction together, `u->impulsus` holds only what the hard equations found.

Measured, hinge, slider, distance joint, two free bodies, arms 0 to 5 m,
three shapes, 0.5 to 60 Hz: 632 of 4158 settings shook before, none after.
Against the ideal spring with the same substeps: 2 % of the way at most.
The implicit step itself adds damping (asked 0.3: 0.31 at 0.5 Hz, 0.41 at
10 Hz, 0.56 at 30 Hz) and lowers the frequency (10 -> 9.5, 30 -> 25).

Two free bodies on long arms do not follow the ideal spring when they bend
far, because their inertia changes with the angle (0.01 rad: 4 %).

Chains with a spring in every hinge: good up to 15 Hz at 240 substeps,
4 of 108 cases drift at 20, 21 of 108 at 30, 71 of 108 at 60. The bound of
2026-12-29 never acts up to 20 Hz. It is still needed: without the motor
and limit part 2 of 33335 random extremes are not finite.

Lesson: "finite" is not a test of a spring. Settling, energy and the
distance from the ideal are.

## 2026-12-29 - joints, stage 3: chains and heavy loads that hold

**Trials.** Three ways to make a chain of 20 links hold 100 links' weight:
more substeps, more passes over the joints, and solving all joints of one
connected group together. Falling with 100 links' weight, stretch and time per step:

| method | stretch | time |
|---|---|---|
| 4 substeps, as it was | 48 % | 50 us |
| 64 substeps | 20 % | 729 us |
| 64 passes | 17 % | 675 us |
| solved together, 4 substeps | none | 232 us |

The eight-box shelf still dips 1.1 m with 64 substeps and 0.78 m with 64
passes, 0.1 mm when solved together. Taken: a block
Cholesky factorisation per connected group (`corpora_articuli_exacti.c`), one
block per joint, smallest neighbourhood first. A chain has no fill at all, so
it costs linear time. Closed loops fill a little. No weight is changed.

**Per joint, switched on by the caller.** Unmarked joints keep the old bits,
also when the room was prepared. Only the hard part of a joint is solved
exactly; limits, springs, motors and contacts still take turns (see below for
their weight). Known result: a hinge chain with limits and a load of 20 links
goes past its limits, 1.30 rad instead of 0.2 before, 0.60 with. Solving inequalities exactly would be
a different, much bigger solver.

**Finer substeps for taut chains.** Exact joints under great tension make
the group itself stiff: a link can turn so fast that one substep overshoots.
`corpora_articuli_divisio` measures that from the last step's push and splits
the group's substeps in up to 16 parts. This is where most time goes.

**A bridge exactly as long as its gap** asks for infinite force and never
slept. A joint may therefore be open by 0.1 mm before it is corrected.

**Ball friction** first had the same fault as the springs on long arms: its
reaction was kept in the joint's soft push. Now recomputed from the torque.

**Room.** A group may use 6 blocks per joint. More than 13 joints in one
body, or a net tied to far bodies, does not fit: solved the old way and
counted in `omissi`. The planted fault for the elimination part went unseen
until a net was added to the suite.

**Yardsticks** (4 substeps, before -> after): falling chain, load 1/10/100
links: +2.4/+5.4/+48 % -> within its length; hanging with 100: +13.8 % ->
+0.01 %; shelf of 5/8 boxes 11/67 cm -> under 0.1 mm; ratio 1000 ball 20 cm
-> 1 mm, weld 20 cm -> 0.2 mm; 43 us -> 90 to 230 us per step.

**Thin links on sharp ground do not always rest** (6 cm links, 0.6 m steps
in 0.7 m cells). Not the joints: loose links do the same, 8 of 10 rest,
chained 6 of 10; with a step of 1/240 s all 20 rest. Contact points are
looked for once per step, too seldom for a thin body on an edge. On ground
with 0.2 m steps every chain slept.

**Private headers.** `corpora_mobile_genus_interna.h` holds the types only: clang
on the Mac refuses a file that gets static helpers it never calls, gcc on
Ubuntu with fewer flags did not say so.

**Light axle, and why no stretch is not enough.** With both joints exact a weld
on a 1 kg axle opened 0.2 mm instead of 16 m, but the load shook: its speed
varied by 0.4 to 1.9 rad/s around the asked 0.5. The motor knew only the 1 kg
of its own body, so each push was far too small and arrived many steps late.
Now a motor, spring or limit on an exact joint asks the group how heavy the
whole thing is in its direction (one extra solve per substep, `_molem_exactam`)
and the group answers after each push. Axles of 1, 3 and 10 kg: asked speed,
no variation, from 1200 N m.

**Two traps on the way.** (1) The answer must come after EVERY push. With both
limits set, the lower one stopped the load, the upper one read the speed of the
light axle before the weld had answered, and the load left at 970 rad/s. (2) A
group may only ever solve itself: solving all groups after one push gave other
bits with other thread counts, because threads get different groups.

**Spring chains, exact.** The same 108 chains per frequency as in stage 2,
shaking or drifting: 4 / 21 / 71 at 20 / 30 / 60 Hz before, none now, at any of
ten frequencies. Late motion against the first swing: up to 960 times before,
1.1 at most now. Motion plus height never exceeds the start. At 30 Hz the
first swing of 22 chains is still over 20 % stronger than with 32 substeps
(12 at 40 Hz, 5 at 60). Up to 20 Hz none is.

A spring keeps the stiffness of its two bodies, so the exact solve does not
change what a frequency means. Cost: every acting row solves its group again,
20 springs in one chain take 1.15 ms per step instead of 0.25.
