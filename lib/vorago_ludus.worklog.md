# vorago: worklog

## 2026-12-28 tuning of the meadow

Measured with a hole swept in a straight line under each of the 100
things, hole radius a multiple of the thing's own radius, and counted
how many fell in. "Full" is top speed.

- First numbers (gravity 9.8, speed 4.5): at full speed about half fell
  in; the rest were tipped or pushed, and round boulders rolled up to
  tens of metres.
- Gravity 16 instead of 9.8: things fall in 0.5 s instead of 0.7 s, and
  more of them are caught. 22 gave little more and looked hasty.
- Rolling resistance 0.02 m: pushed boulders stop. A small hole at full
  speed can still send a round one far (worst 22 m), so the border of
  the field follows anything that leaves.
- Speed 4.0 instead of 4.5, and smaller posts. At three quarters of full
  speed 88 to 96 of 100 now fall in, at full speed 63 to 72. The posts
  are what a fast hole misses: thin, tall, and passed in a few steps.
  Kept on purpose: slowing down under a thing is the skill.
- Field radius 21 m instead of 26 m: less empty driving. The scripted
  player finishes in 116 s instead of 141 s.

The scripted player is not a person: it stops under each thing. Whether
the speed and the camera feel right has to be judged by hand.

## 2026-12-28 pictures

- The shaft is 0.4 % wider than the cut, or its 64 corners show gaps.
- Things are drawn between two steps; the state is never changed.
- Grass tufts are one mesh, cut by the same circle as the ground.

## 2026-12-28 past the edge

- A planted fault (the edge no longer follows things pushed out of the
  meadow) passed every test, because the scripted player pushes nothing
  that far. New test section `extra campum`.
- That test found a bug: when the last thing outside was swallowed, the
  edge went back to 21 m and the hole jumped inside in one step (8.9 m
  in the test). Now the hole stays where it is and can only not go
  further out. The scripted game never gets there: same end hash.

## 2026-12-28 arrow to the last things

- `vorago_sagitta`: with 5 or fewer things left (`sagittae_reliquae`) and
  none of them on the screen, an arrow at the edge points to the nearest.
- "On the screen" means a sphere of half the thing's radius touches the
  picture; a sliver at the edge does not count as seen.
- The arrow lies on the picture of the straight ground line from hole to
  thing. The point is used undivided (X, Y, weight), so a thing behind
  the camera needs no special case and the arrow never jumps.
- It reads the state only: same end hash. The camera moved to its own
  module `vorago_oculus`, so that tests need no renderer.
- On Windows the text layer grows by whole numbers only, so at window
  sizes that are not a multiple of 320 x 180 the arrow stands a little
  inside the edge.

## 2026-12-29 levels are files

- `campi/vorago/pratum.stml` holds the meadow that a seed used to make.
  The numbers have nine digits, which give back every f32 exactly, and
  the rotation is written as its two numbers instead of an angle: the
  scripted game ends with the same hash as before (0x9B4250B6). The seed
  code is gone.
- The hash covers the whole tables of the physics world, so the
  capacities are part of it: at least 128 things and 1000 contacts.
  Changing them changes the hash without changing the game.
- `gradus` goes through `mathematica_sinus_cosinus`, not `<math.h>`:
  the same bits everywhere.

## 2026-12-29 things made of several blocks, checks, the orchard

- `compages` builds a thing once: every block gives triangles and one
  convex solid from the same points, so what is seen is what is touched.
  The meadow's things are now one-block things of the same kind; same
  end hash.
- The scripted hole aims at the middle of a thing's enclosing sphere, not
  at its origin: a toppled tree has its origin at the foot, two metres
  beside where it lies. One-block things keep their origin (same hash).
- The proof that a level can always be finished: find an order in which
  each free thing fits, however it lies, the hole of that moment. The
  hole never shrinks, so the first thing of that order that is still
  there always fits, whatever the player did before.
- Trees never came to rest at first. A foot with eight corners rocks for
  ever on four contact points at 0.03 m/s, because the four are chosen
  anew among the eight. Six corners (or four) rest within a second.
  A tall light thing needs a foot with few corners.
- Every level must be fully asleep when it starts;
  `probatio_vorago_gradus` checks that and plays each level to the end.

## 2026-12-29 the sheepfold

- A sheep is a body of the physics world from the start and not a figure
  that is exchanged for one: `vorago_grex` gives it a speed and keeps it
  upright while it stands, and simply stops doing so when its middle is
  over the hole. So hurdles and hay stop it, it can push, and there is no
  moment of exchange to see. A grazing sheep gets no speed and may sleep.
- One knocked over without falling lies for 80 steps and then hops up.
- Sheep run at 2.2 m/s, the hole at 4 and more, so none can be missed.
- The flock is in the hash only when a level has one; the meadow's hash
  is unchanged.

## 2026-12-29 the market, the quarry and the throw

- Stacks: a plank over round barrels never came to rest (ten-sided rims
  under a plank rock like the eight-cornered tree foot). The shelf of
  pots now stands on crates and sleeps after 58 steps.
- The scripted hole does not aim at things that stand on others: they
  come down with what carries them. Before that it sat under a pot on a
  stall for ever.
