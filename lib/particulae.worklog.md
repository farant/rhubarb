# particulae worklog

## 2026-12-25 — first version: simulation only, footstep puffs

Fran asked for particles (weather, footsteps, leaves); step 1 is the
library plus footstep puffs in the walker.

The library only simulates: a fixed pool, recipes copied in at
emission (interned, up to 32 distinct ones alive at once; a slot is
free again when no particle uses it), swap-remove on death, its own
random stream. It draws nothing and knows nothing about the world;
ground height comes through a callback.

Drawing decision (differs from what I first described to Fran: one
instanced draw of camera-facing quads with soft fade): the walker
draws each particle as a placed copy of a tiny faceted lump model,
one model per kind. The renderer already batches placed copies of
one model into one instanced draw, so this needed no shader, no new
pass, no blending and no sorting, and the lumps get sun, shadow, fog
and focus blur like everything else. They fade by shrinking, not by
transparency. Cost seen: 8 particles walking, 17 on a landing, draw
CPU time unchanged (1.38 against 1.37 ms). For thousands (snowfall,
rain) each particle is a draw-list entry that the renderer sorts and
batches; that cost is NOT measured yet and may force the dedicated
instanced pass.

A placed model has no per-copy colour, so ground colour is matched to
the nearest of three dust kinds (earth, sand, rock). A grass kind was
tried and dropped: the terrain's ground colour under grass is green
and green puffs looked wrong.

Time step: a step is cut into parts of at most 0.05 s and capped at
0.25 s in total, so a frame hitch does not teleport particles. Tests
that stepped 0.5 s at once failed against that cap (test error).

Deliberate breakages: 20, of which 19 caught after adding one test
(direction not normalised: with spread 0 the second normalisation
hid it; now tested with a long direction and spread). Not a defect:
`particulae_purgare` without resetting the recipe count behaves the
same (unused slots are reused).

## 2026-12-25 — falling things: snow and leaves (step 2)

Added to the recipe, all zero by default: `quadrata` (emit in a
square, not a disc), `spatium_altum` (emission height span upward),
`fluctus` + `fluctus_tempus` (side-to-side drift with a per-particle
phase from `signum`), `arca` (wrap box around a centre set with
`particulae_centrum_ponere`; a resting particle that leaves the box
dies). `particulae_numerus_generis` counts live particles by kind.

Why a wrap box: weather follows the viewer. Particles are not
re-emitted when the viewer moves; one that leaves through a side
re-enters through the opposite side, so density stays even at any
walking speed (and after a teleport: the wrap uses fmod, not one
subtraction).

Measured before building (walker, Windows, vsync on): 4,000 extra
placed lump models left the frame at 14 ms, so placed models carry
snowfall without a dedicated pass on this machine. GPU time itself
is not measured (vsync hides it); weaker machines unknown.

Look, walker side: a LIT lump as a snowflake reads as a grey pebble
in the air, and is invisible on snowy ground. Snowflakes are
therefore emissive (unlit), with the material colour set every frame
from the sky and sun light so they dim and turn blue at night. This
relies on the renderer reading the material each frame. Leaves are
two lit triangles folded at the midrib. Both carry the new material
flag `StatuaMateria.sine_umbra` (no shadow casting; untested in the
renderer suite, seen only by eye).

Deliberate breakages: 11 on the new code, all caught.
