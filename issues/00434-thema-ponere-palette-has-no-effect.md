<!-- issue 00434 | source: tabularium 01M5AJV86740C09JRW9ZB383Y3 | written 2026-12-15 -->
# thema: two medium-severity findings (library audit of 2026-10-18)

slug: thema-ponere-palette-has-no-effect
tabularium id: 01M5AJV86740C09JRW9ZB383Y3
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, thema, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (2):

- thema_ponere_palette [set the theme's palette] has no effect. It
  writes palette_currens [the current palette], which nothing reads,
  and color_ex_palette (used by thema_color and
  thema_color_ex_indice_colorationis) always reads the Aquinas palette.
  (lib/thema.c:180-189, where thema_ponere_palette writes
  palette_currens; lib/color.c:48 `pal = thema_palette_aquinas();`)
- The header EXEMPLUM [example] assigns thema_color() to an i32, but
  the function returns a Color struct. It also passes a nonexistent
  identifier `aquinas_palette`; the public accessor is
  thema_palette_aquinas(). (include/thema.h:22-23 vs
  include/thema.h:110-112 and :167)

Probes [sondae]: build/sonda/thema_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: thema: 2 media (audit 2026-10-18)

corpus:
MEDIA (2):
- thema_ponere_palette has no effect. It writes palette_currens, which nothing reads, and color_ex_palette (used by thema_color and thema_color_ex_indice_colorationis) always reads the Aquinas palette. (lib/thema.c:180-189 (thema_ponere_palette writes palette_currens); lib/color.c:48 `pal = thema_palette_aquinas();`)
- The header EXEMPLUM assigns thema_color() to an i32, but the function returns a Color struct. It also passes a nonexistent identifier `aquinas_palette`; the public accessor is thema_palette_aquinas(). (include/thema.h:22-23 vs include/thema.h:110-112 and :167)

Sondae: build/sonda/thema_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: palette_currens in lib/thema.c is only written (lines 43,
  61, 187), never read in lib/*.c; lib/color.c:48 still reads `pal =
  thema_palette_aquinas();`. include/thema.h:22-23 EXEMPLUM still has
  `i32 bg = thema_color(...)` and `thema_ponere_palette(aquinas_palette)`.
suggest: keep
