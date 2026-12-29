# ambulator - worklog

## 2026-12-17 - $world as its own program (issue 00634, item 7)

The world had only ever run inside vicus. `ambulator` mounts the same
pane (`mundus_latus`) on the root of a repository of its own and gives
it the whole screen; `tools/ambulator.c` is the window, the pad and the
clock, on the pattern of `tools/quadratum.c`. No shell (testa): the
loop needs the pad every frame, a run without a window, and a way to
leave from a button.

Decisions:

- The pad speaks to the pane in two ways. Direction goes through a new
  call, `mundus_latus_intentum_ponere`, because it lasts. Buttons go in
  as the pane's own keys through the dispatcher, so the writer, the
  action and the recomposition are exactly those of the keyboard.
- The stick has one walking speed, as `mundus` ignores the length of
  the intent. A slower walk for a half-pushed stick would also need a
  slower walk cycle, or the feet slide.
- In a scene the stick steps through the things once per push (past
  0.6, again only after falling under 0.3). The step is tracked in the
  world too, so a stick still pushed at the doorway chooses nothing on
  the other side.
- The sign at a doorway follows the hand used last: [A] or [E].
- The volume is only read. Character and ground choice live in memory
  and die with the program.
- The root element of the repository must be `<mundus/>`: the canon
  comes from the pane's manifest and refuses any other.

A fault found by the test: the pane resets its step clock when walking
starts, which is right in vicus (a standing world ticks once a second)
and cost a whole frame here, where it ticks always. It now resets only
if the last tick is older than one walking tick (33 ms).

Measured on the PC (all of it CPU work), table
960 x 540 on a 3840 x 2160 screen: 11.5 ms a frame while walking -
about 6.5 the world, 4.5 drawing the picture into the table, 0.5
presenting - so it holds 60 a second with little to spare. The first
frame takes 215 ms (level read, ground dithered). At 1920 x 1080 a
frame is 31 ms. Frames in which nothing changed are not drawn.
The Mac mini takes 6.3 ms a frame for the same walk, without a window.
Both systems end it on the same spot; the ground is the same pixel for
pixel, and 167 pixels of the character differ.

The name: `bin/mundus` was taken by the level tool.

Five plants, all red: a held stick that repeats; A that enters instead
of touching; the step not tracked in the world; the clock always reset;
the hand not cleared when focus is lost.

Not seen: a real pad in this program (the tests use made-up entries);
the program on a Mac screen.

## 2026-12-17 — is it darker while walking?

Fran on the television: the colour seems a little darker while moving
and lightens on stopping. Compared five consecutive walking frames: the
ground is the same pixel for pixel, only shifted by 2 or 3 pixels, and
the mean light differs by less than 0.1 %. The program does not darken
anything. The dither (neighbouring pixels of very different lightness)
moves 2-3 pixels 60 times a second; a slow panel, or the television's
motion processing, can average it to another shade. Not settled which:
try the television's game mode.

## 2026-12-18 - X and the right stick

X (MODERAMEN_ACTIO_VISUS, new) presses `v` in the pane: fixed view <->
eye behind the character. The right stick
(`moderamen_lusor_intentum_dexter`, new) is handed to
`mundus_latus_oculum_vertere` once a frame, next to the left stick.
A right stick moved also counts as "the gamepad was used last" for
the doorway sign. Not tried with a real gamepad: the tests feed
made-up readings, and on screen I used simulated keys (v, arrows).
See lib/mundus_latus.worklog.md of the same day for frame times.

## 2026-12-18 - frames go through the graphics card (GPU spec step 3)

On Windows `bin/ambulator` now creates a pictrix surface on its
window and presents EVERY frame through it: the 2D pixel table is an
overlay, as in the demo. `-sine-machina` keeps the old path; on Mac
and Linux pictrix refuses to exist and the old path runs.

P on the keyboard or B on the gamepad switches who paints the free
view: the card (lib/statua_pictrix) or the CPU painter. `-machina`
starts with the card. The fixed view always comes from the CPU.

Measured here with simulated keys (real clearing): card time for the
3D picture 1.0 ms in a 1920 x 1080 window, 1.25 ms full screen 4K;
whole frame 3.8 ms in the window. Full screen reports 9.6 ms, of
which 6.8 ms is the wait for the display inside "present". Zero
debug-layer warnings, zero usage errors, nothing leaked.

