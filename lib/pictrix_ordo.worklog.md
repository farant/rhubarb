# pictrix_ordo worklog

## 2026-12-18 - the frame plan (step 4 of project-specs/pictura-gpu-spec.md)

Rule 5 of the spec: a feature is a pass; a pass declares what it reads
and writes; any pass can be switched off, shown and timed alone.

What it is: a fixed list of named targets (all the size of the
picture) and an ordered list of passes. A pass names up to three
targets it reads, a colour target and/or a depth target it writes,
and a function. `pictrix_ordo_currere` runs the active passes in the
order they were added, sets the target before each, and times each
with one of pictrix's timer slots.

Decisions:

- **Nothing carries over from the previous frame.** A target that a
  pass reads, or writes without asking for a clear, and that no pass
  has written yet THIS frame, is cleared by the plan first (colour to
  zero, depth to zero = far, since depth is reversed). So switching a
  pass off leaves an empty target, never last frame's picture, and
  the passes after it still run. This is what makes "switch a feature
  off" safe without each pass knowing about the others.
- **No pass is skipped because an input is missing.** It gets the
  empty target. A pass that cannot work with an empty input has to
  say so itself.
- **The window is a target with a reserved name** (`"fenestra"`). A
  pass that writes it gets the viewport set to the picture rectangle.
  It cannot be read and cannot be combined with a depth target.
- **Showing a target** (`pictrix_ordo_monstrare`): passes that write
  the window do not run; instead the named target is drawn into the
  picture rectangle. RGBA8 as it is, RGBA16F converted from linear to
  screen colours (no tonemap, so values above 1 clip), depth as grey
  with a 0.35 power so distant things are not all black.
- **Order is the order of addition.** No sorting by dependency. With
  three passes a graph solver would be machinery without a user; the
  declarations are there for when it is wanted.
- Targets are created on the first run and recreated when the picture
  size changes or a target is declared later. Old ones go through
  pictrix's delayed release.
- Limits: 12 passes, 12 targets, 3 reads per pass, names under 32
  characters. Timer slots: `horologium_primum` .. + 12 (the last one
  times the "show" blit).

Not built: targets of another size than the picture (half-size
buffers, shadow maps - step 5 will need one), several colour targets
in one pass, reading the depth target while testing against it.

Tests (probationes/probatio_pictrix_ordo.c, software device): order;
a switched-off writer leaves the target EMPTY; nothing accumulates
across frames, for colour and for depth; each target form shown;
every refused declaration; resize recreates targets with the same
live-object count; timings.

## 2026-12-18 - fixed-size targets

`pictrix_ordo_metam_fixam_declarare` declares a target whose size
does not follow the picture (the shadow map). A pass's colour and
depth targets must agree in size, checked when the pass is added.
The pass callback now gets the size of what it writes
(`metae_latitudo`, `metae_altitudo`), so a pass never has to know
whether its target is fixed. Shown through `pictrix_ordo_monstrare`
a fixed target is stretched into the picture rectangle. A
resize of the picture leaves a fixed target at its size (tested
through the live-object count and through a depth target of the
declared size that must be accepted beside it).

## 2026-12-19 — the overlay shader comes from the shader language

`FONS_MONSTRATORIS` is gone. The source is
`lib/umbratores/monstrator.umbrator` (it includes the shared
full-screen triangle `triangulum.umbrator`); the HLSL text and the
block struct are generated into `include/pictrix_ordo_umbratores.h`
and `lib/pictrix_ordo_umbratores.c` by
`./tools/umbratores_generare.sh` (generata gate). `Monstratio` is
now a typedef of the generated struct.

Checked: probatio_pictrix_ordo passes unchanged; the shadow map
shown through the overlay was looked at once in the walker. Seven
deliberate breakages in the source: five caught. NOT caught, both
gaps in the existing test and not fixed: swapping the colour
channels in the plain mode (mode 0), and the dark-end constant
12.92 of the screen conversion.

## 2026-12-19 — the two overlay-test gaps closed

`probatio_pictrix_ordo`, section `monstrare`, has two new steps: a
target of colour (1, 0.25, 0) shown as it is must come out
(255, 64, 0) (the old green-only target could not see swapped
channels), and linear light 0.003 shown through the screen
conversion must come out 10 (the straight part below 0.0031308;
10.0 for 12.92 gives 8). Both shown red by re-applying the
breakages.

## 2026-12-29 — passes that say they are empty

A pass may give `vacat(contextus)`. When it answers true the pass does
not run at all: no target is bound, loaded or stored. Before, an empty
pass still cost a full-screen load and store, which a tile GPU (the Mac
mini) feels. A target that only skipped passes would have written is not
cleared for its reader; the reader gets texture handle 0, as for a pass
that never existed. A target that another pass did write is read as usual.
