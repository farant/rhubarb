# genitor worklog

## 2026-12-19 - first generator (birch), interface, picture tool

Direction from Fran: procedural assets are written as code, one
"project" per asset type, with a parameterised preview in the game,
favourite configurations, reference images and notes. This is step 1
of 5: the interface, one real generator and a command-line picture
tool. No in-game screen yet.

Decisions:

- A generator is a pure function of (parameter values, seed, time of
  year). Parameters are declared as data so one preview screen can
  serve every asset.
- Time of year is an input of every generator, not a parameter. A
  favourite will store parameters + seed only; the world asks for the
  four seasonal forms.
- Models are built directly in C with a new mesh builder
  (statua_structor), not through plastica's STML: branching needs
  loops and random numbers.
- The birch keeps two random streams: structure (trunk, branches,
  where leaf clumps go) and leaf fall. Every structural draw happens
  whatever the season, so winter and summer are the same tree. A test
  holds this (trunk vertices byte-equal across seasons).
- The trunk foot is 0.25 below the ground so a slope does not show a
  gap under it.

Finds:

- `ordinarius` and `structura` are latina.h keywords (default,
  struct): both bit as field names. MSVC's errors point far from the
  cause. `magnitudo` as a parameter name bit too (sizeof).
- The CPU renderer (statua_pictura) paints material colour factors as
  written, with no gamma curve; the GPU renderer treats them as
  linear. bin/genitor converts its own copy back to sRGB before
  painting so pictures match the game's colours roughly. Lighting
  still differs from the game.

Not done: preview screen, favourites, notes and reference tabs, world
seasons; terrain still uses its hard-coded trees. Leaf clumps are
plain faceted blobs (no leaf texture). Branches have one level (no
twigs). The birch has not been seen in the game renderer.

## 2026-12-19 (later) - preview world and parameter panel

