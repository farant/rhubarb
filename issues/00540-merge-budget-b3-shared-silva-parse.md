<!-- issue 00540 | source: tabularium 01M5ZW1SK1BAZ0B57BPZKXYST9 | written 2026-12-15 -->
# Merge budget B3: one silva parse shared between the corpus gates, keyed by file seal and silva digest

slug: merge-budget-b3-shared-silva-parse
tabularium id: 01M5ZW1SK1BAZ0B57BPZKXYST9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: budget-fusionis, silva, perficientia
within: merge budget: cut merge time on main through many small
  interventions (single thread first) (parcum, parcatum = parked)

## Description
Original title in English: "budget B3: silva parse shared between the
corpus gates (silva, silva-m3, examen-corpus, oraculum-silvae) - key =
the file's seal + the silva digest".

The corpus gates parse the whole tree again each time: silva 7.1 min
(5 corpus suites: canon_corpus 74 s, exemplaria_lint 61, obsoleta 56,
arbor_plagula 55, inutilia 48 per run), silva-m3 2.9, examen-corpus
2.3, oraculum-silvae 1.0. Idea: the fruits of parsing/semantics per
file computed once per run (or a cache in build/ keyed by the source's
seal + the silva binary's digest). Estimate 4-7 min; first measure
(B1) how much of the time is parsing versus judgements.

## Notes
(none)

## Original (Latin)
titulus: budget B3: parsura silvae communis inter portas corporis (silva, silva-m3, examen-corpus, oraculum-silvae) - clavis sigillum plagulae + digestum silvae

corpus: Portae corporis arborem totam iterum parsant: silva 7.1 min (suitae corporis V: canon_corpus 74 s, exemplaria_lint 61, obsoleta 56, arbor_plagula 55, inutilia 48 per cursum), silva-m3 2.9, examen-corpus 2.3, oraculum-silvae 1.0. Idea: fructus parsurae/semanticae per plagulam semel per cursum (aut thesaurus in build/ clave sigilli fontis + digesti binarii silvae). Aestimatio 4-7 min; prius metiri (B1) quantum temporis parsura sit contra iudicia.

## Audit (2026-12-15)
verdict: still valid
evidence: the same idea is A8 in project-specs/budget-fusionis.md tier
  2 (line 92, "one corpus parse shared by the silva suites", 1-1.5 min,
  question for Fran); it does not appear in the LUCRUM (landed) table.
  No parse cache found in silva/probationes/apparatus.c. The silva
  timings in the body are from 2026-10-27 and likely stale after the
  semantic-walk speedups linked to the umbrella.
suggest: keep, or merge with tier-2 item A8; re-measure before work
