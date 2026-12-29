# Castle ruins: reference material

For `project-specs/castella-spec.md`. None of this is library code.

- `fabrica/` - the Castle ruin workbench as published 2026-12-24. Open
  `index.html` through any local web server (it loads three.js 0.147).
- `aurea/` - 50 test walls, written by the workbench's own rules.
- `decay.c.txt` - the decay in plain C89, checked against all 50. It
  carries the `.txt` ending in this repository so that the house word
  check and formatter leave it alone; copy it to `decay.c`, then
  `cc -std=c89 decay.c -o decay` and run it on the files in `aurea/`.
  The same rules, in house style, are `lib/muri.c`.
- `imagines/` - what it should look like.

## Format of a test wall

One item per line. `place P K ground top tower near_gate a b`: P is 0 for
even courses and 1 for odd, K the place, `a` and `b` the places below it
rests on (-1: none). `kind H D digits` and `first H D digits`: one digit
per place, for course H and layer D. `r`: resistances in index order.
`round T standing fallen taken digest`: the digest is FNV-1a, 32 bits,
over the state bytes. `state T H D digits` shows rounds 8 and 16.

Index of a cell: (course * places + place) * 3 + layer.
Kinds: 0 face, 1 core, 2 corner, 3 band, 4 lintel.
States: 0 none, 1 standing, 2 fallen, 3 taken, 4 buried.