Fran: the tools should let us try assets in the game while we iterate;
later generators will make modular things (houses, towns), so there
should be a finite "preview world" built by hand or by rule ("a winter
biome with the birch trees").

Built:

- `genitor_scaena` - a small finite level from a description: square
  ground with low hills (two close shades by season), a clear spot for
  the character, and up to 8 placement rules. A rule places `numerus`
  things from one generator and request, in `formae` distinct shapes
  (seeds semen, semen+1, ...), at one point (radius 0) or scattered in
  a disc with a minimum spacing. It returns the ground statue, the
  walk table (0.25 cells, heights of the painted faces, solid cells
  round each foot) and the placed list. The default description is one
  thing at the origin plus a grove of 28 behind it.
- `genitor_tabella` - the parameter panel: rows are the generator's
  parameters, then seed, then season. Pure state + text rows + drawing
  through Mandata. `versio` counts request changes; the caller
  rebuilds when it moves. It knows nothing about the world.
- `mundus_latus_pictorem_superiorem_ponere` - a hook so the host paints its
  own things over the world picture (after the pane's markers).
- `tools/ambulator.c`: `-genitor TITULUS [-tempus 0..3] [-semen N]`
  opens the preview world; the view button (left of the two centre
  buttons) or Tab opens the panel. Panel open: d-pad up/down picks a
  row, left/right changes it (hold repeats), X new seed, Y reset the
  row, shoulders step the season, B closes. Keys: arrows, r,
  Backspace, comma and period.

Decisions:

- Live rebuild keeps the character where they stand. The pane keeps
  POINTERS to the level statue and the walk table, and
  `mundus_latus_locum_dare` resets the body, so it is called once,
  with an empty statue (`genitor_scaena_locus_vacuus`) and a walk
  table the walker owns (`genitor_scaena_solum_transcribere` copies
  each new scene's table into the same memory). The scene itself
  (ground, trees) lives in its own arena, is built anew on every
  change, and the walker supplies its statues for drawing in place of
  the pane's level statue. Old statues are released from the graphics
  card one by one before their arena is destroyed.
- While the panel is open the walker hands the game a blank
  controller reading, so the character stands still and no button
  does two things.
- The season is a row of the panel and also on the shoulder buttons,
  whichever row is selected.

Finds:

- Posting arrow keys to the window from a script needs the extended
  bit (lParam bit 24); without it the window code reads them as number
  pad keys and the panel ignores them.
- A whole rebuild (7 shapes, about 30 placed) is not visible as a
  hitch at 60 frames a second on this machine; not measured.

Not done: the project list (one generator is opened by flag), recipe
files for preview worlds, favourites, notes and references. A tree
changing under the character can leave them inside a trunk's solid
cells (they can walk out; not handled). The panel is painted in the
CPU overlay, small text (6 x 8).

## 2026-12-20 - spreads, bigger panel, settings file, project menu, recipe sheets

Fran, after trying the panel on the TV: text too small; wants the
project list reachable from inside the world; wants Claude to see the
settings he has dialled in; wants heterogeneous scenes (tall and
short, thin and thick trees together).

- Panel scale: the panel is painted inside a scaled `mandata_coetus`
  and `genitor_tabella_scala` picks the largest whole factor that
  fits the picture (2x at 540 lines; 3x does not fit 17 lines). The
  CPU rasterizer scaled rectangles in a scaled group but NOT text, so
  `lib/delineare_mandata.c` now draws small-font text scaled when the
  group scale is above 1. That is a shared file; it compares
  `fons == ZEPHYRUM` (FONS_PARVUS) rather than including fons.h, to
  keep hand-listed subsystem runners building.
- Spread per parameter (`GenitorScaenaRegula.dispersiones`): shape k
  of a scatter rule draws each parameter as value + (r*2-1)*spread
  from its own stream; the random number is drawn even when the
  spread is 0, so changing one parameter's spread does not move the
  others. A rule with radius 0 (one thing) ignores spreads in
  practice because the panel only copies them into scatter rules.
- Settings file: `genitor_tabella_scribere` / `_legere`. The walker
  writes build/genitor/status.txt on every change (values, spreads,
  seed, season, world sheet, position, and a bin/genitor command
  line). `-resumere` reads it back at start.
- Recipe sheets: `genitor_scaena_plagula` reads
  genitores/TITULUS/mundi/*.stml strictly (unknown attribute,
  generator or parameter: refused with a line number). A `<par>`
  FIXES a parameter for that rule; everything not fixed follows the
  panel (`_applicare`), so a loaded world is still live. `forma` is
  added to the request seed so two rules do not make the same shape.
  The sheet's season initialises the panel's season when the world is
  opened; after that the panel owns it.
- Menu: `genitor_index` is a dumb list (title, lines, selection);
  the walker fills it. Left centre button or Tab: in a preview world
  it opens the panel, elsewhere the project list. B in the panel goes
  to the project's list. The walker reads the sheets of a project
  each time its list is opened, so a sheet Claude writes while the
  game runs appears without a restart.
- Entering and leaving: `cursus->tesserae` stays alive while a
  preview world is open; every terrain branch in the walker is gated
  on `!cursus->scaena`, the far-ground hook is removed, and the
  character's position is remembered. Leaving re-curates the chunks
  round that position and gives the pane the terrain's level again.
  From a volume level, `mundus_latus_locum_reddere` (new) drops the
  given level and the pane re-reads the volume's own on its next
  pulse (the character goes to that level's start, not where they
  were).

Finds:

- The overlay hook has to be registered at start, not when the first
  preview world opens, or the project list is never drawn (seen in my
  first picture run: the world loaded, no menu visible).
- `CCCC` is not a Roman numeral latina.h knows (400 is `CD`).

Not done: favourites, notes, references; a sheet cannot yet set a
biome ground or place things by hand other than `<res>`; the list
does not scroll (24 lines at most); a refused sheet is reported on
stderr and in the log only, not on screen; the menu was driven by
keys in my runs, the controller path only by reading the code.

## 2026-12-21 - favourites (electa), notice box, list zoom

Fran: project list should zoom like the parameter panel; "back to the
world" also in the project's own list; then favourites as the agreed
next step.

- **Favourite = values + seed + spreads, no season.** `genitor_electum`
  is the pure text form (`<electum titulus genitor semen>` with `<par>`
  children), `genitor_electa` the store on disk
  (`genitores/TITULUS/electa/KEY.stml`). The KEY (file stem) is what
  recipes reference; the title is display only. New ones are named
  `electum_NNN` / "favourite N" because there is no text entry on a
  controller; Claude renames the file or title when Fran says which
  one is which. Saving never overwrites.
- **Recipes:** `electum="KEY"` on `<res>` or `<sparsio>` fixes every
  parameter and the seed (`semen_fixum`), so the panel stops driving
  that rule; `<par>` after it overrides one parameter. On a `<res>` the
  favourite's spreads are dropped. The reader stays pure: favourites
  come through a lookup callback (`GenitorElectumQuaesitor`), NULL means
  a sheet that names one is refused.
- **Shared strict reader:** the helpers the recipe reader had privately
  moved to `genitor_lectio` so the favourite reader refuses the same
  way.
- **Bug found by the round-trip test:** range checks compared the parsed
  double against the float limit, so a value written exactly at a limit
  ("0.35" against 0.35f) was refused. Now compared as float. Recipes
  had the same bug.
- **Numbers are written shortest-exact** (%.6g if it reads back the same
  float, else %.9g). Panel stepping accumulates float error, so a
  stepped 0.14 is stored as 0.140000015; that is the true value, left
  alone.
- **Notice box** = a second `GenitorIndex` with no selection and its own
  help line, bottom-left, six seconds: used for "saved", "recipe
  refused" (with the reader's reason) and "favourite refused".
- **Rebuild under the character:** after a rebuild, if the character can
  no longer stand where it is, it is moved to the nearest standable spot
  on rings of 0.75 units. Not seen happening in a run.
- **Trap for Claude's own picture runs:** a direct start
  (`-genitor betula`) needs `-liber` as well, or the card renderer draws
  no scene (blank background with panels). Cost half an hour.
