# AEDIFICIA — generated buildings and sites

*Born 2026-12-23, from a talk about castle ruins. Fran: "logical
building is the best / almost only way to quality asset generation of
this kind of thing at a certain point"; "'oh this one has stables,
this one has a cistern here, this one has xyz' etc and then it would
sort of solve a floorplan for those 'rolls'"; and on farms: "you would
kind of have a sense of what kind of farm it is, what kind of home /
outbuildings it might have, what kinds of fields, livestock, etc".*

**Status: DRAFT 2026-12-23, revised 12-24 after the castle workbench
tried layers 1 to 6 in JavaScript. Nothing here is built in rhubarb.
Decisions marked (F) come from Fran; the rest are Claude's proposals.
"aedificia" and every other new name is a working name until the word
check has seen it.**

First project under this spec: `castella-spec.md` (castle ruins).
Depends on: `terrenum-spec.md` (ground, chunks), `include/solidum.h`
(volumes), `include/genitor.h` (generators and the preview world).
Section VIII lists what is not verified.

## I. Intent

Places people made, generated so that they look the way they do for a
reason. A castle, a farm and later a village come from one method: who
lived here, what they needed, where the land let them put it, how it
was built, what happened to it since.

Variety comes from those reasons. Two ruins differ because one was a
cavalry post on a flat and the other a watch on a crag, not because
the same ruin was given two noise seeds.

Not in this work: interiors with floors and roofs one can walk under
(the walk table holds one height per cell), people and animals living
in the place, buying or managing a building.

## II. The layers

Each layer is a plain value. Each reads only the ones above it.

| # | Layer | Says | Castle | Farm |
|---|---|---|---|---|
| 1 | *Household* | who, when, how rich, what for | frontier post, 40 men | hill sheep farm, two generations |
| 2 | *Program* | the parts it must have, and their needs | gate, well, hall, stables | house, barn, fold, garden, hay |
| 3 | *Site* | where on the land, and what the land offers | knoll with one easy approach | south slope by a stream |
| 4 | *Plan* | where each part goes: outlines, runs, openings | ring of 7 straight runs | connected house and barn, 5 fields |
| 5 | *Construction* | how it is built, as pieces | courses, facing, core | walls, frame, boards |
| 6 | *History* | what happened, in order | left, robbed, a stretch fell | wing added, field gone to birch |
| 7 | *Geometry* | meshes, materials, walk data | one volume | several meshes |

Layers 1 to 6 are data and logic with no graphics. Layer 7 is the only
one that knows about triangles.

## III. Decisions proposed

- **A1. Logic first, geometry last (F).** Every visible feature is
  decided in layers 1 to 6. Layer 7 may roughen an edge; it never
  decides that something is broken, missing or there.
- **A2. The program is rolled, the plan is solved (F).** The roll picks
  parts from a table for the kind of household. The solver places them.
- **A3. A kind of place is a set of tables.** Parts, needs, distances
  and materials are data. Castle and farm use the same solver with
  different tables.
- **A4. Stone and builders are separate tables (F).** The *stone*
  normally comes from the site's ground, as one more thing the land
  offers. The *builders* (an age or a people) set the forms. Neither
  table knows about the other. The first of each: granite, and
  Garoway's age. An odd site may break the rule and use stone from
  elsewhere, which is then something to notice. Accents such as brick
  are a separate choice, open to every region.
- **A5. Every layer can be looked at alone.** Each has a plain text
  dump, and layers 3 to 6 have a flat picture from a command-line
  tool. Most of the tuning happens there, before any 3D.
- **A6. Same seed, same place, on every machine.** Layers 1, 2, 4, 5
  and 6 compute in integers (`fixus.h`). Each roll draws from its own
  named stream, so adding a new roll does not reshuffle the old ones.
  Layer 3 reads ground heights, which are floating point, so it rounds
  them to a coarse step first.
- **A7. A site is decided above the chunk.** See IV.
- **A8. Fragments must explain themselves.** Each part names what is
  left of it when it is ruined: a stable leaves a drain and a trough, a
  hall leaves a hearth, a cistern leaves a lined pit.
- **A9. A hand-made plan is a plan.** A layer 4 value may come from the
  solver, a sheet, or a player drawing a wall. Layers 5 to 7 cannot
  tell. This is the way into the drawn building Fran wants in the game.
- **A10. Castles first, and no solver code before the second table is
  written on paper.** Section VI does that for the farm, so that the
  part table is not shaped by castles alone.

## IV. Sites on the endless ground

