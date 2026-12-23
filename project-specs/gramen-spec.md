# gramen — grass and wind in the endless terrain

Status: APPROVED by Fran 2026-12-23 ("that all sounds good to me"):
renderer changes of 3.3 yes, upward lighting yes. Parting grass:
"possible ... at some point but that's probably not super high
priority. i think more likely would be variations in grass based on
terrain". Turf versus long grass was not answered directly; Claude
reads the terrain remark as: both, varying by place. Nothing built.

Fran: "i'm also thinking about ground cover at some point, do you
think grass is probably best done with shaders somehow these days if
you want some motion"; "would we use some kind of mesh shader to have
trees respond to wind as well?"; after depth blur: "would grass/wind
be the next thing?"

## 1. What we want

- Meadows read as grass, not as a flat green surface. Forest floor
  is sparse, rock and sand are bare, shorelines get taller growth.
- It moves: a slow sway everywhere, with gusts that travel across
  the land so you can see the wind cross a meadow.
- It costs little enough that the laptop still runs the walker.
- The same wind later moves tree crowns (not in this spec's steps).
- Seasons and snow can change it later without a redesign.

## 2. What the code gives us today (read 12-23)

- The renderer already draws in bulk: parts with the same mesh and
  material become one draw with a 64-byte matrix per copy. But every
  copy is collected, culled and sorted on the CPU each frame. That is
  right for a few thousand trees and boulders and wrong for hundreds
  of thousands of tufts.
- A vertex carries position (3 floats) and texture coordinate
  (2 floats). No normals: lighting takes the facet normal from
  screen derivatives ("flat facets stay").
- The lit vertex shader has no time and no wind. Water has a time
  value of its own.
- Terrain answers, for any point and with no shared state: height,
  ground colour, slope, forest density, rockiness, water level, and
  what stands in a 2.5-unit cell (tree, boulder, reeds). Chunks are
  32 units square; 121 are alive around the player.
- Chunk rock is built on worker threads through `opifices` and
  handed back to the main thread. Grass can use the same road.

## 3. Proposal

### 3.1 One mesh per chunk, not one copy per tuft

Each chunk gets ONE grass mesh holding all its blades, built once
from the seed, like the chunk's ground. One draw per chunk, no
per-frame CPU work per tuft. This is the main decision: it keeps
grass out of the collect-cull-sort path entirely.

A tuft is three to five flat blades (two triangles each, tapering),
fanned around a root. No textures with holes: blades are geometry,
which suits the low-poly look and avoids sorting.

### 3.2 No new vertex attribute

The texture coordinate is free on a blade, so it carries what the
shader needs:

- `uv.y` — height along the blade, 0 at the root, 1 at the tip. Wind
  bends by this (root fixed, tip moves most), and colour runs from a
  dark root to a lighter tip by it.
- `uv.x` — a per-tuft random value: sway phase and a small tint
  shift, so neighbours do not move or look alike.

So the vertex format does not change.

### 3.3 A grass shader ("herbosus") — RENDERER CHANGE, needs your yes

A new shader pair beside the lit one, and two new values in the
per-frame block that every scene shader shares:

- `ventus` — wind direction (in eye space) and strength, plus time.
- `venti_unda` — gust wavelength and speed.

Vertex stage: world position of the root -> gust phase -> bend the
blade along the wind by `uv.y` squared, plus a small per-tuft flutter.
It also shrinks blades to nothing over the last part of the grass
range, so grass fades out by getting shorter instead of popping, with
no transparency.

Pixel stage: lit as if the blade faced UP (sun, sky, shadow map
sampled once), not by its own facet. A blade's real facet normal
flickers as it turns; "lit like the ground under it" is the standard
answer and makes a meadow read as one surface. This is a departure
from "flat facets stay" for grass only — say if you would rather see
the facet version first.

Grass does not cast shadows (too many triangles into the shadow map
for almost no visible gain). It receives them.

### 3.4 The wind is one shared field

A small pure function, C and shader agreeing: base direction and
strength for the whole world (later: by weather/season), and gusts
as two crossed moving waves of world position and time. Trees will
sample the same field later, so a gust that crosses the meadow then
reaches the tree line. Sheep, smoke and water ripples could read it
from C.

### 3.5 Where grass grows

Decided per root from terrain data, deterministic from the seed:

- density from the biome and from 1 - forest density (thin in shade);
- none on steep slopes, on rock (rockiness, cliff faces, clad
  rock), on sand near water, under water, in a tree's or boulder's
  footprint;
- height and colour from the biome and a slow noise, so meadows have
  patches; taller and yellower near shores (reeds stay as they are);
- colour starts from the ground colour at that point, so the fade to
  bare ground at range is not a seam.

### 3.6 Budget (first guess, to be measured)

- Full density only near the player: chunks within 2 of the player's
  chunk (25 chunks) carry the dense mesh; the next ring carries a
  sparse mesh with wider blades; beyond that, ground colour only.
- Dense: about 4 tufts a square unit in open meadow, 4 blades each
  -> up to ~32,000 triangles a meadow chunk, ~800,000 in view at
  worst. Forest and rock chunks carry far less.
- Vertices are 20 bytes: a full meadow chunk is about 2 MB; 25 of
  them 50 MB at worst. If that is too much, tufts shrink to 3 blades.
- Built on worker threads; a chunk shows bare ground until its grass
  arrives (rock already behaves this way).

These numbers are the first thing step 1 measures, on both machines.

## 4. Steps

1. **One meadow, no wind.** Grass mesh builder as a library
   (`gramen`), pure function of region + chunk; the grass shader
   without wind; walker draws it for near chunks. Pictures, triangle
   counts and frame times on Windows and the laptop. Decide density.
2. **Wind.** The shared field, the bend in the vertex shader, time in
   the frame block. Judged in motion by you (I can only send stills).
3. **Placement rules** from 3.5, sparse ring and distance fade,
   worker-thread build.
4. Later, not now: tree crowns on the same wind; seasons and snow;
   grass bending away from the character; flowers.

## 5. Open questions for Fran

1. The renderer changes in 3.3 (new shader, two per-frame values):
   yes?
2. Lighting grass as an upward-facing surface, not per facet: yes,
   or facet version first?
3. Look: short tidy turf, or long meadow grass (knee-high to a 3–4
   foot character)? This sets blade height and how much the shallow
   focus has to chew on.
4. Should the character part or flatten grass later (step 4), or is
   that not wanted?
