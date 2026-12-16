<!-- issue 00081 | source: tabularium 01KYMB424NGX9A6RYEZAVP1NQP | written 2026-12-15 -->
# examen: comparison AGAINST a signed subtraction (i < len - K) - a sibling of code 80 without the zero

slug: examen-compare-against-signed-subtraction
tabularium id: 01KYMB424NGX9A6RYEZAVP1NQP
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-28   last event: 2026-07-28
tags: examen, silva, lint, fluxus, visio
within: none
blocked by / blocks / follows / relates to:
  - blocked by: Fluxus intervals (step 2): interval analysis over the CFG - the framework's quantitative domain [wanted, impletum = fulfilled] (01KYMBTDGPKWFNADGC01GTN8PR)
other fields: {"signatura": "Fable 5"}

## Description

From the fourth fault of the http/tcp arc 2026-07-28 (header scan 'i < total_size - 3' out of bounds on a tiny response): the signed form 'a OP b - c' where b < c wraps - code 80 is blind because the zero is absent (a comparison against an EXPRESSION of subtraction, not against zero). An ENORMOUS class in C (loops 'i < len - K' everywhere) and mostly safe (len >= K invariant) - so a census BEFORE the predicate is obligatory: if the sites number in hundreds, a different needle must be sought (perhaps only where c is constant and the fluxus of forms cannot prove len >= c); if dozens, a direct form like code 80. Interim writing fix: the additive form 'a + c OP b' (a double example now in http.c and in silva's expandere). The i64 wraparound note in MEMORY also mentions this form.

## Notes

- 2026-07-28: The interval machine SHIPPED 2026-07-28 (01KYMBTDGP fulfilled) - the dependency is partly resolved. What this class still lacks: refinement of a COMPOUND left side (i+3 < n exceeds the leaf-OP-expression form of v1 - a limit named in the report) and a predicate 'len >= K not provable' over a class to be measured by census. A census of the syntactic form is still obligatory BEFORE the predicate (the body of the ticket).

## Original (Latin)

titulus: examen: comparatio CONTRA subtractionem insignatam (i minor len minus K) - frater codicis 80 sine zephyro

corpus:

Ex vitio quarto arcus http/tcp 2026-07-28 (scansio capitum 'i minor total_size - III' extra fines responso minusculo): forma 'a OP b - c' insignata ubi b minor c involvitur - codex 80 caecus quia zephyrum abest (comparatio contra EXPRESSIONEM subtractionis, non contra zephyrum). Classis ENORMIS in C (ansae 'i < len - K' ubique) et plerumque tuta (len >= K invariante) - ergo census ANTE praedicatum obligatorius: si sedes centenae, acus alia quaerenda (fortasse solum ubi c constans et fluxus formae probare nequit len >= c); si dozenae, forma directa codici 80 similis. Sanatio scripturae interim: forma additiva 'a + c OP b' (exemplar duplex nunc in http.c et in expandere silvae). Etiam involutio i64 MEMORY hanc formam commemorat.

## Audit (2026-12-15)

verdict: still valid
evidence: code 80 (EXAMEN_CODEX_SUBTRACTIO_COMPARATA,
  silva/fontes/silva_c89_semantica.h:430-446) is still described as an
  unsigned subtraction compared against ZERO only; the codes after it
  (81 interval contract, 82 signed genera, 83 onward identifiers,
  portability, CREDO, etc., up to line 605) include none for a
  comparison against a subtraction expression ('i < len - K'). Its
  blocker, Fluxus intervals (01KYMBTDGP), is fulfilled per the ticket
  links. No census of the syntactic form was looked for.
suggest: keep
