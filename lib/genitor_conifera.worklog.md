# genitor_conifera worklog

## 2026-12-22 - red spruce and eastern white pine, first version

Fran: "maybe for conifer we could try red spruce and eastern white
pine"; "great! lets go ahead with red spruce and eastern white pine".
No reference photos were downloaded; shapes are from my own knowledge
of the two species and judged in pictures (season sheets, a row of
ages in the preview world, the endless terrain).

One library, two generators ("picea", "pinus"), because trunk, bark
painter, dead stubs and season colours are shared. Both take the same
ten parameters in the same order; the eighth is bough droop for the
spruce and crown irregularity for the pine.

Red spruce: needles are not clumps but one closed eight-triangle
"bough" per branch (base at the trunk, tip out, two sides, a ridge
above and a keel below). Whorls every 0.4 - 0.7 units; low boughs
hang with the tip turned up, high ones rise. A dark inner cone hides
the trunk inside the crown. First try was a pencil (crown radius 0.15
of height): widened to 0.19 - 0.26, boughs 0.85 as wide as long.
About 700 - 950 triangles.

White pine: sparse whorls of near-level bare branches with flat
needle clumps at the tip and at two thirds, so sky shows between the
layers. Young trees are regular cones; with age the outline turns to
a broad egg, some branches are lost and upper limbs grow longer to
one side (the "flag"). About 2300 - 2800 triangles (the clumps).

Evergreen: the mesh is the same in every season; only the two needle
colours change (spring lighter, winter darker, white pine a little
yellow in autumn). Tested: winter vertex positions equal summer's.

Sizes relative to the birch and maple, not true scale: default spruce
about 13 units, default pine about 17, old pine about 24.

Eleven planted breakages on Windows, all caught.

Known gaps: no cones, no snow-specific shapes (the renderer's snow
does it), spruce boughs are flat-shaded plates and read coarse up
close, the pine's bark ridges are the maple's plate painter with
another palette, the mixed-stand preview sheet was dropped (the
spruces did not appear in it and I did not find out why).

## 2026-12-28 - balsam fir, from forest spire to tree line mat

Third generator, "abies", for the alpine plants Fran asked for. Same
ten parameters in the same order; the eighth is `ventus` (wind
exposure, 0 forest .. 1 tree line).

Wind does five things: shrinks the tree (to 0.14 of its height), leans
the trunk toward +x, sweeps the boughs downwind above the snow line
(`ABIETIS_TUTUM`, 0.9 units), grows a mat of long boughs under that
line, and leaves the top dead and bare. Wind always blows to +x: the
placer turns the tree. First try deleted the windward boughs and read
as a bare stick; sweeping them round keeps the flag full.

Shapes are from my own knowledge, no reference photos. Not placed in
the terrain yet: that waits for the species table.

Ten planted breakages on Windows. Two escaped the first tests (the
lean and the dead top); both now have checks at wind 0.8.

Known gap: near wind 0.9 there are only four whorls, so for some seeds
the topmost one covers most of the dead top.
