<!-- issue 00369 | source: tabularium 01M56KRD9XPSPC9DWJXSYXRMZB | written 2026-12-15 -->
# via_normalizare mishandles '..' (unlike posixpath); delineare's interpolate is unsigned i32, so every descending gradient is wrong and lines with a negative end hang

slug: via-normalize-dotdot-delineare-unsigned
tabularium id: 01M56KRD9XPSPC9DWJXSYXRMZB
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, via, delineare, critica
anchored to: lib/via.c, lib/delineare.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[critical] via_normalizare [normalise a path]: ".", "a", "..", "." and
"../b" come out wrong against the oracle posixpath.normpath
(lib/via.c:203). build/sonda/via_normalizare_casus.c,
via_normalizare_profundus.c, via_credo_schedae.c.

[critical] delineare [the drawing library]: the private interpolate()
works in unsigned i32, (b - a) wraps where the end is darker than the
start -> ~1.6e7, clamped to 255 - EVERY descending gradient (RGB, grey,
linear, radial) is wrong (lib/delineare.c:1196).

[high] delineare_lineam_horizontalem/_verticalem [horizontal/vertical
line]: the loop runs over unsigned i32, a wrapped negative end -> 'x <=
x1' always true or ~4e9 iterations; shapes at the top/left edge hang
(delineare.c:218). build/sonda/delineare_r1.c.

[high] delineare_lineam [draw a line]: the step direction is by
unsigned comparison (sx = x0 < x1 ? 1 : -1), cx/dx/the end are signed -
a negative end never stops; delineare_triangulum inherits it (277).
build/sonda/delineare_r2.c.

## Notes
(none)

## Original (Latin)
titulus: via_normalizare '..' male tractat (contra posixpath); delineare: interpolate i32 insignatum - omnis gradiens descendens erratus, lineae cum fine negativo pendent

corpus: [critical] via_normalizare: ".", "a", "..", ".", "../b" contra oraculum posixpath.normpath errant (lib/via.c:203). build/sonda/via_normalizare_casus.c, via_normalizare_profundus.c, via_credo_schedae.c.
[critical] delineare: interpolate() privata in i32 insignato operatur, (b - a) involvitur ubi finis obscurior initio -> ~1.6e7, cohibere ad 255 - OMNIS gradiens descendens (RGB, griseus, linearis, radialis) erratus (lib/delineare.c:1196).
[high] delineare_lineam_horizontalem/_verticalem: cyclus super i32 insignatum, finis negativus involutus -> 'x <= x1' semper verum aut ~4e9 iterationes; figurae ad marginem summum/sinistrum pendent (delineare.c:218). build/sonda/delineare_r1.c.
[high] delineare_lineam: directio passus comparatione insignata (sx = x0 < x1 ? 1 : -1), cx/dx/terminus signati - finis negativus numquam sistit; delineare_triangulum hereditat (277). build/sonda/delineare_r2.c.

## Audit (2026-12-15)
verdict: still valid (delineare part; via part not checked)
evidence: lib/delineare.c:1191-1196 interpolate(i32 a, i32 b, i32 t)
  still `redde a + ((b - a) * t) / CCLVI;` on rhubarb's unsigned i32,
  so (b - a) still wraps when b < a. via_normalizare (lib/via.c) and
  the line-drawing loops were not re-read; via.c has changed since
  (Windows drive-letter work in 01029a69f). Not run.
suggest: keep
