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
