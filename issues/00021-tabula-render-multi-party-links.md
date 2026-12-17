<!-- issue 00021 | source: tabularium 01KXK33TP6JHS7YP8DKJX433X2 | written 2026-12-15 -->
# Tabula: render links with more than two parties properly

slug: tabula-render-multi-party-links
tabularium id: 01KXK33TP6JHS7YP8DKJX433X2
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, messis-2026-07
within: mcp ergonomics
blocked by / blocks / follows / relates to: none

## Description
The NEXUS section of tabula [the overview table of a thing] renders
two-party links with the verb in arrow form; link kinds with more than
two parties get a raw index form. A proper rendering (a small table? a
tree?) is pulled in when the first such kind is actually in use.

## Notes
(none)

## Original (Latin)
Tabula: nexus multi-partium redditio

Sectio NEXUS tabulae vincula bi-partium cum verbo forma sagittae
reddit; genera cum partibus pluribus quam duabus formam indicis crudam
accipiunt. Redditio propria (tabella? arbor?) trahitur cum genus tale
primum vivat.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c:4286-4289: "Bi-partia cum verbo =
  forma sagittae; alia = index crudus (parcum 'multi-partium
  redditio')" (two-party links as arrows, others as a raw index,
  citing this parked item).
suggest: keep
