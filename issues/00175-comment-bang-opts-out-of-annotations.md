<!-- issue 00175 | source: tabularium 01M2JYJBJ3Y9Y7HP1VCWJCKE80 | written 2026-12-15 -->
# silva: a '/*!' comment = prose with tags not to be parsed (an opt-out from annotation anchoring)

slug: comment-bang-opts-out-of-annotations
tabularium id: 01M2JYJBJ3Y9Y7HP1VCWJCKE80
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-15   last event: 2026-09-15
tags: silva, annotationes, stml, commentaria, futurum
within: comment annotations (region)
blocked by / blocks / follows / relates to: (none)

## Description

Fran's idea 2026-09-15 (after the house notes 'malformed annotation'
in materia_coctor.h): a comment that begins with an STML tag but is
NOT an annotation ('/* <sedes>/... */') is now ANCHORED and, being
unparseable, produces code 74 (a house code). So that writing tags in
comments is not artificially discouraged: a prefix '/*!' = prose,
never scanned, tags allowed.

Consonance: '!' in STML already means 'raw, not to be parsed'
('<tag!>'), so the same mark in the same sense. Cost: a comment token
with the prefix to be skipped in the annotation collector
(silva_annotationes: anchoring, spec par. 2.1); the comment grammar
untouched (C89 itself reads '/*!' as a comment). A named alternative:
anchoring restricted to a known vocabulary with a similarity guard (a
typo shouts, a foreign word becomes prose). Status: 'enough for now'
(Fran) — the rule stays, prose is written without a leading tag;
parked until the noise hurts.

## Notes

(none)

## Original (Latin)

titulus: silva: commentarium '/*!' = prosa cum tagis non parsandis (opt-out ancorationis annotationum)

corpus: Idea Frani 2026-09-15 (post notas domesticas 'annotatio malformata' in materia_coctor.h): commentarium quod tag STML incipit sed annotatio NON est ('/* <sedes>/... */') nunc ANCORATUR et, non parsabile, codicem LXXIV (domesticum) parit. Ne auctoritas tagorum in commentariis artificiose deterreatur: praefixum '/*!' = prosa, numquam scansa, tagis licitis. Consonantia: '!' in STML iam significat 'crudum, non parsandum' ('<tag!>'), ergo sigillum idem sensu eodem. Pretium: lexema commentarii cum praefixo in collectore annotationum (silva_annotationes: ancoratio par. 2.1 specificationis) omittendum; grammatica commentarii intacta (C89 ipsum '/*!' ut commentarium legit). Alternativa nominata: ancoratio ad vocabularium notum restricta cum custode similitudinis (typographum clamat, verbum alienum prosa fit). Status: 'satis nunc' (Fran) - regula manet, prosa sine tag initiali scribitur; parcatum donec strepitus dolorem faciat.

## Audit (2026-12-15)
verdict: still valid
evidence: no '/*!' handling in silva/fontes/silva_annotationes.c
  (grep). It is parked by Fran ("enough for now").
suggest: keep (parked)
