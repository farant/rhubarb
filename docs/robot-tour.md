# The robot tour

One command plays the real walker the way a person would, hidden and
silent, and says which stops worked:

    ./tools/ambulator_iter.sh

It uses the walker in `bin/`, or another one with `-binarium PATH`. It
takes about two minutes, never opens a person's saves (every tour begins
with a new save in its own folder) and leaves pictures of the stops in
`build/ambulator_iter/`. It needs the asset library: beside the tree, or
named by `RHUBARB_ASSETS`.

    insula:
      BENE   camp until morning (12.0 s)
      FRACTA through the dungeon door: linea 85: meta 435.1 1563.3 ...
    ITER FRACTUM

`BENE` passed, `FRACTA` failed, with the line of the tour file, what was
expected and what was found, and a picture `fracta_N.png`. The last line
and the exit code (0 good, 1 a stop failed, 2 it could not play) say the
whole. Options for the walker go after `--`:
`./tools/ambulator_iter.sh insula -- -lumen 0`.

**Run it on a playtest build before the build is swapped in.**

## What it plays

- `insula`: character list, walking, camping until morning, wheel and
  map by gamepad and by keyboard, a dungeon door, the light and the
  first floor behind it, out again, the flying machine, saving. Then the
  game starts a second time (`reditus`) and everything noted must still
  be there.
- `oppidum`: in the town, into a house, around the room and out.

## Adding a stop

Tours are text files in `tools/itineraria/`. A stop is a few lines:

    statio flying machine
    repete B scaena = terra 6     # B once a second until we are in the world
    preme dextra                  # call the machine
    0 0 0 0 0 3                   # hands off for 3 seconds
    preme A                       # get on
    exspecta volat = 1 5          # must be riding within 5 seconds
    imago 12_volat                # picture

All steps are described at the top of `include/itinerarium.h`. A failed
stop skips the rest of itself only, so begin each stop by waiting for
the scene it needs, as `repete` does here.

To ask the game something new, add one line to `_valorem_itineri` (a
value, such as `volat`) or `_locum_itineri` (a place to walk to, such as
`ianua`) in `tools/ambulator.c`. A new tour is a new file and one line
in `optiones_dare` in the script.

Check that a stop can fail: play it once against a build where the thing
is broken or switched off.

## Repeatable scenes

    ./tools/ambulator_iter.sh -scaenae [NAME...]

plays the short scenes of `tools/itineraria/scaenae.txt` with a fixed
time step, so that the same build does the same thing twice. Each scene
leaves pictures of the listed frames (`quadrum_*.png`) and running
checksums (`signatura.txt`, see `-signatura`). They are for comparing two
builds that should behave the same. They run slower than real time, up
to two minutes each; name the ones you need, and start several at once
with different `-fructus` folders.
