# harena_carrus worklog

## 2026-12-28

- The cart only knows one input, so the proof is a search over "jump now or
  not, hold how long". It is stricter than the game: rails end 0.5 earlier,
  obstacles are larger, and each jump must work for at least 8 steps in a
  row. It runs from the start and from every lantern, for both cart
  positions. Then the found jumps are replayed with the real rules.
- 1200 tracks (depth 1 to 20, 60 seeds each) could all be finished. The
  tightest jump window was 12 steps (0.2 s). About 31 ms per track.
- Game and proof move the cart with the same function
  (`harena_carrus_corpus_gradi`). Do not add a rule to only one of them.
- Two carts roll 2.5 units apart on one track. They cannot separate, so
  there is no shared zoom and no leash as on the platforming floors.
- The acorns lie on the arcs of proven jumps, so all can be collected.
- `pugna_gradi` never runs here either: the athletes are written from
  outside, as in `harena_saltus`.

## 2026-12-28 (night): longer jumps, hills, zoom (after Fran played it)

- Jump: a tap is as before (1.5 high). The upward speed falls fast to 5 and
  is then nearly constant while the button is held, so height follows the
  hold time: 20 steps 2.7 (the old maximum), 46 steps about 4.4.
- Speed depends on the place only (slope of the tract), never on what
  happened before. So step n is always at the same x and the proof stays a
  search along one line. Do not add speed that depends on the player.
- A jump keeps the vertical motion of the slope (`clivi_vy`). Without it a
  jump on a steep climb would hardly leave the rails. Landing compares with
  the motion of the rail below, so a cart rising out of a climb is not
  pulled onto a ledge from beneath.
- "Fallen" is now measured from the lower of the last rail and the rail
  below, because one can fly far down a hill.
- Sections 2, 5, 8 are hills: climb and drop, a broken crest, a valley with
  a rock, a drop into a gap. Slope at most about 1.2.
- Zoom comes from the track alone: the range of rail heights from 5 behind
  to 19 ahead must fit. Flat sections stay at 1, hills reach about 1.9.
- 1200 tracks all finishable again, tightest window 9 steps, 134 ms per
  track on the Alienware.

## 2026-12-28 (later): momentum (Fran: "as it is when you jump you slow down immediately")

- This replaces "speed depends on the place only" from the entry above.
  Each rail now has a speed it asks for (`harena_carrus_velocitas`) and the
  cart moves towards it: +14 per second, -6 per second. In the air the speed
  does not change, so a jump off a hill flies further, and the cart slows
  down only after landing.
- The proof still walks one line, the common ride of a cart that never
  jumps. A jump leaves that line with another speed; after landing it is
  simulated rolling until its speed matches the line again, and only then
  counts as an exit to that node (`_cursum_repetere`). A rock or a gap met
  before that rejects the jump. This is stricter than the game, where one
  could jump again earlier. Overshooting a rail is thus covered.
- A partner who returns gets the speed of the one still riding.
- 1200 tracks finishable, tightest window 9 steps, 142 ms per track.

## 2026-12-28 (later still): downhill jumps (Fran: "you barely jump up at all")

- A jump took over the vertical motion of the rail in both directions, so
  downhill the fall ate the jump. Now only the upward part is kept. Going
  down, the height above the take-off point is the same on every slope
  (1.55 for a tap, 4.22 for the longest hold). Going up, the height above
  the rails is the same; without the rail's motion a steep rail would catch
  the cart at once.
- Downhill jumps are therefore long: 31 units instead of 11 for the longest
  hold on the steepest slope. The fall limit went from 20 to 30 so the cart
  catches up with a falling rail.
- 1200 tracks finishable, tightest window 8 steps, 191 ms per track.
- Camera: a long jump off a steep drop flies up to 19 above the rails,
  and those left the picture half of the time. While the cart is more than
  5 above the rail below (impossible on the flat) the zoom takes the cart
  itself into account, up to 2.4 (`_alte_volat`).

## 2026-12-29 - sparks, rolling, music

- `harena_carrus_rotae` (0..1) is the one source for both the sparks and the
  sound: 0 in the air, before the start, off the track. It only reads, so
  rules and replays are unchanged.
- Sparks use ONE constant particle receipt (the pool counts distinct
  receipts); speed goes in through the impulse. The first try had sparks too
  small and too yellow to see in stills; they are 0.3 units and orange now.
- Clacks: rail joints every 6.5 units, both axles, so "clack-clack" about
  every 0.76 s on the flat.
- The roll was as loud as the music when mixed offline; lowered to 0.30.

## 2026-12-29 (later) - after Fran's first ride

