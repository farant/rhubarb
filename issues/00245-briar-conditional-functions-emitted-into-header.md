<!-- issue 00245 | source: tabularium 01M3PSA0BGRQR5336DT0HHFPWZ | written 2026-12-15 -->
# briar partitioning: a conditional (#ifdef/#else) wrapped around FUNCTION definitions is emitted whole into the generated header

slug: briar-conditional-functions-emitted-into-header
tabularium id: 01M3PSA0BGRQR5336DT0HHFPWZ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: briar, fabrica, partitio, praeprocessor
within: briar (region)
blocked by / blocks / follows / relates to: (none)

## Description
Found 2026-09-29 while fixing parcum [parked item] …VF42V (115bc597). A
C region with `#ifdef __APPLE__ / s32 systema(vacuum){redde I;} / #else
/ s32 systema(vacuum){redde II;} / #endif` is ONE silva unit whose genus
[kind] is not DEFINITIO_FUNCTIONIS and declares no object, so
`_regionem_partiri` files it under TYPI [types]: the whole block, bodies
included, goes into `include/<t>_regiones.h`. Today clang stops on
-Wmissing-prototypes (no prototype precedes the definition); past that,
every unit including the header would define the functions (multiple
definition at link). Repro: scratch forma_b.thistle (text above +
principale printing systema()). Fix direction: partition PER BRANCH -
walk the conditional's arms, emit prototypes/types of each arm under
the same #if/#else/#endif skeleton in the header and bodies under the
same skeleton in `_regiones.c`; a principale [main] inside a
conditional stays refused or is decided separately. Pre-existing;
conditional function definitions inside a thistle region are rare but
natural for platform code.

## Notes
(none)

## Original (Latin)
titulus: briar partitio: coniunctio (#ifdef/#else) definitiones FUNCTIONUM circumdans tota in caput genitum emittitur

corpus: Found 2026-09-29 while fixing parcum …VF42V (115bc597). A C region with `#ifdef __APPLE__ / s32 systema(vacuum){redde I;} / #else / s32 systema(vacuum){redde II;} / #endif` is ONE silva unit whose genus is not DEFINITIO_FUNCTIONIS and declares no object, so _regionem_partiri files it under TYPI: the whole block, bodies included, goes into include/<t>_regiones.h. Today clang stops on -Wmissing-prototypes (no prototype precedes the definition); past that, every unit including the header would define the functions (multiple definition at link). Repro: scratch forma_b.thistle (text above + principale printing systema()). Fix direction: partition PER BRANCH - walk the conditional's arms, emit prototypes/types of each arm under the same #if/#else/#endif skeleton in the header and bodies under the same skeleton in _regiones.c; a principale inside a conditional stays refused or is decided separately. Pre-existing; conditional function definitions inside a thistle region are rare but natural for platform code.

## Audit (2026-12-15)
verdict: still valid
evidence: briar/fontes/briar_fabrica.c:664-770 (_regionem_partiri) treats a mixed-directive unit as one interval and tests only SILVA_C89_GENUS_DEFINITIO_FUNCTIONIS; no per-branch partition found. Not run.
suggest: keep
