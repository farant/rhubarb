# LONGINQUA — the far view: draw distance and levels of detail

*Born 2026-12-24. Fran, walking the endless ground: "what do you
think about increasing our draw distance / maybe incorporating some
'lod' type things so you don't have the same visible chunk edge /
pop-in, etc"; and, on order: "i think we can finish the castle stuff
we're doing first but probably the next thing after these steps are
done".*

**Status: design ANSWERED by Fran 2026-12-24 ("that sounds like a good
plan to me": the recommendations of section VIII stand). Nothing
built. Names and numbers are Claude's; section IX lists what is not
verified.**

Depends on: `terrenum.h` (the height and colour functions answer
anywhere), `terrenum_tesserae.h` (the chunk store), `opifices.h`
(worker jobs), `statua_pictrix.h` (the lit renderer and its fog).
The ten GPU rules of `pictura-gpu-spec.md` hold; none is departed
from here.

## I. What is wrong today

Measured 2026-12-24 on the Windows machine, walker travelling at 6
units a second for 40 seconds, cladding on, default settings:

| thing | today |
|---|---|
| tile | 32 units square |
| tiles drawn | 5 out from the middle: 11 x 11, 132 alive |
| view distance | about 160 to 176 units |
| frame | 7.2 ms mean (GPU 5.3: shadows 2.4, scene 2.6) |
| draws | 5,478 parts in 550 draw calls |
| trees | at most 2,628 placed |
| grass | 30 tiles, 596,000 triangles |
| fog at the edge | about 60% of the scene colour still shows |

So the world ends 170 units out, as a square, with the fog only
half hiding it. A castle 400 units away does not exist until its
tiles load. Hills on the horizon are not there. Tiles appear whole,
with their trees, at the edge of the square.

There is frame time to spend: at 60 frames a second the budget is
16.6 ms and we use 7.2.

## II. Intent

Past the detailed square the world goes on as a **cheap far ring**,
out to about 1,000 units, so that hills, forest and castles are
there before the player reaches them, and the edge of detail is
hidden by distance and fog and not by the end of the geometry.

Three rules:

1. **One truth.** The far ring asks the same terrain functions
   (`terrenum_altitudo`, the ground colour, the tree cells) as the
   near tiles. It never has its own idea of where a hill or a tree
   is. What is seen far is what is found on arrival.
2. **Far is its own thing, not a thinner near tile.** A far tile is
   bigger, coarser, has no walk table, no grass, no cladding, no
   shadows cast. It does not go through the near tile's build.
3. **Built on workers, never on the frame**, like near ground since
   the performance pass.

Not in scope: streaming levels of detail for the player-built or
dungeon scenes; impostor rendering to texture; a horizon painted
into the sky; changing the near square.

## III. Step 1 — far ground

*As built 2026-12-24 (library `terrenum_longinqua`); differences from
the first draft are marked "changed".*

A second, small store beside the chunk store: **far tiles** of 128
units (4 x 4 near tiles), a square of them around the player out to
radius 8 far tiles (17 x 17 = 289 tiles, about 1,000 units each way).

- Each far tile is one mesh of one part: a grid of 16 x 16 quads
  (8 units a quad), heights from `terrenum_altitudo`, flat facets as
  everywhere. 512 triangles a tile; 289 tiles are 148,000 triangles
  in 289 draws.
- **Colour**: a 64 x 64 texture per tile (2 units a texel), each
  texel the exact ground colour from `terrenum_color_soli`. Cliff
  faces are the same part with their bare rock colour (changed: no
  separate rock material, no clad rock far away).
- **Water** (changed): nothing is built. The renderer already draws
  water as its own pass without geometry, so far lakes are free.
- **The hole in the middle** (changed). Far tiles are never dropped
  under the near square. Instead the walker tells the renderer a
  rectangle in world x/z (`StatuaPictrixLux.foramen`): the largest
  square of near tiles around the player that are ALL alive
  (`terrenum_tesserae_quadratum_vivum`), shrunk by 8 units on each
  side. Pixels of a far material (`StatuaMateria.longinqua`) inside
  the rectangle are not drawn. While near tiles are still arriving
  the rectangle is smaller or empty, and the far ground shows
  through: there is never a hole.
- **Seam** (changed: no skirts). Far ground is built 1 unit lower
  than the true height, so near ground wins wherever both are
  drawn, and the two overlap by the 8-unit band.
- Far ground casts no shadow and is not in the shadow map.
- **Castle mounds are NOT in the far ground** (changed; the draft
  was wrong). The site index only knows castle sites within 200
  units, so the far store is given no landforms. A far castle hill
  appears when its near tiles do. Moved to step 4 (needs a
  site-cell cache for the far store).
- Season: far ground carries the same season and snow flags as near
  ground.
- Build: one worker job per tile, at most 2 in the queue at a time,
  nearest first. Tiles farther than radius + 1 are dropped.
- The renderer's limit on registered models and textures went from
  512 to 1,024 (the far ring alone is 289).

Measured on this PC (seed 7, 1920 x 1080):

| | far off | far on |
|---|---|---|
| frame mean, standing in forest | 5.45 ms | 6.05 ms |
| frame mean, travelling 12 units/s | 7.91 ms | 8.42 ms |
| all 289 tiles alive after start | - | under 14 s |
| main-thread time of the far store, 40 s of travel | - | 199 ms in all, 4 ms worst call |

Done when: from a hill top the ground runs to the fog in every
direction, a walk in a straight line for 2,000 units shows no hole
and no flash, and the frame mean stays under 9 ms.

## IV. Step 2 — far trees

Forest is most of what makes the far ground read as this country.

- For each far tile, the tree cells are asked exactly as the near
  tiles ask them (same positions, kinds, ages), thinned by a fixed
  rule that keeps the big ones (proposal: keep trees above a size,
  at most 400 a far tile).
- Each kept tree becomes a **far shape** merged into ONE mesh per
  far tile: 2 crossed quads for a broadleaf crown (4 triangles), a
  4-sided cone for a conifer (4 triangles), no trunk. Colour from
  the kind and the season (bare broadleaves in winter are thin and
  grey, conifers stay).
- 400 trees x 4 triangles = 1,600 triangles a tile, about 400,000
  in a full ring, in one more draw per tile.
- No wind, no shadows cast; they receive the sun's colour only.

Done when: a far hillside of pine reads darker and bluer than a far
meadow, and walking towards it the far shapes give way to real
trees without the wood changing shape.

### As built, 2026-12-25

- Shapes: a narrow kind (red spruce) is a 4-triangle cone; every
  other kind, white pine included, is a 16-triangle lump. Crossed
  quads and gems read as spikes beside the real trees.
- No thinning in practice: 292 trees a far tile on average in seed
  7, 634 at most, cap 600. About 84,000 far trees in the ring.
- One part per tree kind in the far tile's model; the store
  recolours live tiles in place on a season change, nothing is
  rebuilt.
- Sizes and leaf colour are measured from the walker's real tree
  models.
- Winter: bare broadleaves are not drawn; conifers are whitened.
- Cost: travelling 7.9 ms a frame with the far view off, 8.6 ms
  with far ground and trees.
- Picture option: `-specula N` (eye raised N units, looking 8
  degrees down).

## V. Step 3 — the hand-over

Two edges need softening.

- **Near square edge.** Today a tile pops in whole. With step 1
  under it the ground no longer pops; the trees and rocks still do.
  Proposal: near trees and rocks of a tile fade in over about half
  a second by a dither pattern in the shader (screen-door, no
  blending, so it costs nothing in sorting), and the far tile's
  trees fade out by the same pattern as the last near tile over it
  arrives.
- **Far ring edge.** Fog density is raised with the ring so that
  the last far tiles are at 5% or less of scene colour: the world
  ends in haze. Proposal: keep today's fog near (it is part of the
  look) and add a second, far term that only starts past 300 units.