- Sparks floated above the cart on low track: `_particulas_locare` in
  harena_pictura.c kept every piece at y >= 0.03, the flat dungeon floor.
  The track goes below 0. `HarenaOculusLateralis.sine_solo` (cart and side
  floors) switches that off. To see it: `-carrus -automaton`, frame 2050 of
  the default seed is a landing below 0.
- The first landing sound was a sawtooth at 310 Hz, a buzz. Now three
  layered versions (`ILLISUS` in harena_sonus.c), chosen by the setting
  `harena.carrus.illisus` 1..3 while playing, louder after longer flights.

Fran chose version 1, the soft wooden thud (2026-12-29). It is the default; 2 and 3 stay behind the setting.

## 2026-12-29 - the stretch seen from behind (Fran: "kind of like temple run / subway surfers")

- One stretch per ride (section 4; a second one from section 7 on when the
  ride is long enough), right after a lantern, so a death comes back to its
  start. New module `harena_semitae` (rules and generator); the main track
  is a flat piece of rail there, so jumping, gaps and the old proof are
  unchanged. The robot rides every stretch with stricter margins as part
  of `harena_carrus_campum_probare`.
- Calm: the camera turns for 1.2 s, the first obstacle comes 1.5 s after
  the rails are fully apart. After the last obstacle the rails join, then
  the camera turns back, then a normal section begins with its lantern.
- `conversio` (0 side, 1 behind) depends on the place, but moves at most
  0.04 per step, so coming back to a lantern does not jump.
- The camera orbits the cart (`HarenaOculusLateralis.gyrus`). The right
  cave wall would stand between the side camera and the cart, so it slides
  in while the camera turns.
- Light from behind had to run exactly along the corridor: with any
  sideways part the endless cave walls put everything in shadow.
- Beams had planks up to 3.4 and hid the cart when the camera passed; now
  2.4, and jumps in a stretch are capped below that.
- Straight there: `bin/harena -semitae`.

## 2026-12-29 - longer grace after the end of the rails (Fran: "a little more tolerance for coyote time")

Compared with https://learning-minecart.netlify.app/ (read only, nothing
copied). Its numbers depend on the display: it steps per frame, and as read
its loop is started three times, so 180 steps/s at 60 Hz.

| | theirs (60 Hz) | ours |
|---|---|---|
| speed, carts/s | 6.6 | 4.4 to 5.5 on the flat |
| last jump | when the whole cart is off the track, 0.076 s after its middle | was 0.07 to 0.08 s after the middle, now 0.13 to 0.15 |
| press before landing | not kept | kept 0.12 s |
| jump, short press | 0.8 cart, 0.2 s | 0.8 cart, 0.5 s |
| jump, full press | 3.6 carts, 0.6 s | 2.3 carts, 1.2 s |
| landing | any part of the cart, up to 0.2 cart too low | middle of the cart, up to 0.3 cart too low |

- Their cart stays level until its rear is off; ours starts to drop when
  the middle passes the edge. The back wheels (0.58 behind the middle) leave
  after about 0.06 s, so the old grace (`MORA` 5) ended just as they did.
- `MORA` is now 9. Measured on 120 tracks (floors 1 to 13, 2155 gaps):
  at every step of the grace some length of press still crosses the gap,
  with 5, 7, 9 and 11 alike, and the generated tracks are identical, since
  the robot never uses the grace.
- Not changed: their landing is more generous (the front corner is enough).

## 2026-12-31 - bends, broken rails, parting ways, floating hearts (Fran)

- A stretch is now a list of `partes`: three plain rows, then two (floors
  1 to 3) or three of FLEXAE, FRACTAE, DIVISAE in an order from the seed,
  each opened by 1.1 s of calm.
- The rules stay on a straight line (x along the way, z by rail).
  `harena_semitarum_locus` alone knows the bends: rails, obstacles, acorns,
  walls, camera, sparks and the players' places ask it. So collisions, the
  robot and the generator proof did not have to learn curves.
- FRACTAE: old and new rail overlap 0.78 s, so there is time to change.
  Over a gap a cart holds 6 steps, and does not fall while still sliding to
  another rail. A fall costs a heart and returns to the start of that part,
  not to the lantern.
- DIVISAE: the rail chosen at the split is kept. 1, 2 and 3 obstacles, with
  3 acorns each; speed up to 1.3 times. Never wagons there, as nobody could
  steer around them. The generator proof rides all three ways.
- The main rail under a stretch is still physics, but is no longer drawn:
  the picture builds the three rails per 24 units from the same function.
- Signs hang above the arch: below it they hid the cart as the camera
  passed.
- Hearts: places are fixed by the track (highest jump of each third of the
  ride, and after the last obstacle of the hardest way). Whether one floats
  is decided once, 120 units ahead: 22 in 100, plus 18 for each heart
  missing, at most 76. Heals the taker, else the friend, else 5 acorns.
- Rides on floors with two stretches now take about 3 minutes.
