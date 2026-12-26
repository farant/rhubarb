# aura worklog

## 2026-12-25 - weather step 1: the state and its links to light

Fran: "i think the weather will be a function of season + biome + some
random seed type thing."

The library holds four numbers (cloud cover, precipitation, wetness,
wind factor) that move toward the targets of a named kind (serena,
nubila, pluvia, imber, nix). It draws nothing. `aura_effectus` turns
the state into factors the caller applies to its own light, fog, wind
and particles.

Decisions:

- Which kind when is a pure function (`aura_genus_partis`) of seed,
  season, place wetness (0..1), day and part of day (three parts per
  day). No stored random state, so the same day always has the same
  weather and nothing needs saving.
- The "biome" input is one number, how wet the place is. The terrain
  does not yet expose such a value per place, so the walker passes a
  constant 0.5 (`LOCUS_UMIDUS` in tools/ambulator.c). When orbis has a
  wetness field, pass it here.
- Rain waits until cloud cover passes 0.6, so a change reads as clouds
  first, rain second. Wetness rises in under a minute of rain and
  takes about six minutes to dry.
- Snow and rain never mix: a kind of the other nature waits until the
  old precipitation has stopped (`nivalis` flips only near zero).
- In winter the picker turns rain and heavy rain into snow. Snow on
  the ground stays a season matter (Fran agreed); only FALLING snow
  follows the weather.
- Under cloud the sun factor falls to a few percent. Scaling sky
  light DOWN as well made rain look like night. Now sky light RISES
  under cloud (`caelum` up to about 1.4: the sun's light arrives
  diffused from the whole sky) and the painted sky and fog get their
  own darkening factor (`pictum`).

Deliberate breakages: ten planted, eight caught at first. "Part of
day ignored" escaped and got a test. The clamp `pars > 1` in
`_accedere` cannot be reached (steps are at most 0.5 s, shortest time
constant 20 s); left in as a guard, untested.

Not done here: rain particles and sound (step 2), wet ground (step 3),
a cloud layer in the sky picture (step 4). The sky under cloud is a
flat grey gradient.

## 2026-12-25 - step 3: wet ground

The walker copies `aura_effectus().umor` into `StatuaPictrixLux.umor`
in `_auram_in_lucem`. Wetness rises within a minute of rain and dries
over about six minutes after it stops, so ground stays dark for a
while under a clearing sky. A forced kind (`-aura`) starts fully wet
or fully dry; the drying phase was not photographed.
