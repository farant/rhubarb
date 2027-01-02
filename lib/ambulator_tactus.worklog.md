# ambulator_tactus worklog

## 2026-12-31 Overworld trial on the iPhone

- Question: does the walker run on a phone on the new island, and how well?
  tools/ios/ludi/ambulator.txt holds the defaults; the app is its own
  (earth.golden.ambulator) with its own save.
- Starts in simple mode every time (-editiones 0 -tuber 0), so a phone that
  cannot hold the full picture can still open the app again.
- Hidden on the Mac at 1398x645, standing still for 90 s: peak footprint
  2538 MB full, 1627 MB simple.
- fenestra_ios.m had no CPU pixel table (NIHIL), and the walker needs one: it
  ended with exit 1 and no message. It is allocated now, never presented.
- The app writes build/ambulator/mensura.txt in its container every 10 s: fps,
  slow frames, graphics time, footprint, peak, memory left before iOS kills
  the process, and heat (0 to 3).
- No sounds are packed; their memory is missing from every number.
- tools/ambulator.c is split on January 1. The hooks there: _notitiam_haurire,
  _tactum_pingere, _mensuram_notare, -tactus, and introitus_currere.

## 2027-01-01 Buttons per activity (layout approved by Fran)

Modes: on foot, surfing, flying, climbing, wheel, map, camp question, skills,
any other menu. `ambulator_tactus_modus` picks one from a status the walker
fills in; the order there says what wins.

- Swapping the button table releases every held button. So variants that change
  while a finger is down share one table and hide entries instead: "Get off"
  (pedalling through lift-off) and "Jump"/"Get on" (running past the flyer).
  Grabbing a wall does swap, on purpose: climbing does not need Jump held.
- While the map is open, a finger outside the buttons is NOT taken
  (`ambulator_tactus_eventum` says FALSUM) and the walker hands it to
  `charta_visus_eventum`, which now knows one-finger drag and pinch.
- Wheel: read `moderamen_tactile_ictum`, convert points to pixels of the 320x180
  table with `pictrix_tabulae_locus` (on iOS it is centred, not stretched), call
  `ambulator_rotam_tangere`; set `rota.per_digitum` after opening.

STILL TO WIRE in the walker, after the split of tools/ambulator.c: fill the
status each step, the wheel tap, and "Picture" -> `pictura_gradum_proximum`
(the walker still flips Potato only, by `tuber_petitum`).

Middle picture (`pictura.media`): at x 247 z 1570 heading 300, 2796x1290 on the
MacBook, mean frame 25 ms full, 14 without depth of field, 10 with scala 0.75
too, 7 Potato. Nothing else gave a clear gain there.

## 2027-01-01, second note: wired, character list, camp

- Wiring lives in lib/ambulator_nexus_tactus.c. New modes: character list (4
  button sets, as in the dungeon), camp night ("Skip").
- `ambulator_pernoctem_rogare` and the wheel treat every button as held until
  the next reading. Touch only sends a reading on change, so the first tap in a
  freshly opened panel was lost. Now a table swapped BY A FINGER sends one
  (empty) reading.
- That reading must never be sent when a real gamepad opened the panel: it
  clears the held button and the gamepad's next reading looks like a new press
  (the camp question answered itself; found by tools/ambulator_iter.sh, which
  plays with a gamepad). So: `digito` is set by fingers,
  `moderamen_tactile_cedere` clears it on any real gamepad reading, and the
  touch layer is silent unless touch is in use.
- The map wants pixels, fingers and mouse come in window points:
  `_eventum_chartae` scales. This also made the Mac mouse drag follow the
  pointer on Retina.
- Seen working in the simulator: wheel, surf, flyer, map pinch, grabbing a
  cliff, Let go, camp, skip, a saved character after a relaunch. Not tried:
  Leap, the skills table, Worlds, one-finger map drag, a real gamepad.

## 2027-01-01, third note: sound packed

