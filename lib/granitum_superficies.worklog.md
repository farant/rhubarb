# granitum_superficies worklog

## 2026-12-21 - granite step 2: the surface as a stack of layers

Covers `lib/granitum_superficies.c`, `lib/superficies.c`,
`lib/fixus.c` and the change to `lib/genitor_granitum.c`.

- **`fixus` is the stone texture's arithmetic, moved out.** The
  fixed-point helpers (multiply, smoothstep, hash, integer square
  root, value noise, fractal noise, wrapping Worley cells) were static
  in `lib/textura_genita.c`. They moved verbatim to `fixus.h` so the
  granite surface uses the same ones. The stone texture's pinned
  digest did not change, which is the proof the move changed nothing.
- **`superficies` is plan decision D10.** A canvas of colour (sRGB,
  fixed point), height, roughness and openness per pixel. A layer
  calls `superficies_miscere` with a mask; `superficies_finire` takes
  normals from the blended height (wrapping) and writes the three
  images. Any later rock family can paint on it.
- **True scale.** The tile is 48 inches across 512 pixels (0.094 in
  per pixel) and the block maps one tile to 2 world units (4 feet).
  So the document's grain sizes mean what they say: Conway's 0.4 in
  grains are 4 pixels, Barre's 0.06 in grains are under one.
- **Grains finer than 2 pixels cannot be drawn.** The generator then
  draws grains at 2 pixels and fades colour, height and roughness
  towards the mineral mean by `discrimen` = drawn count / true count
  (Barre 0.32, Kinsman 0.64, Conway 1.0). Fine granite so reads as a
  quiet grey with faint speckle, which is how it looks from a few
  feet. `granitum_superficies_grana` reports both numbers.
- **Mineral shares hold in the picture.** Measured in the test:
  dark-mineral pixels 0.021 for a share of 0.022 and 0.179 for 0.182;
  image mean within 4 of 255 of `granitum_color_medius`.
- **Dark minerals sit in cells half the grain size** and override the
  felsic grain there. First version drew biotite as a disc inside a
  grain: perfect circles with rings. Biotite fills its small cell
  (angular flake); hornblende is a short prism, picked more often so
  its area share still matches (`AREA_PRISMATIS`).
- **Large crystals are drawn in two passes.** One tablet per cell
  could not exceed about 0.2 of the area however high the parameter;
  the document allows 0.4. Two passes of half the share each reach
  0.34 for 0.40 and 0.14 for 0.15 (measured). `AREA_CRYSTALLI` is the
  measured mean tablet area per cell, not derived.
- **The Kinsman favourite's crystal share went 0.3 -> 0.16.** At 0.3
  the wall was mostly white tablets. My judgment from descriptions
  (megacrysts scattered in a grey ground), not from a measured
  reference. Fran may want it back up.
- **Tone layer lives in the tile** (+-3.5%, period a third of the
  tile) because a model has no per-vertex colour to carry variation
  larger than a tile. It therefore repeats every 4 feet; visible on a
  wide wall. Step 3 (fields in world space) is where that is solved.
- **NOT a 3D field yet.** The plan says "mineral field in 3D". This
  is a 2D tile wrapped on the block by world position. A megacryst cut
  by a block edge does not continue round the corner. Deferred to
  step 3, where shapes need the 3D field anyway.
- **Cost.** 512 x 512 takes about a second, and the panel regenerates
  on every change. Not optimised; if the panel feels slow, generate at
  256 while a value is changing.
- **References.** Text descriptions only (USGS Geolex for Conway and
  Kinsman, NIST and Wikipedia for Barre). No photograph was compared;
  the three looks are tuned from descriptions and my own eye.
