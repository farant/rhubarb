<!-- issue 00055 | source: tabularium 01KY18REB1MQSE8ZFQ8W9F475T | written 2026-12-15 -->
# examen: flag an extern declared in a .c file with no header and no annotation (the tempus.c class, at edit time)

slug: examen-headerless-unannotated-extern-check
tabularium id: 01KY18REB1MQSE8ZFQ8W9F475T
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-21   last event: 2026-07-21 (no later event)
tags: examen, aedilis, silva, lint
relates to (cognatum-cum, this is side b): "Externs declared per file:
  a .d.ts in an STML comment (the next annotation)" (parked, tractum
  / pulled, in progress)

## Description
From Fran's question after the aedilis seal: a declaration of an
extern function in a .c file, with no matching header included and
without the annotation /* aedilis: obiectum */ [aedilis: object], is
exactly the shape that creates a future undercount of the closure
(the tempus.c class — platform seams with manual externs). The gate
finds it after the fact (a link failure); an examen [linter] check
would catch it AT EDIT TIME and make the derivation system
self-sustaining (now it is gate-sustained). The machinery is there:
seen declarations + external semantic symbols. Grade
DOMESTICUM/SUSPECTUM [house / suspect]; TOLERA-suppressible for
deliberate cases. Also suggest the annotation in the message
(fix-it-like).

## Notes
(none)

## Original (Latin)
titulus: examen: externus-sine-capite-sine-annotatione (classis tempus.c ad tempus editionis)

corpus: Ex quaestione Franis post sigillum aedilis: declaratio functionis externae in plagula .c, sine capite congruenti incluso et sine annotatione /* aedilis: obiectum */, est exacte forma quae undercount clausurae futurum creat (classis tempus.c — suturae platformae cum externis manualibus). Porta eam post factum invenit (fractura nexus); codex examinis eam AD TEMPUS EDITIONIS caperet et systema derivationis se-sustentans faceret (nunc porta-sustentatum). Machinaria adest: declarationes vistae + symbola semantica externa. Gradus DOMESTICUM/SUSPECTUM; TOLERA-suppressibilis pro casibus voluntariis. Etiam annotatio suggerenda in nuntio (fix-it-similis).

## Audit (2026-12-15)
verdict: still valid
evidence: no examen code for an unannotated, header-less extern among
  the codes in silva/fontes/silva_c89_semantica.h, and no match for
  "aedilis: obiectum" in silva_c89_semantica.c.
suggest: keep
