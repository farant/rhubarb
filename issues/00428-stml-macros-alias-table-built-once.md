<!-- issue 00428 | source: tabularium 01M5AJSGJ0G4SEA0J5DTJ3VT2Z | written 2026-12-15 -->
# stml_macros: one medium and one low-severity finding (library audit of 2026-10-18)

slug: stml-macros-alias-table-built-once
tabularium id: 01M5AJSGJ0G4SEA0J5DTJ3VT2Z
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, stml_macros, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- The content-alias table (<<#id>>) is built only once, from the
  partly expanded tree, at the first resolution. Content fragments
  defined after that point are never added, so later EXEMPLAR
  [template] matching can [the text breaks off here in the original]
  (lib/stml_macros.c:3501-3507, in _alias_resolvere: si
  (!ctx->aliasa_constructa) { ctx->aliasa_constructa = VERUM; ...
  _aliasa_colligere(ctx, ctx->radix_expansa); } [if the aliases have
  not been built, mark them built and collect them from the expanded
  root])

Low-severity findings (1):

- The header overview says 'sex vitia nominata' (six named errors),
  but the StmlExpansioVitium enum just below defines 31 named vitia
  [errors] (I to XXXI). (include/stml_macros.h:25 vs
  include/stml_macros.h:33-207, StmlExpansioVitium)

Probes [sondae]: build/sonda/stml_macros_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: stml_macros: 1 media, 1 humilia (audit 2026-10-18)

corpus:
MEDIA (1):
- The content-alias table (<<#id>>) is built only once, from the partly expanded tree, at the first resolution. Content fragments defined after that point are never added, so later EXEMPLAR matching can (lib/stml_macros.c:3501-3507 (_alias_resolvere: si (!ctx->aliasa_constructa) { ctx->aliasa_constructa = VERUM; ... _aliasa_colligere(ctx, ctx->radix_expansa); }))

HUMILIA (1):
- The header overview says 'sex vitia nominata' (six named errors), but the StmlExpansioVitium enum just below defines 31 named vitia (I to XXXI). (include/stml_macros.h:25 vs include/stml_macros.h:33-207 (StmlExpansioVitium))

Sondae: build/sonda/stml_macros_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/stml_macros.c:3531-3539 still builds the alias table
  once, guarded by ctx->aliasa_constructa, from ctx->radix_expansa;
  aliasa_constructa is set FALSUM only at context setup (line 6886).
  include/stml_macros.h:25 still says "sex vitia".
suggest: keep