- Shallow focus and the cannon's tilt-shift already blur the far
  field; they stay as they are and help.

### As built, 2026-12-25

- The hole's edge is a 32-unit band (`-transitus N`; 0 = hard edge):
  far shapes dither out and detailed things dither in, pixel for
  pixel, by a screen-door pattern.
- Instead of a timed fade per tile, the hole's sides move towards
  the square of ready tiles at 48 units a second, so the band
  sweeps over a newly arrived row.
- Detailed things outside the hole are not drawn (so a far castle's
  walls no longer float); the cannon's arc and target are exempt.
- No second fog term: by picture the existing fog already ends the
  far ring in sky colour.
- Cost: not measurable (8.1 to 8.5 ms a frame on or off).

## VI. Step 4 — far castles and big rock

- **Castles.** The site index already knows every site near the
  player. A site within the far ring whose walls are not built gets
  a far model: the plan's walls and towers as plain boxes and
  cylinders at their age's mean height, one stone colour, a few
  hundred triangles, built by the same worker that builds walls.
  When the real walls arrive it is swapped out.
- **Big rock.** Cliff bands taller than a threshold get a coarse
  rock-coloured mesh from the same volume, a few hundred triangles
  a far tile. Only if step 1's bare cliff colour is not enough;
  judged by picture first.

### As built, 2026-12-25

