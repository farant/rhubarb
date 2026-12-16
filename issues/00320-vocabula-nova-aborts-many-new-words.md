<!-- issue 00320 | source: tabularium 01M4VED4Y8DSQ6RANN2YEH82RN | written 2026-12-15 -->
# oratio/vocabula.sh -nova aborts (Abort trap 6) while printing EXITUS with 40 new words

slug: vocabula-nova-aborts-many-new-words
tabularium id: 01M4VED4Y8DSQ6RANN2YEH82RN
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-13   last event: 2026-10-13
tags: oratio, vocabula, lint, ictus
within: (none)

## Description
(Written in English in the original.) 2026-10-13 in rhubarb-quarta
[the fourth worktree]: `VOCABULA_VIAE_ADDITAE="include/dithering_exemplaria.h
lib/dithering_exemplaria.c probationes/probatio_dithering_exemplaria.c"
./oratio/vocabula.sh -nova` [the vocabulary lint, new-words mode] with
40 NOVA [new] words: the list of NOVUM printed fully, then 'EXI' (the
start of 'EXITUS' [outcome]) and './oratio/vocabula.sh: line 75: ...
Abort trap: 6'. With 2 NOVA words (oklab, srgb, the same day) the whole
EXITUS + exemplaria parabilia [ready-made examples] printed without a
crash.

Suspicion: a fixed buffer / arena in the formatting of 'exemplaria
parabilia' for many words (40 x 2 STML suggestions). The verdict
(rc != 0) still blocks, so it is not dangerous, but the help text
disappears exactly when it is most needed. Repro: create a .c file with
about 40 unknown identifiers.

## Notes
(none)

## Original (Latin)
titulus: oratio/vocabula.sh -nova: Abort trap 6 dum EXITUS imprimit (XL verba nova)

corpus: 2026-10-13 in rhubarb-quarta: VOCABULA_VIAE_ADDITAE="include/dithering_exemplaria.h lib/dithering_exemplaria.c probationes/probatio_dithering_exemplaria.c" ./oratio/vocabula.sh -nova with 40 NOVA words: the list of NOVUM printed fully, then 'EXI' (the start of 'EXITUS') and './oratio/vocabula.sh: line 75: ... Abort trap: 6'. With 2 NOVA words (oklab, srgb, the same day) the whole EXITUS + exemplaria parabilia printed without a crash. Suspicion: a fixed buffer / arena in the formatting of 'exemplaria parabilia' for many words (40 x 2 STML suggestions). The verdict (rc != 0) still blocks, so not dangerous, but the help text disappears exactly when most needed. Repro: create a .c file with ~40 unknown identifiers.

## Audit (2026-12-15)
verdict: cannot tell
evidence: oratio/vocabula.sh is now 57 lines (the cited 'line 75' no
  longer exists); it execs the binary at its last line. The printing is
  in oratio/fontes/oratio_vocabula.c:1400-1450: plain printf calls,
  NOVA capped at 40 ('+%d nova reliqua') and examples capped at 5
  ('(cetera eodem exemplari)'); no fixed buffer seen in that print path.
  Those caps were already present in 1efc58b23 (2026-10-08), before the
  crash, so they are not the fix. Commit dec3157c4 (after 2026-10-21)
  changed this file's memory use (arena 209 -> 19 MiB), which may or may
  not bear on an abort. Not reproduced.
suggest: keep (rewrite the repro: run with ~40 unknown identifiers and
  report whether it still aborts; drop the line-75 reference)