- Something can hang in the mouth of the hole, leaning on its walls (the
  sheepfold's hut did). Moving the hole frees it. The scripted hole
  waits 150 steps and then moves around; a player does that by itself.
- Quarry shelves are slabs on four loose pillars. Taking one pillar
  brings the slab and its load down, so steering alone finishes it.
- The throw first went up in an arc and landed gently ON its target. At
  a tall target it now flies flat at 9 m/s and knocks the thing off.
- The thrown thing is a new body, so drawing must not blend from the old
  position: `VoragoVisus` keeps the handle beside the position.
- Throw state is in the hash only when the level has a throw.

## 2026-12-29 level choice and best times

- Buttons are chosen when the finger leaves the same button it touched.
  Nothing depends on hovering. The smallest is the pause button, 36 x 24
  of the 320 x 180 table.
- A best time belongs to one version of a level: the hash of the level
  text is saved beside it, and a changed level starts without a time.
- Record names in the saved game must begin with `progressus:`,
  otherwise the save is refused (found by the test, not on screen).
- A level lives in its own arena. Before that is freed the renderer must
  forget all models (`statua_pictrix_omnes_dimittere`), because it knows
  them by address.

## 2026-12-29 sheep that walked differently per compiler

- The sheepfold ended with three different hashes: clang one way, gcc
  and Windows another. Two random draws stood in ONE call,
  `f(sors_f32(s), sors_f32(s))`, and C does not say which argument is
  worked out first. Each draw now has its own statement.
- The pinned hashes were first only checked with clang (Linux and Mac),
  which agree with each other. Always run gcc too before pinning.

## 2026-12-29 correction: why the eight-cornered foot rocks

- What stands above about four points "chosen anew among the eight" is
  wrong. The ground keeps up to eight corners, so with eight nothing is
  chosen. The solver works through the corners in ring order, always the
  same way round, and that feeds in a tiny turn. Seven corners do it too;
  up to six, or nine and more, do not. Found with a scene of its own:
  lib/corpora_solum.worklog.md on branch ginger-ale/corpora-tactus-stabilis.
- Whether the plank on barrels has the same cause was not examined.

## 2026-12-29 things wedged in the hole

- Each level was played 60 times by the scripted player with a little
  random error in its steering. Two of 300 runs never ended: a crown of a
  tree sat in a hole narrower than itself; a fountain and crates held each
  other up. They then travelled along with the hole, and pushed other
  things out of the field ahead of it.
- Cure: a thing that has hung over the hole for four seconds (sunk below
  the ground, or small enough to fall and touching nothing high) makes the
  hole widen by a quarter metre a second, by 0.6 m at most, until it
  falls; then the hole goes back to its size. The volume swallowed and so
  the growth is untouched.
- Counting PER THING matters: one counter for all of them ran on while
  different small things passed over, and widened the hole for nothing.
- After it 1000 of 1000 runs end. Mean times: meadow 120.9 s (before
  120.7), orchard 94.8 (99.2), sheepfold 83.1 (82.7), market 59.6 (66.0),
  quarry 55.4 (56.4). The pinned runs of meadow, market and quarry keep
  their bits; orchard and sheepfold changed.
- The scripted player alone does not show this: it takes ONE path. Test a
  level with many slightly different paths.

## 2026-12-29 correction: the merge had broken the glossary

- Resolving the conflict in oratio/glossarium.stml in 1e5e79337 cut a
  heading line in two, so the glossary could not be read and the word
  check said nothing about words at all. The Mac script filtered that
  message away. Redone from the three sources. A check that prints
  nothing has not passed: look at its exit code.

## 2026-12-30 the ghost of the best run

- The best run is saved as its steering, not as a path: about 13 to 22 KB
  per level. The replay gives the same bits, so its last step and the hash
  of the game there prove that level and game are unchanged. Both must
  agree before the ghost is shown for the first time, so the whole run is
  replayed first: up to 400 ms when a level starts, the rest at 40 steps
  a frame.
- Compare finished games only: the hash includes the step counter, so the
  waiting before the first move belongs to the recording too.

## 2026-12-30 the pile

- Everything is let in one thing at a time as soon as its place is free
  (at most one every second step). All at once would start overlapping.
- The sheepfold's pile left out 23558 contacts with the ordinary contact
  capacity. A pile needs far more than a level: 32 per solid part here.
  Watch CorporaNumeri.paria_omissa, nothing else tells you.
- Mean per step 0.4 to 1.3 ms, worst step 2.1 ms (Alienware, one thread).
- The meadow's pile, dropped in the order of the level file, never falls
  asleep: one fence post under the heap rocks at less than 4 cm/s and
  keeps 78 things awake. It cannot be seen. The game does not wait for
  sleep, and the test measures speed instead.
- Tests that give an arena back with piscina_reficere must open credo on
  ANOTHER arena: credo keeps its results there, and they were overwritten
  (33694 false failures without a line saying which).

## 2026-12-30 sounds

- Made by sonitus from a table of numbers, checked by measurement only
  (bin/vorago_specimen soni; probatio_vorago_soni mixes the whole market
  level and its pile at full volume and looks for samples over 1).
  Nobody had listened to them when this was written.
- vorago_soni decides what sounds and is pure; vorago_sonus owns the
  device. Runs without a person (-fixus, -occulta, -quadra, -acta) open no
  device unless -sonus is given. -sonus 0 opens it and plays nothing:
  that is how to check the device part without disturbing anyone.
- sonus_brevis needs an open sonus_ambiens, and that refuses to open
  without a layer. vorago_sonus gives it one that never sounds.

## 2026-12-30 - the pit evens out weights

A thing in the pit weighs 100 kg (m / 100 kg)^(1/3): a 12 kg post 49 kg, a
3.8 t rock 336 kg. With real weights a rock sinks right through a post
under it and the pile never rests (lib/corpora_solutor.worklog.md). The
meadow's pile in level order rested never, now after 11 s. Test:
_sectio_ordinum in probatio_vorago_caverna, 12 shuffled meadow piles, 6 of
them restless with real weights, none now. The levels themselves keep real
weights; recorded ghosts and best times are not touched.
