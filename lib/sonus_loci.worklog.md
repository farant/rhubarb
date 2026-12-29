# sonus_loci worklog

## 2026-12-23 - first version

Step 2 of the ambient sound plan Fran agreed ("that sequence makes
sense": Windows output, ambience library, walker, then sound sources in
the world). On the design: "that sounds great"; "yes, lets start
building it".

What it is: a pure library that turns (season, hour, five terrain
factors between 0 and 1) into a gain per ambient layer, timed one-shot
calls, and a reverb setting. It knows nothing about the mixer, devices
or files; the host maps layers to mixer voices.

- **Layers are table rows** (`SonusLociStratum`): base gain, a weight
  per season, an hour window with a fade margin (may wrap midnight),
  and one ramp `{a, b}` per factor (0 at a, 1 at b; a > b falls; a == b
  ignores the factor). Target gain = product of all of those. Adding a
  sound is a row plus a source, not code.
- **Two kinds**: CONTINUUM (a loop; its gain glides to the target with
  a 2.5 s time constant) and VOX (one-shots at random intervals between
  `mora_minima` and `mora_maxima`, with a random left-right position
  and 60 - 100 % of the layer's gain; queue of 8, extra calls are
  dropped). A silent VOX layer does not burn its timer, so the first
  call after it wakes is not immediate.
- First `sonus_loci_promovere` after `sonus_loci_parare` takes the
  targets at once (no fade-in from silence at start); `sonus_loci_statim`
  jumps on demand - meant for the season change under the fade to
  black.
- **Reverb** (`SonusLociAula`): hall size, softness and send for
  one-shots from forest density and rock share - meadow nearly dry,
  forest short and soft, rock long and bright. It glides like the
  gains. Fran's echo idea (a distinct repeat off a tall cliff) is NOT
  here: that belongs to the later "sound sources in the world" step.
- **Default table** (`sonus_loci_strata_ordinaria`), nine rows: open
  wind, forest wind, brook, dawn birds, crickets, frogs, day bird call,
  owl, raven. `fons` names the sound; "ventus" and "rivus" are the
  mixer's generated presets, the rest have no sound yet and the host
  is expected to skip a layer whose source it lacks.

All numbers are Claude's first guesses and nothing has been listened
to: they are meant to change once the walker plays them.

Deliberate breakages on Windows, 15: 13 caught at once. Not caught:
"seed ignored" (the test compared a used state with a fresh one; test
fixed, then caught) and "factor not clamped before the ramp" - a true
no-op, since the ramp clamps its own result; left as is.

## 2026-12-23 - hooked into the walker (step 3)

Fran: "great! yes lets go ahead". All in `tools/ambulator.c`, open
world only.

- At start the walker opens `auditus` with its own mixer (32 voices).
  No output (Linux, no device, `-sonus 0`, headless smoke mode): one
  line, the game carries on silent.
- Each CONTINUUM layer whose `fons` is a generated preset becomes one
  looping table voice. `_sonum_circulare` renders the preset for 9 s
  with its envelope removed, cross-fades the last second into the
  first (equal power) so the seam is not heard, and scales the table
  to a peak of 0.6 - so a library gain means the same loudness for any
  source (the generated wind was about five times quieter than the
  brook before this). Three layers sound today: two winds, the brook.
- Terrain factors are read four times a second around the player:
  forest and rock = mean of the masks at the player and four points 12
  units out; water = nearest of three rings (6, 14, 24 units, eight
  directions) with ground below the water level, as 1 - radius / 30,
  or 1 when standing in water; wind = the walker's wind setting / 0.4.
  The broad-leaf factor is not read yet (always 0; no default row uses
  it).
- Gains go to the mixer at most 20 times a second, only when changed,
  with a 100 ms ramp. Wind layers are multiplied by a slow swell (two
  sines, 0.56 - 1.0) in the walker, not in the library.
- A season change (seen as `tempus_anni` differing from last frame)
  calls `sonus_loci_statim`: it happens under the black fade.
- One-shot calls are drained and counted but not played (no sources).
  The reverb value is computed by the library but NOT sent to the
  mixer yet: nothing sends to the reverb until one-shots exist.
- `-sonus N`: volume in hundredths, 0 off, default 100, up to 200.
- Exit report: the terrain factors last read, each sounding layer's
  gain, the mixer's peak level (asked once a second) and late commands.

Read from the report on the Alienware (summer, 13:00, wind setting
0.16): open ground (-20, 60) forest 0.15, open wind 0.22, forest wind
0.00, brook 0; forest edge (-60, 70) forest 0.40, open wind 0.12,
forest wind 0.10; in water (-110, 10) water 1.00, brook 0.425; after
two season changes to winter brook 0.200 (= 0.5 x 0.4). Mixer peak
0.06 - 0.075 on land, 0.20 by water; late commands 0. `-sonus 0`: no
sound lines. Claude cannot hear: levels and character are Fran's to
judge.

## 2026-12-23 - recordings in the walker; call cutting; ten more layers

Fran downloaded 14 freesound originals (kept unedited in a folder
outside git, hashes in project-specs/sonus-manifestum.md). The walker
loads working copies named `<fons>.wav` from `build/soni` (option
`-soni VIA`); a layer whose file is missing falls back to a generated
preset of that name, else stays silent.