`sonus <file> [seconds]` in tools/ios/ludi/*.txt now cuts the file: the ambient
library reads only 45 s of a loop and 120 s of a voice file (SONUS_CIRCULI_MAXIMA,
SONUS_VOCUM_MAXIMA; change both together). 648 MB became 48 MB. Loop lengths and
voice counts are the same as from the originals, loudness within a few percent.
In the simulator: +190 MB memory, same frame rate. nox_hiemis is amplified 100
times, so its 16 bits may add a little hiss; nobody has listened yet.

## 2027-01-01, fourth note: the stick alone runs (Fran)

No Run button by touch. On foot, a stick pushed past 0.70 also reports the right
trigger (the walker's run), until it falls under 0.55; less is a walk. Only the
touch layer does this, so the computers are unchanged. Dash moved to Run's place.
Measured on the 15 Pro Max: simple picture 60 fps for 10 minutes, heat 1, 1.2 to
2.3 GB; medium 29 to 47 fps in most places, heat 2, up to 3.1 GB with as little
as 364 MB left.

## 2027-01-01, fifth note: the cave doors are open on the phone

`-antra 1` in tools/ios/ludi/ambulator.txt. Inside a cave the walker's touch mode
is AMBULATOR_TACTUS_ALIENUS and ambulator_hypogeum_tactum_ponere sets the
dungeon's own buttons. Which buttons the descent needs is now decided once, in
harena_tactus_descensus, for the dungeon app and the walker. Differences in a
cave: no Figure button, Jump says Leave by the stairs up, and the pause has
Play on, Skills and Leave. No new models or sounds: the app already had them.
Simulator, hidden and silent: in through the door by stick, skill tapped, out by
the stairs and by the pause. First entry: one frame of 370 to 470 ms, +140 MB
in the simple picture, +205 MB in the medium one. Medium on the 15 Pro Max had
only 364 MB left outdoors, so caves there are tight; not measured on the phone.

## 2027-01-01, sixth note: processor time in the log, and the faster drawing

The log has `cpu`: process time of all threads per presented frame (clock()).
Joined ffdc26ac6 (Metal binds only what changed; whole models judged once per
frame). pictrix_ios.m includes pictrix_macos.m, so nothing else was needed.
Simulator, simple picture at the cave door, three runs each: 6.8 to 5.1 ms per
frame. Not measured: medium and full; the phone.
Phone, Fran's caves in the simple picture, 28 minutes: 60 fps, graphics 3.5 to
5 ms, 2.3 to 2.45 GB, at least 929 MB left, one 400 ms frame on entry.

## 2027-01-01, seventh note: the medium picture is lighter

Medium now takes land tiles 3 and grass 1 in each direction, as Potato does (was
5 and 2), a 2048 shadow map, and leaves out the smallest things. Kept: 75 %
sharpness, relief, full textures, lamps and lit caves. Mac, hidden, at the
phone's resolution, at the phone's slowest places: triangles 5.0 to 2.5 million,
memory 400 to 750 MB less. Times drift on a warm or busy Mac; of the paired runs
most were faster, by 7 to 35 %, not all. Simulator: 1675 to 1211 MB outdoors,
1879 to 1425 MB in a cave. Seen: far trees and river banks take the simple form
sooner. To measure on the phone. Next lever if it is still slow: scale 0.65.

## 2027-01-01, eighth note: the lighter medium is for the phone only

Fran wants the computers to look the same as before, so `pictura_media_qualitas`
is back to what it was, and the lighter one is `pictura_media_levis_qualitas`,
chosen by the flag `-media-levis`, which only tools/ios/ludi/ambulator.txt
passes. The same flag also caps the land tiles and grass in medium. Numbers in
the seventh note hold for the flag.

## 2027-01-01, ninth note: badgers and carved stones outdoors

Fran wanted both. The phone file now passes `-castra 1 -stelae 1`; `-pugna` stays
0. "Buy" and "Read" are the attack button (SINISTRA) in one place on foot, and
show only where the thing can be done; goods win over a stone, as in `_ferire`.
That button used to be read only with fighting on, so `_bulla_ictus_valet` opens
it when camps or stones are on, and then it never strikes.

Stone mode (AMBULATOR_TACTUS_LAPIS): ONE finger draws, the first to go down off
the buttons; the finger that pressed "Read" does not. Its event is turned from
window points into picture pixels in ambulator_nexus_tactus and goes straight to
the stone. Key hints hide when `per_digitum`. The acorn count moves below the
buttons.

Tried in the simulator: too few acorns, a purchase (prices 0 through an
-additamentum file), moss, both strokes of a letter, Back. Cave camp bought from
in the dungeon app (-cubiculum camp -glandes 60), same buttons; not in a cave of
the overworld app. Cost on the Mac at a camp: 35 to 65 MB, about 0.2 ms. Known: in
caves "Attack to buy" runs under the buttons at the right.

## 2027-01-01, tenth note: fighting outdoors

Fran asked for fighting and sproutlings outdoors. The phone file now passes
`-pugna 1`. On foot: "Attack" (the same place as Buy and Read, which win when
they can be done), "Throw" (hold to throw, drag to aim) and "Weapon" (next
weapon). There is no finger for holding the weapon drawn, so Throw and Weapon
draw it and it goes away 2.5 s after the last one (`ambulator_nexus_tactus_telum`).
While it is drawn the stick does not send the right trigger, which would throw;
so one does not run while throwing.

Tried in the simulator, with a recording to see the moments between taps: three
Attacks beat a slime, Throw throws and the drag turns the view, hearts go and the
character gets up again, a sproutling bought with Attack follows and runs at a
slime. Not tried: a sproutling seen beating an enemy, and any of it on the phone.

Memory in the simulator at the camp, simple picture: fighting costs about 10 MB
(1355 to 1365). Joining e2e10dd1d (small villagers and tools get their old space
back) brought 1365 to 1266. `lapis_licet` is now set in
ambulator_nexus_stelae_agere, since `_lapis_licet` moved there.

## 2027-01-01 (eleventh) - full picture in the caves, and a loading picture

- **`-antrum-plenum`** (phone only, `tools/ios/ludi/ambulator.txt`): caves
  have a picture of their own, `pictura.antrum` (full by default), whatever
  the picture outside is. "Picture" in the cave (the harena tables, hidden
  without the option) turns only that one. The tiles outside keep their own
  settings while inside, so coming out changes nothing in the world.
- Going in already paused under the dark curtain. Coming out froze the
  bright cave for about 0.18 s, so with the option the curtain closes over
  the cave first (150 ms), one fully black frame is shown, and only then is
  the picture changed (`exeundum_antro`).
- Memory (Mac, 2796x1290, whole process): about 200 MB more in the cave than
  the simple picture, returned outside. Floors 1, 4, 8, 12, 16 in harena:
  1011, 666, 693, 976, 703 MB peak. Floor 1 is the heaviest of those.
- **Loading picture**: `tools/ios/Limen.storyboard` is Apple's launch
  screen AND the window `fenestra_ios` keeps above the game until the second
  frame is done, so nothing black shows between. Pictures in
  `tools/ios/limina/`, made by `tools/limen_struere.c` from
  `ambulator_limen.png` and from harena and vorago captures. They are cut,
  never scaled: scaling an Atkinson pattern makes moire.
- `addPresentedHandler` is missing from the simulator SDK, hence "the second
  frame completed" instead of "the first one presented".

## 2027-01-01 (twelfth) - sounds as QOA

`tools/ios/app.sh` packs `sonus` lines with `bin/qoa`, mono 24 kHz: 9.8 MB
instead of 48 for the overworld's 22 files. Peaks are raised to 0.9 because
the game evens loops by loudness and single calls by peak; `nox_hiemis`
keeps its own level (the game's gain limit would be hit). It measures the
same as the WAV packed before (-73.8 against -73.9 dB).
