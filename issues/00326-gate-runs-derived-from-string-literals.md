<!-- issue 00326 | source: tabularium 01M4WPMFNXB1F0EQDH154NFVZY | written 2026-12-15 -->
# Declared gates: a script path written as a string in a C test (a fixture title) is derived as 'runs' - a false dependency

slug: gate-runs-derived-from-string-literals
tabularium id: 01M4WPMFNXB1F0EQDH154NFVZY
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-14   last event: 2026-10-14
tags: portae-declaratae, fabrica, derivatio
within: (none)

## Description
2026-10-14, commit analytica T6b: 'porta debita addita: radix -
md/compile_probationes.sh (probationes/probatio_mensura_cursus.c currit
md/compile_probationes.sh)' [owed gate added: radix [root] - because
the test 'runs' md/compile_probationes.sh]. probatio_mensura_cursus.c
does not run the script - the string "md/compile_probationes.sh" is the
TITLE of a run fixture (section initium [start], T1). The 'currit'
[runs] derivation reads path literals in C source as execution.

Harmless here (radix is cheap with reuse), but the false dependency
grows: any test that names a script's path owes that script's gate.
Perhaps: derive 'currit' only from execution calls (processus_*,
system, argv), not from arbitrary strings.

## Notes
(none)

## Original (Latin)
titulus: portae declaratae: litterae viae scripti in probatione C (titulus fixturae) ut 'currit' derivantur - dependentia falsa

corpus: 2026-10-14, commissio analytica T6b: 'porta debita addita: radix - md/compile_probationes.sh (probationes/probatio_mensura_cursus.c currit md/compile_probationes.sh)'. probatio_mensura_cursus.c scriptum non currit - chorda "md/compile_probationes.sh" est TITULUS fixturae cursus (sectio initium, T1). Derivatio 'currit' litteras viarum in fonte C ut exsecutionem legit. Innocua hic (radix vilis cum reusu) sed dependentia falsa crescit: quaevis probatio quae viam scripti nominat portam eius debet. Fortasse: 'currit' solum ex vocationibus exsecutionis (processus_*, system, argv), non ex chordis quibuslibet.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/portae.c:1199-1222 still takes the string literals of
  each test (sutura->litterae_probationis, supplied by _litterae in
  tools/fabrica_portae.c:746) and passes the first word of every
  literal to _vocatum_tractare as a called program. The effect-based
  path (_situm_tractare, lib/portae.c:719-741, situs 'exsecutio') exists
  beside it but has not replaced it. probationes/probatio_mensura_cursus.c
  :77 still holds the literal "md/compile_probationes.sh". Read at
  dd41b2c2e, not run.
suggest: keep