Library: `sonus_loci_voces_secare` cuts one long recording into calls
(tenth-second RMS windows; floor = mean of the windows at or below the
overall mean; a window sounds above 2.5 x floor; gaps under 1 s joined,
under 0.8 s dropped, 0.3 s margin). On the barred owl file (five calls
over crickets) it finds 6; wood thrush first 120 s: 8 (capped); great
horned owl duet: 8 (capped). The default table went from 9 to 19 rows:
frondes, folia_cadentia, ventus_coniferarum, folia_arida,
glacies_ramorum, nox_hiemis, grylli_vesperi, locustae, turdus_mane and
turdus_vesperi (one fons "turdus"), bubo_magnus. All numbers are
Claude's first guesses, unheard.

Walker: files are folded to mono (the mixer's table voices are mono),
converted to 48 kHz if needed, loops capped at the first 45 s and
calls searched in the first 120 s, to bound memory (a 45 s loop is
8.6 MB of f32). Loops get a 1 s equal-power seam and are levelled to
RMS 0.15 (peak at most 0.9); calls are peak-levelled to 0.7 with 50 ms
fades and only the cut calls are kept. Calls play as one-shot table
voices with the library's gain and position and a reverb send from
`aula.missio`; the reverb setting follows `aula` (sent when it moves
by more than 0.02). The broad-leaf factor is read once a second from
the trees in every other cell within 15 units. Start commands take
their time AFTER the file is loaded (three arrived late before).
Loading all 14 adds about 2 s to start-up (10.8 s -> 12.8 s).

Read from the exit report (Claude cannot hear): spring dawn 70 s - 10
calls (thrush, chickadee); spring night in water - peepers 0.45, brook
0.5; summer night - both cricket beds, katydids 0.016; fall night -
crickets, falling leaves, dry leaves, a little conifer wind; winter
night - winter night bed 0.3, conifer wind 0.10, ice 0.01; late
commands 0 in all.

Open: stereo beds (mixer change); the katydid and ice layers barely
sound at this spot (their ramps want more broad-leaf share or wind);
the dawn-chorus and raven layers have no file; calls are not placed in
the world (random left-right only); no cliff echo yet.

## 2026-12-23 (later) - levelling by ear-weighted level; sound sources in the world

Fran asked to check that the base levels of the ambience beds are not
dramatically different. Measured (500 Hz - 6 kHz band, after the
walker's old levelling by plain RMS 0.15 with a hard peak limit of
0.9): six beds within 5 dB of each other (-17.8 to -22.6 dB), but
summer leaves -34, falling leaves -37, dry leaves -38 and ice branches
-50 dB: each has rare clicks 30 times above its average and the peak
limit held the whole file down. Winter night was the opposite: the
file is near digital silence (rms 0.0002) and was boosted about 700
times.

New: `sonus_loci_vis` (level through a one-pole high-pass at 500 Hz
and a one-pole low-pass at 6 kHz) and `sonus_loci_aequare` (scale to a
target of that measure; factor limited to 100, to plain RMS 0.2, to
peaks 4 x 0.9; then peaks above 0.5 rounded by tanh, never above 0.9).
After it, in the walker (target 0.09): brook, crickets, peepers,
summer leaves, conifer wind, evening crickets, katydids all at 0.089 -
0.090; generated wind 0.056 and dry leaves 0.029 (both held by the
plain-RMS limit: mostly rumble); falling leaves 0.058 and ice branches
0.012 (held by the peak limit: sparse crackle); winter night 0.014
(held by the factor limit, intended). So ice branches is still about
17 dB under the others by this measure. It is a recording of separate
cracks, where an average says little; nobody has listened yet.

The numbers (band edges, 100, 0.2, 4, 0.5, target 0.09) are Claude's
first guesses. One-pole filters are a crude stand-in for a real
loudness weighting; good enough to stop 20 dB errors.

`sonus_loci_fontem_locare`: gain and pan for a sound that has a place
(a bleating sheep). Right is (-facing z, facing x): taken from how
lib/mundus_latus.c turns the stick into world motion (screen right =
(cos a, sin a), screen up = (sin a, -cos a)). Not heard by anyone
yet, so left and right could still be swapped in practice.

## 2026-12-25 - rain: a sixth place factor and two beds

New factor `SONUS_LOCI_PLUVIA` (strength of falling rain, 0..1; the
walker passes `aura_effectus().pluvia`). Two continuous layers:
`pluvia` (from 0.03, full at 0.5) and `imber` (from 0.5, full at 1.0),
so heavy rain is the forest rain with the downpour on top. Both are
silent in winter (precipitation is snow then).

Birds stop in rain: `aves_mane`, `avis`, `turdus_mane`,
`turdus_vesperi` carry a falling threshold `{ 0.35, 0 }` on the rain
factor (full with no rain, silent from 0.35). Owls, crows, insects and
frogs are unchanged; that is a guess about what reads right, not from
a source.

Rows written before the factor existed have five thresholds; the
sixth is zero-initialised, which is `{0, 0}` = "ignore this factor".
That is why adding a factor at the END of the enum touches no old row.

The forest rain recording is very quiet with loud single drips, so
the level pass can only raise it about 42 times before the drips hit
the peak limit. If the bed sounds hissy, pick another minute or
another recording.