Screenshots (`-imago`, the `petitio` file) are read back from the
card, so they show what was on screen.

Not tried: the B button on a real gamepad; a lost graphics device;
the television (Fran has not seen it yet).

## 2026-12-18 - step 4: three painters, and debug keys

P (or gamepad B) now cycles three painters in the free view: CPU,
card with light, card flat (the step 3 picture). `-machina` starts in
the lit one, `-machina-plana` in the flat one.

With the lit painter: O cycles what is shown (final picture, the
`lux` target before tonemapping, the depth target); 1, 2, 3 switch
the sky, scene and tonemap passes off and on. These keys are read in
tools/ambulator.c before the game sees them, and only while the lit
painter is on.

The end-of-run line now reports parts and records separately and the
card time of each pass.

Not tried: any of this on a real gamepad or on the television; keys
were simulated.

## 2026-12-18 - five passes

Keys 1 to 5 switch `umbrae`, `caelum`, `scaena`, `nebula`, `tonus`.
O now walks every target the plan has (lit picture, depth, shadow
map) instead of a fixed list, so a new target shows up without a
change here. The end-of-run line gives five pass times and the
number of shadow-caster parts. Keys simulated only.

## 2026-12-26 - fixed step mode (-passus)

`-passus MS` advances game time by the same step every frame and
paints every frame; `-capturae` and `-capturae-via` save chosen frames
and the program exits after the last (or after `-quadra N`). It runs
without worker threads, sound, query port, gamepad, keyboard or mouse,
and its window stays behind the others. `tools/ambulator_scaenae.sh`
captures a fixed set of scenes and compares two sets. The reasons and
the measurements are in lib/passus_fixus.worklog.md.

Not covered by the scenes: the genitor panel (`-ficta` does not reach
it), and the real "sheep" statue, which is not in the repository's
volume (the script puts another figure in its place).

## 2026-12-26: the walker has a registry

`ambulator_constitutio` creates the registry, installs the weather's
settings, loads plugin files (`-additamentum`), opens the edit log and
answers three read-only questions on the port (`valores`, `valor`,
`explica`). Values reach the game once per frame, before the weather
steps (`_constitutionem_curare`).

The edit log (`build/ambulator/editiones.volumen`) is off with
`-passus` and with the smoke run: reference pictures must depend on the
code and the options only. A log that cannot be opened is reported and
the walker runs without it; a plugin that does not load stops the
start. A plugin named in the log whose file is not given again is
simply absent, and its hand edits stay.

## 2026-12-26: plugins from the option are for that run only; herds

`-additamentum` no longer writes to the edit log: starting once with a
plugin does not switch it on for the next start. The loader says which
plugins it added, and they are switched on in whatever order their
requirements allow. A plugin whose requirement is missing stops the
start with the reason.

Sheep settings come from the registry (`grex.oves.*`). After a change
the walker hands them to the herds (`grex_mores_ponere`) and lets the
herds be looked at again at once instead of within the second.

## 2026-12-26 - query port: commands and the `mandatum` question

`-rogationes 2` lets the port accept commands that change the running
game (`i X Z`, `specta G [I]`, `hora H`, `tempus-anni N`, `aura N [1]`,
`nubes N`); the default `1` stays read-only. `mandatum` (read-only)
answers with the start line of this walker and the start options for
its present view. New start options `-gyrus`, `-inclinatio`, `-minuta`.
`status` gained `iussa`, `opera_pendentia`, `quadra_quieta`, `saltus`,
`saltus_fractus`. The parser, the reasons and what was checked are in
lib/ambulator_iussum.worklog.md.

## 2026-12-26: merge of the port's commands with the registry

`_auram_cogere` (command `aura N`, option `-aura`) started the weather
with `aura_initiare`, which means the built-in settings: a plugin's
weather values were lost from then on, without any git conflict. It now
uses `aura_initiare_morum` with the registry's settings. While a
commanded weather is still flowing to its target, a changed setting
moves the target and does not jump.

## 2026-12-26 - `-occulta LxA`: pictures with no visible window

`-occulta 1920x1080` (64 .. 8192 each way) implies `-fenestra
-machina`, opens the window with `FENESTRA_OCCULTA` and creates the
GPU renderer with a fixed target of that size. Nothing appears on
screen, no focus is taken, and the picture size no longer depends on
the screen. Use with `-imago`, `-capturae` or the `imago` question.
If the GPU renderer cannot be created the run stops with a message
(no silent fall back to the CPU painter, which would give a different
picture).

