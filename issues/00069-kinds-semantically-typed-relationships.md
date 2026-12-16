<!-- issue 00069 | source: tabularium 01KYAJWSW7DMGNRC4XAWWP1FY1 | written 2026-12-15 -->
# kinds: semantically typed relationships (added incrementally)

slug: kinds-semantically-typed-relationships
tabularium id: 01KYAJWSW7DMGNRC4XAWWP1FY1
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-07-24
tags: forum, gesta, visio, apps
within: none
blocked by / blocks / follows / relates to: none

## Description

From Fran's posts 01KY85QSV5 + 01KY8T1TTR (2026-07-23/24): "semantically typed relationships" + "best to incrementally add typed relationships as they are useful vs. trying to add a lot at once". Now: a relation field = a free verb + target kind + cardinality. Semantic typing = the verb itself carrying meaning (author-of / part-of-whole / successor / cites), perhaps with a named inverse ("wrote" <-> "written by") for a readable inverse porch. DECIDED BY FRAN: incrementally, one word at a time as use requires - NOT a big ontology before use.

## Notes

(none)

## Original (Latin)

titulus: genera: relationes semantice typatae (incrementaliter)

corpus:

Ex pipatis Franis 01KY85QSV5 + 01KY8T1TTR (2026-07-23/24): "semantically typed relationships" + "best to incrementally add typed relationships as they are useful vs. trying to add a lot at once". Nunc: campus relationis = verbum liberum + genus destinationis + cardinalitas. Typatio semantica = verbum ipsum significationem ferens (auctor-de / pars-totius / successor / citat), fortasse cum inversione nominata ("scripsit" <-> "scriptus a") pro porticu inversa legibili. DECISUM A FRANE: incrementaliter, uno vocabulo cum usus postulat - NON ontologia magna ante usum.

## Audit (2026-12-15)

verdict: still valid
evidence: forum relation fields are still a free verb + target kind
  (apps/forum/assets/index.html:3248 matches n.verbum to the field
  key; gesta/fontes/gesta.c:2216, :2395, :2472). No named inverse
  ('conversum'/'inversum') found in index.html or gesta.c. The
  converse-name idea was decided for natura relations, not the forum
  (decision 01KZP4B8KY, 2026-08-10, "CONVERSA: ens unum, nomina
  duo") - a possible model.
suggest: keep (could cite 01KZP4B8KY as the pattern)
