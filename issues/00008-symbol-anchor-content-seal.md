<!-- issue 00008 | source: tabularium 01KXJ2MS5SBBZ1PC21AQ2M8ZAK | written 2026-12-15 -->
# Symbol anchors carry no content seal

slug: symbol-anchor-content-seal
tabularium id: 01KXJ2MS5SBBZ1PC21AQ2M8ZAK
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, legatus, messis-2026-07
within: facilitating development
blocked by: LEGATUSD: a socket daemon for legatus (parcatum, parked)

## Description
Symbol anchors [a ticket's link to a named symbol in the code] do not
compare a seal [content hash] of the symbol's content: extracting a
symbol's body is legatus's territory, and resident-to-resident calls
are impossible before LEGATUSD. At present a symbol anchor checks:
existence + location + similarity. Path anchors [links to a file] do
have a seal.

## Notes
(none)

## Original (Latin)
Sigillum ancorae symboli

Ancorae symboli sigillum contenti non comparant (extractio corporis =
territorium legati; residens-ad-residentem impossibile ante LEGATUSD).
Nunc: exsistentia + sedes + similitudo. Via-ancorae sigillum habent.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c ~1090-1180 (anchor checking):
  genus "symbolum" is resolved by location and similarity only;
  sigillum_computare / the "contentum motum" warning is applied only
  under genus "via". The blocker, LEGATUSD, is still not built (no
  socket daemon in legatus.c).
suggest: keep