The 2D overlay table takes its width from the PICTURE's aspect
(`altitudo * L / A`), not from the window. Known wart: on a narrow
picture (800x1400) the top bar and health circles are squeezed,
because the overlay is laid out for a wide table.

Frame time is the same as windowed at 1080p (6.3 ms on the mini);
4K costs 18 ms there.

## 2026-12-26 - `tools/ambulator_imago.sh`: one repeatable picture

Wrapper for the standard picture: fixed step (`-passus 16`) + hidden
window (`-occulta`, default 1920x1080) + one capture (default frame
180), then the file is moved to the name asked for. Walker options
pass through unchanged, so a `visus:` line from the `mandatum`
question can be pasted in. The walker's output stays beside the
picture as `NAME.png.acta.txt`.

Measured on the Alienware (Direct3D): the same command twice gives a
byte-identical PNG; about 25 s per picture, nearly all of it start-up
and building the world in-frame (fixed step builds without threads).

Why frame 180 and not earlier: at frame 2 the far view's hand-over is
still mid-fade over the whole near area, at frame 60 a strip of far
trees at the picture's edge is still dithered; at 180 nothing is.
Pictures are comparable only on the same machine (see the note in
tools/ambulator_scaenae.sh).

## 2026-12-28 - picture sets are taken with a hidden window

`tools/ambulator_scaenae.sh` opened a visible window (`-fenestra`),
while the reference set in use had been taken hidden (`-occulta
1920x1080`). A visible set differs from it in 18 of 32 pictures, by 1 to
6 pixels and one step of 255. It is always the same difference, so
repeating the run does not show it. The proof: one binary, run hidden,
gave all 32 pictures identical to the reference.

The script now takes pictures hidden unless `-visibilis` is given, and
writes the mode to `modus.txt` in the set. `conferre` refuses two sets
taken in different ways, and warns if a set has no `modus.txt`. Why a
visible window rounds differently is not known.

## 2026-12-28 - default world file comes from the asset library

Fran: "not seeing double jump animation". Not a code fault: without
`-volumen` the walker read `build/mundus.volumen`, whose character
models on the Alienware were the first ones, with walk clips only. A
model without a clip shows its rest pose, silently.

Default is now `assets__ambulator/volumina/mundus.volumen` in the asset
library (`-res`, RHUBARB_ASSETS, ../rhubarb-assets). If it is missing
the walker stops and names the path. It does not look at
`build/mundus.volumen`: that quiet choice was the fault. `-volumen` wins
as before. `tools/ambulator_imago.sh` had its own list of defaults and
now leaves the choice to the walker; `tools/ambulator_scaenae.sh` always
passes a copy of an explicit file, so reference pictures are unaffected.

Consequence: checkouts share this file. Opening it leaves the bytes
unchanged today, but `volumen_aperire` runs migrations, so a branch that
adds one would write to it. Work on such a branch with a copy and
`-volumen`.

## 2026-12-28 - slimes and combat (ambulator_pugna*)

The fight is `pugna` as in the fight room, on real ground (`pugna_solum`),
with slimes from `nidi`. Decisions:

- Two owners of the character. While the athlete is LIBER the walker
  moves the body and `ambulator_pugna` copies it in before each 60 Hz
  step; in every other state the fight moves it and writes it back with
  `mundus_corpus_ferre`. Jump and dash presses are read from the body
  (`salire_vult`, `icere_vult`) before the world sees them, so no input
  code changed.
- The dash becomes the short safe dodge only while a slime hunts you
  within 7 units; otherwise it stays the long dash.
- Fight clips come from `assets__harena/statuae/<title>.glb`, which
  replaces the volume's model of the same title
  (`mundus_latus_fontem_personae_ponere`). They are supersets: same
  skeleton, same first 17 clips. A character without the clips (the
  sheep) turns its whole body instead.
- Keys: X on the gamepad strikes, so the season moved to the right stick
  click (key k stays); f dashes, so the focus mode moved to key b.
- `-pugna` is 0 by default with `-passus`: the reference pictures stay
  without slimes, and the scene that presses X still changes the season.
- The sound table in `ambulator_pugna_sonus.c` is a copy of the one in
  `harena_sonus.c` (that one opens its own output). Join them in a
  `pugna_sonus` when the fight room files are free.

