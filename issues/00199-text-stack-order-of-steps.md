<!-- issue 00199 | source: tabularium 01M34TSV72J2YY0H3DRXR1XK1W | written 2026-12-15 -->
# Text stack: order of steps - the body's (rasterizer at step 3) or the addendum's (PDF first, rasterizer at step 6)?

slug: text-stack-order-of-steps
tabularium id: 01M34TSV72J2YY0H3DRXR1XK1W
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: textus, consilium, ordo
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to:
  blocks: "A home-grown text stack ..." (parcatum, parked)

## Description
The body of the plan: 'stands as written'; the addendum reorders the
steps because the first consumer = PDF, not the screen. Finding F1
(review 2026-09-21): the PDF writer needs part of the outline layer (glyf
closure, CFF subrs, gvar instantiation), so '3 to 6 with nothing lost' is
not quite true - the outline layer must be split, or the first
releasable restricted to STATIC fonts. The decision fixes the WHOLE
order; it also blocks the first step (what is built first).

## Notes
(none)

## Original (Latin)
titulus: acervus textus: ordo graduum - corporis (rasterizator III) an additamenti (PDF primum, rasterizator VI)?

corpus:
```
Corpus plani: 'stat ut scriptum'; additamentum ordinem reordinat quia consumptor primus = PDF, non schermus. Inventum F1 (recensio 2026-09-21): scriptor PDF parte strati lineamentorum eget (clausura glyf, subr CFF, instantiatio gvar), ergo 'III ad VI nihilo amisso' non plane verum - stratum lineamentorum scindendum aut liberabile primum ad fontes STATICOS restringendum. Decisio ordinem TOTUM figit; obstat gradum primum quoque (quid primum aedificatur).
```

## Audit (2026-12-15)
verdict: still valid
evidence: no recorded decision on the order of steps in decreta.json
  (the only text-stack decision there is 01M3AGD3CBXS0208XD05C3ASAC on
  chorda). Only step 1 has begun (runae); neither a rasterizer nor a
  PDF writer exists in include/, so neither order has been acted on
  past the shared first step.
suggest: keep
