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

## 2026-12-21 - families: a shared parameter set (granite step 1)

Step 1 of `project-specs/granitum-plan.md`. Fran's granite document
(`project-specs/granitum-spec.md`) describes ONE rock from which the
surface, boulders, cliffs and landforms all come, so its parameters
cannot belong to one generator.

- **Family (`GenitorFamilia` in genitor.h):** a shared parameter
  table, its groups (contiguous ranges with a title), names for
  enumerated parameters, and derived values with a function that
  computes them. A generator points at a family; its full parameter
  series is the family's parameters FIRST, then its own.
- **Accessors replace direct table reads:** `genitor_parametra_numerus`
  and `genitor_parametrum(g, k)`. Every reader outside the generators
  themselves (panel, favourites, recipe reader, scene, tool, tests) now
  goes through them. `g->parametra` / `g->parametrorum` mean the
  generator's OWN parameters only - reading them directly in new code
  silently drops the family's.
- **The family is a const object** (`GRANITUM_FAMILIA`, extern), so a
  generator's static initializer can name its address. A function
  returning the family cannot be used in a constant initializer; a
  lazily filled mutable static would have worked but adds state.
- **Mineral fractions are weights.** The document says the five
  fractions sum to 1, each inside its own range. Making the panel
  renormalise while one dial moves would move the others under the
  user's hand, so the five parameters are weights inside the
  document's ranges and the true shares (weight / sum) are DERIVED and
  shown read-only. This is my reading, not the document's wording.
- **Derived rates 2.4:** grain size is mapped to 0..1 giving each of
  the document's three classes a third (the classes grow roughly
  logarithmically; this avoids the machine's log). Rounding = 0.7 x
  grain + 0.3 x dark minerals - the weights are MY estimate; the
  document only says it rises with both. Rust = dark minerals; edge
  sharpness = 1 - grain.
- **Panel groups:** with a family the panel shows one group at a time
  (header `< 2/5 2.2 colour >`), then seed and season; the last group
  lists the derived values, dimmed, not selectable. LB / RB (and `,`
  `.`) switch group when groups exist, else they still change the
  season; the season stays reachable as its own row. The panel keeps
  the height of its tallest group so it does not jump.
- **`electus` is still a global row index** (parameter index, then
  seed, then season); movement steps through the rows the current
  group shows (`genitor_tabella_visi`). Code that sets `electus`
  directly must pick a shown row.
- **Enumerated values in files are numbers** (`valor="3"`), names only
  in the panel. Not done: names in favourites and recipes.
- **The granite generator for now** paints a block with the MEAN
  colour of the minerals (shares x mineral colours, mixed in sRGB, not
  linear light - fine for a preview). The surface proper is step 2.
  Block sizes are in feet as in the document; 1 world unit = 2 feet.
- **`genitor_moles`:** the block builder moved out of genitor_lapis so
  both generators share it. No behaviour change (the lapis tests pin
  the vertices and coordinates).
- **Capacity:** granite uses 18 of the 32 parameter slots. The whole
  document will not fit; `GENITOR_PARAMETRA_MAXIMA` has to grow (it
  sizes the request, the panel and the favourites) before sections 3
  and 5 are declared.
- **Not solved:** a second generator of the family. Favourites are
  stored per generator directory (`genitores/granitum/electa`) and the
  reader refuses a parameter the generator does not have, so a boulder
  generator with other own parameters could not read a favourite that
  carries the block's. Decide at step 3: store family favourites under
  the family and have each generator ignore own parameters of its
  siblings.

## 2026-12-23 - yellow birch (betula_lutea): a species of the birch generator

Fran: "we might do yellow birch at some point too" (12-22); "yes,
lets start on yellow birch" (12-23).

Not a new generator file: `lib/genitor_betula.c` now builds from a
`BetulaSpecies` record (leaf colours per season, leaf size and fall
per season, twig colour, how fast branches shorten upward, base
flare, sideways stretch of leaf clumps, which bark painter). Two
records, `SPECIES_ALBA` (the values the file had before, so paper
birch is unchanged - pictures of seed 7 in four seasons byte-identical
before and after) and `SPECIES_LUTEA`. Two `Genitor` entries share
the parameter KEYS (same order) with different ranges and defaults:
yellow birch is taller (11), stouter (0.28), branches more spreading
(58 degrees, length 0.34, droop 0.3), bigger clumps.

