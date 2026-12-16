<!-- issue 00865 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# statua_glb.h says no module outside it knows glTF; statua_glb_scriptor writes glTF too

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/statua_glb.h (GLB model reader)
platforms: all
found by: inventory/out/L19.md, section statua_glb_scriptor (Notes)

## What is wrong
The reader's header says the file format stays wholly in this module:
"nihil extra hunc modulum de glTF scit" (nothing outside this module
knows about glTF). Since the writer statua_glb_scriptor was added, glTF
knowledge lives in two modules: the writer builds the JSON chunk,
accessors, buffer views, materials and animations itself.

## Where
- `include/statua_glb.h:5-6` " Forma plagulae hic tota manet: nihil
  extra hunc modulum de glTF scit."
- `include/statua_glb_scriptor.h:1-8` "scriptor GLB: statua in
  octetos ... Inversum lectoris (statua_glb.h)"

## Why it matters
A reader trusting the comment will change the format handling in the
reader only and miss the writer, breaking the read-write-read round
trip the scriptor tests promise.

## Suggested fix
Reword the sentence to "glTF knowledge lives only in statua_glb and its
inverse statua_glb_scriptor", and add the same cross-reference to the
writer's header.

## How to verify
Read the two header heads.
