# imago.worklog.md

## 2026-09-24 — `imago_mensuras_ex_file` / `_ex_memoria` (lapide feature-requests/006)

Width and height WITHOUT decoding: `stbi_info` / `stbi_info_from_memory`
read the header only (PNG IHDR etc.), no pixel allocation — the tester
was decoding a 2021×3088 RGBA page (~25 MB) to read two integers. Same
shape as the loaders: plain-C wrappers above `latina.h` (stb_image's
macros collide with latina's), public functions below. On failure both
outputs are 0 and the result FALSUM. The test uses a NON-SQUARE image
(32×16) so a width/height swap shows — the plant that swaps them turns
it red; a square fixture would have hidden it.

## 2026-12-01 — imago T12: stb deleted, imago.c is dispatch only

`lib/imago.c` no longer decodes. `imago_forma_agnoscere` picks the
decoder: JPEG to `imago_jpeg`, PNG to `imago_png_lector`. Formats that
are recognised but not decoded (HEIF, AVIF, WebP, GIF, BMP, TIFF) get
FORMA_NON_DECODIFICATA with the format named in `error` ("HEIF non
decodificatur"). Anything else gets FORMA_IGNOTA. `ex_file` reads
through `filum`, so the file bytes stay in the piscina (D6a).
`mensuras_*` go through `imago_caput` and read SOF/IHDR only;
`mensuras_ex_file` reads into a temporary piscina because it has no
piscina parameter. The new calls are implemented:
`imago_caricare_optionibus`, `imago_caput`, `imago_lectorem_aperire` /
`imago_lector_fascia` (the ImagoLector holds the format and the
decoder). `vendor/stb_image.h` is deleted.

Test: `probatio_imago_caricare` (8 sections). Red first: the four new
calls were missing at link time. Plant: dispatch sends every format to
the JPEG decoder -> `_dispatch_probare` red, restored green.

**Callers, all green after the switch (all green before too):**
- root suites: imago*, icones, quadrans, dithering*, adumbratio,
  terminale, auris_pictura, statua*, specimen, pictor*, exemplaria
  (65 suites);
- tessera 15/15, saltuarius 13/13 (re-run with -vis), briar 20/20.

Binaries rebuilt: bin/briar, statuae, mundus, plastica, graphis, scaena
(fabrica sanare), icones_instrumentum (test runner), vicus and pictor
(aedilis; both closures have imago_jpeg and no stb), exemplaria_mensura
(aedilis).

**One golden moved, as T11 predicted:** probatio_quadrans freezes its
error measures (a ratchet: committed errors may only fall) from the
decode of christus_sculptus.jpg. With our decoder: media 2087 -> 2091,
_modi 2087 -> 2091. Others fell (assumptio_modi dimidium 19412 ->
19405, christus_sculptus_modi 15146 -> 15141); assumptio unchanged.
Looked at first: a scratch build with stb from git history gave ours,
stb and the difference amplified x40. The difference is scattered
rounding of 1-3 in the textured areas, with no shift, no structure, and
a flat background identical. Our decode equals djpeg byte for byte on
this file (T7 SHA check). The renderer did not change, its reference
did. Re-blessed with QUADRANS_AURUM_SCRIBERE=1.

**Hand-kept source lists broke, as the house memory warns** ("new
include in an old lib file"):
- tessera/compile_probationes.sh lists `imago` by hand; it now also
  lists imago_forma, imago_jpeg, imago_png_lector, flatura and filum.
- ludus_tessera/compile_probationes.sh likewise. The first commissio
  attempt was refused by its gate (8 suites failed to link), so nothing
  was committed; the gates found it, my grep had missed it.
- tools/briar_struere.sh links build/imago.o by hand; it now links the
  three decoder objects too (flatura and filum were already in
  briar/build).
- compile_library.sh gains the decoders.
- Generated lists regenerated: saltuarius, tessera effigies and musivum,
  compile_tests.

**Linux (AUDIENDA 5):** porta_linux.sh compares the gcc/musl builds
against pinned expected failures. Its only pin was "lib/imago.c fails:
stb internals". Once stb is gone that pin would read VANA (a pinned
failure that no longer fails), so both lines are removed. The gate
itself needs Docker; it was not run here (debt at merge).

**Left for merge (main tree only):** docs/bibliothecae/{imago,greges,
instrumenta}.html are generated from tabularium inventory cells
(docs/instrumenta/regenerare.sh, which must never run from a worktree);
the cells still say stb. docs/faq.html is regenerated here from the
updated .interrogationes.stml. The natura/census records of stb_image
(a library "adopted") are history and are kept.
probatio_imago_png.c's round trip now runs through our own reader, so
the foreign oracle is gone. Python's zlib numbers (section IX) remain
the independent check, and the reader itself is judged against magick
in its own suite.
