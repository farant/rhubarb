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