Bark (`_corticem_luteum_pingere`): bronze-yellow rows drifting to
silver, long dark lenticels, CURLS - a bright strip with a shadow row
under it and a raised end - and grey plates on the lowest fifth. The
"maculae" parameter means curl amount here.

All numbers are Claude's, judged on tool pictures only. Known
weakness: the winter silhouette is the paper birch's mast with
straight side branches; a real yellow birch forks. Stilt roots over
rocks: Fran's separate later project. Not yet in the terrain.

## 2026-12-23 - birch forking (parameter "furcae")

Fran, on the mast-like winter outline: "sure, lets add more forking
limbs that sounds good". New last parameter `furcae` (0..1) on both
species; paper birch defaults to 0 and stays byte-identical (fork
randomness has its own stream, `RIVUS_FURCARUM`, so 0 draws nothing
from the structure stream). Two effects: each side branch forks once
with probability `furcae` (a secondary branch from an inner node,
sideways and a little up, 45-65 % of the length); above 0.3 one large
ascending limb leaves the trunk at 42-58 % of its height, above 0.75
two, each forking three times. Yellow birch defaults to 0.6; its leaf
clumps per branch went 4 -> 3 to keep a default tree near 2,300
triangles (it reached 2,850). Limbs use the twig material (dark), not
the bark texture - visible in winter; left as is.

## 2026-12-23 - birch stilt roots (parameter "grallae")

Fran: "great lets commit and push then start on stilt roots". Layer 1
of the root plan: a tree that grew on a stump or log now rotted away.
New last parameter `grallae` = height of the gap in world units
(0..2, default 0 on both species; under 0.05 nothing changes and both
birches are byte-identical in pictures). The trunk base is lifted to
that height; four to six roots (own random stream `RIVUS_RADICUM`)
leave the base, knee outward, and go 0.35 under the ground at about
one gap-height plus 1.5 trunk radii out; an inverted cone closes the
trunk underneath. Roots wear the dark lowest rows of the bark
texture. First version had roots 0.42-0.58 of the trunk radius and a
lower knee: read as spidery; now 0.55-0.78 and a higher knee.

Walker: every third yellow birch shape stands on stilts (0.5 - 1.4 by
age) and its obstacle radius grows by 0.35 x the gap. No terrain
knowledge: on a slope the downhill roots may hang short of the
ground or the uphill ones sink. Layer 2 (roots draped over a boulder,
combined asset) not started. All numbers Claude's.

## 2026-12-24 - birch on a boulder (generator "betula_in_saxo")

Fran: "great! yes, lets go ahead with birch on the bolder". Layer 2
of the root plan, as a COMBINED asset: the generator makes its own
granite boulder (one joint cell through `genitor_saxum_cellulam`,
the boulder generator's defaults except size and roundness, no late
breaks), seats a yellow birch on top, and leads roots over the rock
into the soil. It lives in lib/genitor_betula.c because it needs the
birch internals; `_opus_parare` was split out of `_speciem_gignere`
for it (paper birch picture hash unchanged).

Roots: `_rupis_superficies` casts straight down onto the rock's
triangles (highest hit + its normal). A root walks outward from the
trunk in 0.28 steps with a little wander, each point pushed 0.4 x its
radius out along the normal. Where the height changes by more than
0.10 between samples, or the sample falls off the rock, the step is
halved (down to ~0.04) - without that the chord cut through the
rounded shoulder and the root vanished into the rock. Past the edge:
one point half way down beside the face, then 0.35 under the ground.
A straight-down cast cannot see under an overhang: there the root
hangs free.

Materials: tree as yellow birch (wind), then a second bark material
WITHOUT wind for the roots, then the rock's baked material. Keys:
the yellow birch keys in order ("grallae" here = trunk base above
the rock, "trunci" ignored), then "saxum" (size), "rotunditas",
"radices" (count). Not in the terrain or the walker yet; no collision
story yet. All numbers Claude's.
