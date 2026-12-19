<!-- issue 00092 | source: tabularium 01KYWC635XMQCD0TYVFYAK88SS | written 2026-12-15 -->
# amalgama_fontes_generare.sh run with no argument prints usage but exits 0: a silent refusal

slug: amalgama-generator-usage-exits-zero
tabularium id: 01KYWC635XMQCD0TYVFYAK88SS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-31   last event: 2026-07-31
tags: amalgama, instrumenta, ergonomia
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
Measured 2026-07-31: in `./tools/amalgama_fontes_generare.sh &&
./silva/amalgamare.sh` the first script printed its usage and exited
0, so the chain CARRIED ON; amalgamare ran with a stale manifest, and
linker errors appeared ten minutes later (missing silva_quaestiones
symbols). This is against the REFUSAL-LOUD doctrine: a usage error
should exit 2. A one-line fix.

## Notes
(none)

## Original (Latin)
titulus:

    amalgama_fontes_generare sine argumento: usus impressus sed EXITUS 0 - refusio quieta

corpus (exactly as stored):

Mensuratum 2026-07-31: "./tools/amalgama_fontes_generare.sh && ./silva/amalgamare.sh" — primus usum impressit et 0 exiit, catena PERREXIT, amalgamare cum manifesto stalo cucurrit, errores ligatoris X minuta post apparuere (symbola silva_quaestiones absentia). Contra doctrinam REFUSAL-LOUD: usus-error = exitus 2. Una linea.

## Audit (2026-12-15)
verdict: partly done
evidence: tools/amalgama_fontes_generare.sh now refuses a missing argument through si_fracta ("usus: amalgama_fontes_generare.sh [-probare] <proiectum>"), which exits 1, not 0, so a && chain now stops. The doctrine's exit 2 for a usage error is not used: si_fracta always exits 1.
suggest: close, or rewrite as 'usage errors should exit 2, not 1' if the exit-code contract matters
