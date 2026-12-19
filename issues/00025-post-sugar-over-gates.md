<!-- issue 00025 | source: tabularium 01KXP1AZWZT5BB18SKXVYK8A76 | written 2026-12-15 -->
# 'post' as syntactic sugar over gates

slug: post-sugar-over-gates
tabularium id: 01KXP1AZWZT5BB18SKXVYK8A76
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, k3
within: facilitating development
blocked by / blocks / follows / relates to: none

## Description
Decision 15: joining across runs is GATE-ONLY (the oracle's model).
'post' [after] on a step would be sugar that generates a
single-condition gate: a grammatical addition with no new machinery.
Pull it in when real recipes want it.

## Notes
(none)

## Original (Latin)
'post' saccharum super portas

Decisio 15: iunctio trans cursus PORTA-SOLA (modellum oraculi). 'post'
in gradu = saccharum quod portam unius condicionis gigneret - additio
grammatica sine machinamento novo. Trahere cum recepta vera eam
desiderant.

## Audit (2026-12-15)
verdict: still valid
evidence: no 'post' step attribute in gesta/fontes/gesta.c or
  tabularium.c; joins are by "porta" steps with "condiciones"
  (gesta.c:6573-6600).
suggest: keep
