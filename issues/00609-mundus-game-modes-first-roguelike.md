<!-- issue 00609 | source: tabularium 01M7E9AY5VE4FX6CB2TFPH7Z8A | written 2026-12-15 -->
# mundus: game modes per scene; first game a simple roguelike / action RPG

slug: mundus-game-modes-first-roguelike
tabularium id: 01M7E9AY5VE4FX6CB2TFPH7Z8A
kind: wanted (natura: visio, a vision)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-15   last event: 2026-11-15
tags: mundus, plastica, graphis, ostium, visio
within: none
blocked by / blocks / follows / relates to: none

## Description
Fran 2026-11-14: mundus [the walkable world] grows "game modes"
applied to different scenes ("a cross between evoland and warioware
and hypercard"); the first game a simple roguelike / action RPG with
leveling and equipment; more layers later (Pokemon, Slime Rancher,
Stardew Valley kinds). Some layers work in any common 3D environment
(build, garden, fight mobs); some are a mode change on entering a new
scene. Levels: "a combination of hand built places or modules and
levels that are generated from smaller pieces or from prebuilt
modules + smaller pieces".

Shape Fran agreed to (wording Claude's): mode = what a scene is and
how input works; layer = rules inside a mode over shared state; a
character record (level, equipment, inventory) outlives mode changes.
Pieces / modules (footprint + openings) / places, one sheet format.
Hand-built outdoor hubs; generated flat-floored levels behind
doorways (ostium); seed stored with the run; a generated level proven
walkable or reseeded.

Asset tools this implies, in Claude's order: (1) jointed figures with
motion (walk, attack, hurt, die) in-house; (2) items and equipment,
icon rendered from the model; (3) data sheets for creatures, items,
loot, level curves; (4) sound effects; (5) small effects. Fran's own
asset ideas, later: 3D models as "clip art" pieces in graphis
pictures (place, rotate, layer); dither style and ink set per piece
(monotone / duotone), inherited through groups, error [dither error
diffusion] stopped at piece boundaries. Nothing specced yet.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: mundus: game modes per scene; first game a simple roguelike / action RPG

corpus: Fran 2026-11-14: mundus grows "game modes" applied to different scenes ("a cross between evoland and warioware and hypercard"); first game a simple roguelike / action RPG with leveling and equipment; more layers later (Pokemon, Slime Rancher, Stardew Valley kinds). Some layers work in any common 3D environment (build, garden, fight mobs); some are a mode change on entering a new scene. Levels: "a combination of hand built places or modules and levels that are generated from smaller pieces or from prebuilt modules + smaller pieces".

Shape Fran agreed to (wording Claude's): mode = what a scene is and how input works; layer = rules inside a mode over shared state; a character record (level, equipment, inventory) outlives mode changes. Pieces / modules (footprint + openings) / places, one sheet format. Hand-built outdoor hubs; generated flat-floored levels behind doorways (ostium); seed stored with the run; generated level proven walkable or reseeded.

Asset tools this implies, in Claude's order: (1) jointed figures with motion (walk, attack, hurt, die) in-house; (2) items and equipment, icon rendered from the model; (3) data sheets for creatures, items, loot, level curves; (4) sound effects; (5) small effects. Fran's own asset ideas, later: 3D models as "clip art" pieces in graphis pictures (place, rotate, layer); dither style and ink set per piece (monotone / duotone), inherited through groups, error stopped at piece boundaries. Nothing specced yet.

## Audit (2026-12-15)
verdict: partly done
evidence: asset tool (1), jointed figures with motion, has been built:
  project-specs/plastica-motus-spec.md says "Status: BUILT 2026-11-16
  in secunda (plan tasks 1-8; not in main)" and names this ticket as
  the direction it serves; lib/motus.c and lib/plastica_motus.c exist
  in this checkout. No spec for game modes, layers, the character
  record or generated levels found (grep for "roguelike" / "game
  mode" in project-specs finds only these mentions and graphis-spec.md
  :41). Items 2-5 not looked for one by one.
suggest: keep (a vision); add a note that asset tool 1 is built
  (plastica motus)