- **Far castle index.** The walker keeps a second castle site index
  (`castella_situs`) whose window is the far ring plus one far tile
  (1,216 units at the default radius); it searches at most one new
  cell per frame (about 1.4 ms plus the plan), all of them at start.
- **Hills.** The far store takes the far index's landforms
  (`terrenum_longinqua_formas_ponere`); each far tile's job gets the
  ones that touch it. Because the index looks one tile further than
  the ring, a hill is known before its tiles are built; if it is not
  (a cannon flight), the touched tiles are dropped and rebuilt.
- **Walls.** One worker job per far site ages the walls and builds
  one plain model (`castella_statua_murum_longinquum_addere`): a box
  per standing stretch of each wall column, runs of equal columns
  joined, gates and windows left open, one flat colour, 160 to 1,900
  triangles against 4,000 to 49,000 for the real walls. Its material
  is far material, so the step 3 band swaps it for the real walls.
- **Big rock: not built.** In the pictures the bare far ground
  already shows rock hills as grey slopes; no coarse rock model was
  added.
- No rubble heaps, plants or moss on far castles. Odd courses are not
  shifted half a stone, so the far skyline can stand up to three
  courses high over half a stone's width.

## VII. Costs and risks

- **Depth precision.** Not a risk after all: the projection is
  already reversed-depth with an infinite far plane.
- **Shadows.** The shadow box stays where it is. Far ground is not
  in the shadow map, so the shadow edge inside the near square is
  unchanged by this spec.
- **Float tremble far from the origin** (already noted in the chunk
  store) is not made worse or better.
- **Memory.** About 250 far tiles of roughly 60 KB each with trees:
  15 MB.
- **Frame.** Estimate 530,000 more triangles and 500 more draws,
  unshadowed and cheap to shade: 1 to 2 ms. To be measured at each
  step, with the option of a smaller ring.
- **Laptop.** The Mac laptop has not been measured at all.

## VIII. Questions for Fran

1. **How far?** 1,024 units (proposal) is about six times today's
   distance. Further is cheap in triangles but needs thicker fog to
   hide the end, which greys the middle distance.
2. **Fog.** Is a hazier far distance welcome, or should the far
   ring stay crisp and simply stop at a hard horizon line where the
   sky's own horizon colour takes over?
3. **Far trees as crossed quads and cones**: plain, in keeping with
   the flat-facet look, or would you rather have small real models
   (one low shape per kind, instanced) at perhaps five times the
   triangles?
4. **Order.** Proposed: ground, trees, hand-over, castles. Castles
   could come second if seeing them from afar matters more than
   forest.
5. **Near square.** Leave at 5 tiles out, or shrink it once the far
   ring is good (frame time back, less to build while travelling)?

**Answers (Fran, 2026-12-24, accepting the recommendations):** about
1,000 units; haze at the far edge; plain crossed quads and cones for
far trees; order ground, trees, hand-over, castles; the near square
stays at 5 tiles until measured.

## IX. Not verified

- (Read since: reversed depth, infinite far plane.)
- The near ground mesh's quad size was not read; the seam error
  figure is a guess until measured.
- Whether the renderer can discard by a dither pattern without a
  new material flag was not checked.
- The 5 ms far tile build and the 1 to 2 ms frame cost are
  estimates, not measurements.
- The fog figures come from the default density (0.005) read in the
  renderer, not from a measured picture.
- Nothing here was tried on the Mac or on Linux.
- Step 1 as built: the straight 2,000-unit walk was done only by the
  scripted travel option (terrain centre moving at 12 units a
  second for 40 s = 480 units), not by a player; nobody has looked
  for a flash at the hole's edge while moving.
- Step 1 as built: winter and the other seasons were not looked at
  with far ground on. (Looked at since, in step 2: all four.)
- Step 2 as built: seen only from the raised picture eye and the
  cannon view, never walked. The hand-over at the edge of the
  detailed area (lumps beside real trees) is step 3's job and is
  plainly visible from above.
- Step 3 as built: judged in still pictures (look-out, low
  look-out, cannon view, one frame while travelling); the moving
  band and the dither under camera motion were not watched.
- Step 3 as built: the far-edge haze was judged from the look-out
  and ground level in summer daylight only, not at night or dusk.
- Step 2 as built: only seed 7 pine country; the marsh region and
  denser forest (where thinning would run) were not looked at.

- Step 4: far castles were judged in stills from two look-outs
  (summer and winter), seed 7 pine country only; spur and shore
  sites were not looked at from afar. Nobody has walked towards a
  far castle and watched the band swap it.
- Step 4: windows one above another in one column (more than three
  standing stretches) are joined; no test covers it.