The ground is built in 32-unit chunks, and a chunk may not read a
neighbour (`terrenum-spec.md` T3). A fort is larger than a chunk.

1. The world is divided into *site cells*, much larger than a chunk
   (512 units: castles reach 65 from their center, their hills
   further). The seed and the cell decide whether it
   holds a site, which kind, and which spot. A site lies wholly inside
   its cell.
2. To avoid a circle, there are two heights. The *bare height* is
   today's `terrenum_altitudo`. Sites are chosen from the bare height
   only. The *final height* is the bare height plus what the sites do
   to it.
3. A chunk asks which sites touch it, and gets for each: the ground
   change (level under the walls, a ditch, a worn path), the area where
   trees and rocks must stay out, and its share of the walls.
4. A site's layers 1 to 6 are computed once and kept while any of its
   chunks is alive. They are small. Layer 7 is built per chunk or per
   wall run, off the frame, through the existing work queue.

Levelling is under the walls and buildings only. The yard keeps its
slope: that is how such places were built, and it looks better.

## V. The solver

**A part** has: a name, a size range, what it leaves when ruined, and
needs. A need is one of:

| Need | Example |
|---|---|
| *ground* | flat, dry, low, on rock, on deep soil |
| *near / far* | kitchen near the hall; hay far from the hearth |
| *edge* | latrine on the outer wall, downhill |
| *facing* | chapel roughly east; farmhouse south |
| *reach* | a cart must get to it from the gate |
| *visits* | how often someone goes there in a day |

*Visits* does most of the work on a farm: the more often a thing is
visited, the closer it sits to the house.

**Method.** Place the parts in order of how hard they are to please.
For each, try the candidate spots, score them by its needs, and take
one of the best few by a seeded draw. When a part that must exist
cannot be placed, start again with the next draw. Do this for a
handful of whole plans and keep the best score. If none is acceptable, the
site is refused and the household takes a smaller program.

There are about 5 to 12 parts, so this stays cheap and needs no general
optimizer. Every score keeps its reasons ("stables: +3 flat, -2 far
from gate") and the picture tool prints them.

## VI. The second table, on paper: a farm

A check on the shape of the data, not a plan for building farms.

| Part | Needs |
|---|---|
| house | dry rise, faces south, near water and road |
| garden | next to the kitchen door, sun; visits: many |
| henhouse | near the house; visits: many |
| barn | below and downwind of the house, cut into a bank |
| crop field | the flattest and deepest ground |
| hayfield | gentle slope, cart reach to the barn |
| pasture | rough or steep ground, water, reach to the barn |
| sugarhouse | low in a maple stand, near a path; visits: seasonal |
| woodlot | whatever is too steep or rocky to clear |

What the farm asks for that a castle does not:

1. **Parts that are areas, not footprints.** Fields share borders and
   fill the land. So a part's outline is a polygon, and the solver
   must be able to divide what is left over.
2. **Lines between parts**: walls, fences and lanes. These are the
   *strokes* of `terrenum-spec.md` III.4, produced here as output.
3. **Chains.** The connected New England farm (big house, little house,
   back house, barn) is a row of parts joined end to end. A part may
   name another as "attached to".
4. **Materials from the land.** Stones cleared from a field go into
   the walls around it.

So the part record needs a polygon outline, an optional "attached to",
and a flag for areas. Castles leave the last two mostly unused.

## VII. Open questions for Fran

1. **How common are sites?** One in every few minutes of walking, or
   rare enough that finding one is an event?
2. **Tables as sheets or as C?** STML sheets can be edited without a
   rebuild and could be reused by the panel; C tables are simpler.
   Proposed: C tables until the castle table settles, then sheets.
3. **Should a site have a name and a written history** the player can
   find, or only what the stones show?

### Answers (Fran 2026-12-23)

- **Whose castles?** The "medieval" / Garoway era only, for now. Later
  perhaps "different historical eras" or "different races/cultures", with
  troll, invader and native castles as his examples. A4.

## VIII. Not verified

- The terrain has no rock type yet: granite is assumed everywhere. A
  site can only ask the ground for its stone once regions have one.

- The site cell size (512) is a guess.
- How the ground change enters `lib/terrenum.c`, the grass and the
  walk table has been read only in part. The cost of asking for sites
  in every height call has not been measured.
- The solver has been tried for castle yards only (`castella-spec.md`
  VIII; `exemplaria/castella/fabrica/yard.js`). Five whole plans were
  enough there. Areas that share borders, and chains, are untried.
- Rounding ground heights (A6) makes machines disagree less often. It
  does not prove that they always agree.