## 2026-12-28 - blur strength; looking up

Fran: the blur is too extreme, and the camera does not look up far.

- `acies_visus` (new) holds the numbers that were inside
  `_aciem_in_lucem`. One strength moves three of them like closing a
  lens: smaller blur, wider sharp zone, longer transition. At 1 the
  fields are exactly the old ones; the walker's picture at
  `-acies-vis 100` is byte-identical to the build before (one view,
  1920x1080).
- Default 0.5, setting `acies.vis`. With `-passus` the default stays
  100, so the 32 reference pictures keep their look and stay
  comparable with older builds.
- Keys - and = read the strength from the table, not from the struct:
  the struct changes only between steps, so two presses in one frame
  counted once.
- Looking up steeply moves the sharp zone out to the sky: the character
  is out of the picture then. It reads the player's own tilt, not
  `-suspicere`, so the scenes that use that option do not change.

## 2026-12-28 - the rare mossy golem

- Fran's idea: the fight room's boss as a rarer creature of the walker.
  All fighting is `gigas`; `ambulator_gigas` only says where one lies,
  when it gives up and what a beaten one leaves (three hearts, its place
  empty for `gigantes.mora` minutes).
- `terrenum_saxetum` is almost the same thing as slope, so "rocky AND
  flat" matches nowhere. A place is flat itself and has cliffs 13 units
  away in at least two of eight directions. Cells of 64, a third of them:
  15 golems on the island of seed 7 (50 at `gigantes.pars` 1).
- `gigas` wakes at 12 and sleeps again beyond 40. When the character has
  no hearts left it sleeps where it stands, and while `Pugna.pax` lasts
  its sight is nearly 0, otherwise it would rise again at once. Asleep it
  gets its health back.
- It counts as one creature of `Pugna` (`aliena`). Slime code must skip
  it: drawing, the limit of twelve, the status line.
- The golem's drawing moved out of `harena_gigas_pictura` into
  `gigas_pictura`, its sounds out of `harena_sonus` into `gigas_sonus`,
  so the walker does not link the fight room's picture. One visible
  change there: going back to sleep now takes 1.6 s instead of 0.12 s.

## 2026-12-28 - the golem twice as large, the camera backs away

Fran, after playing: make the walker's golem about twice as large and
ease the camera out while it is awake.

- `gigas_mores_augere` makes a golem N times larger: body, boulder, slam
  and sweep grow by N; warnings, boulder flight and walking by sqrt(N),
  because you have further to run. Health and the height of the wave stay:
  you do not jump higher. `GigasMores.moles` scales the distances that
  were constants in `gigas.c`; at 1 nothing changes, so the dungeon boss
  is the same.
- `gigantes.moles` (2) is a walker setting. The numbers in use are in
  `AmbulatorGigas.mores`; use those for drawing, never
  `constitutio.gigantis`. Wake, give-up, hearing and slime distances grow
  by half as much (`ambulator_gigantis_spatium`): 18 and 60.
- Camera: `gigantes.recessus` (1.9 times the distance) and
  `gigantes.suspectus` (10 degrees further up). Distance alone cut its
  head off. Out in 1.8 s, back in 2.6 s, smooth at both ends, and the
  blur drops to 40 percent, otherwise either you or the golem is unsharp.
- `gigantes.quassatio`: slams, falls and boulders shake the camera, less
  with distance. Time comes from the fight's step count, so fixed-step
  films repeat.
## 2026-12-29 - picture script: no mode, no comparison; odd pictures repeated

`tools/ambulator_scaenae.sh conferre` now refuses a set without modus.txt
(before: a warning). If at most two scenes differ it takes them twice more
with the same binary and volume (cursus.txt, new) and compares every
picture of those scenes. All three runs agree: MUTATA, a real change,
exit 1. They disagree: INSTABILIS, exit 3, still a failure, because a
picture that does not come back can also be a real fault, such as a value
never set. All pictures are kept.

Why: two pictures once differed by 1 and 2 pixels between two sets taken
through a visible window. In hidden mode 18 repeats of those two scenes
(144 pictures; old and new build, empty and filled shader cache) were all
identical, so a first run is not the cause; the cause in visible mode is
unproven. `tools/ambulator_scaenae_probare.sh` tests the script with a
fake walker.
