<!-- issue 00204 | source: tabularium 01M34TV4Y0HSBCPXPBPMCHKAAE | written 2026-12-15 -->
# Text stack: the collation sister (UCA with tailorings, calendars) - part of the stack, a separate library, or deferred until printed indexes?

slug: text-stack-collation-sister-library
tabularium id: 01M34TV4Y0HSBCPXPBPMCHKAAE
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: textus, consilium, collatio
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to: none besides the parent

## Description
The plan: 'sibling library, separate decision'. The first concrete
consumer = printed indexes per language (the addendum). The house
already has calendarium_liturgicum/sanctorale/fasti (the calendar part).
Nothing is blocked before the PDF step; the decision can be deferred.

## Notes
(none)

## Original (Latin)
titulus: acervus textus: soror collationis (UCA cum tailorings, calendaria) - pars acervi, bibliotheca separata, an differtur usque ad indices impressos?

corpus:
```
Planum: 'sibling library, separate decision'. Consumptor primus concretus = indices impressi per linguam (additamentum). Domus calendarium_liturgicum/sanctorale/fasti iam habet (pars calendaria). Nihil obstat ante gradum PDF; decisio differri potest.
```

## Audit (2026-12-15)
verdict: still valid
evidence: no collation library in include/ and no recorded decision
  in decreta.json; include/runae.h:8 says "Locale (collatio, formae)
  NUMQUAM hic" - collation will not go into runae. The PDF step, before
  which nothing is blocked, has not begun.
suggest: keep
