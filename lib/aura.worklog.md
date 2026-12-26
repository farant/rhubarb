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

## 2026-12-25 - step 4, part 1: cloud sheet

The walker passes `aura.status.nubes` as the sky's cloud cover and
`status.praecipitatio` as the darkness of the cloud base. Drift:
`_auram_curare` moves the sheet offset against the wind direction
(0.8, 0.6) at 6 units per second per unit of wind, and advances the
shape phase by 0.004 per second. New walker option `-nubes 0..100`
forces the cover (the weather kinds only give 5, 85, 92, 95 and
100 percent). The old greying of the gradient and the all-or-nothing
fade of the disc and stars (`e.discus`) are still applied on top;
with clear-day variation (part 3) the disc fade should give way to
the clouds' own cover.

## 2026-12-26 - step IV part 2: cloud shadows

The walker sets `lux->nubium_umbrae = NUBIUM_UMBRAE` (0.7) whenever
the weather is active; the renderer fades it by cover and sun height
(see lib/statua_pictrix.worklog.md). Seen in one raised picture at
`-nubes 50`, 11:00, summer: shaded and sunlit patches of forest and
meadow. Drift over the ground not watched in motion. Next: step IV
part 3, clear-day variation in this library.

## 2026-12-26 - step IV part 3: clear days vary

`aura_meta_partis` (pure, like `aura_genus_partis`) gives the numbers
a part of the day tends to. On a clear part the cloud cover is
`0.03 + 0.42 * (0.5 + place) * r * r`, capped at 0.50; `r` is a
second roll from the same hash with the seed xor-ed (so it is
independent of the roll that picks the kind). Squared: most clear
days have little cloud, a few have scattered cloud. Other kinds keep
their fixed numbers. `aura_metam_propriam_ponere` sets a target from
numbers (clamped); `aura_metam_ponere` now calls it.

`aura_effectus` changed with it: dimming, greying, extra fog and the
brighter ambient now follow `tectum = clamp((cover - 0.45) / 0.40)`
instead of the cover itself, and the disc fades from 0.5 to 0.8
(was 0.2 to 0.7). Reason: with a cloud sheet in the sky and cloud
shadows on the ground, scattered cloud must leave the sky between
the clouds blue and the sun at full strength; the old curves greyed
a 40% sky by 40%. Overcast (0.85) is slightly darker than before
(sun factor 0.08, was 0.34); rain kinds were already at about that.

The walker sets the target every frame (cheap, idempotent) because a
clear part can follow a clear part with a different cover.

Seen: raised summer pictures at 5 / 20 / 42 % (forced with `-aura 0
-nubes N`, which gives the same sky as the library's value), and
natural starts per season with seed 7 (summer: clear, cover 0.19).
Not seen: a change of cover between two clear parts in motion; any
seed but 7. Faults planted: 8, all caught (the ignored-seed one only
after a new step).

## 2026-12-26: AuraMores, and the first module on the registry

The weather's tunable numbers moved out of the functions into
`AuraMores`; `aura_mores_ordinarii` holds the values that were in the
code. Every old function keeps its signature and uses the defaults, so
`probatio_aura` passes unchanged. The `..._morum` variants and
`aura_initiare_morum` take a struct.

- `Aura` keeps a pointer to the caller's struct, not a copy: a changed
  number shows at the next step without starting the weather again.
  The struct must outlive the `Aura`. NIHIL means the defaults.
- A target that changes (say `aura.imber.ventus`) reaches the weather
  when the next target is asked for. The walker therefore starts forced
  weather (`-aura N`) again when a value changes.
- Humidity per kind is in the struct but not declared in the registry:
  "rain is wet, snow is dry" is a rule the code depends on.
- A zero-length fade is a sudden step and all-zero chances give clear
  weather, because a plugin may set either.
- Numbers left as named constants: where the day's cloud amounts start
  (0.5), the rain that wets the ground, the largest step.

`aura` does not include `constitutio`; `aura_constitutio` is the table
that joins them.
