<!-- issue 00201 | source: tabularium 01M34TTKNZ7Y61Q7V5AAQWDYB7 | written 2026-12-15 -->
# Text stack: gamma and subpixel-positioning policy (taste; recurring 'render-and-look' sessions) - who judges, by what rite?

slug: text-stack-gamma-policy-who-judges
tabularium id: 01M34TTKNZ7Y61Q7V5AAQWDYB7
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: textus, consilium, gustus
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to: none besides the parent

## Description
Risk 1 of the plan: perceptual quality without an oracle. The decision
is not about code but about a RITE: fixed specimen pages (Latin at 11 px,
Greek with breathings, pointed Hebrew, bidirectional lines) on real
screens, at a fixed time. The process engine (invoked rites) suits this.
It blocks only the rasterizer step (step 6 of the addendum), not PDF.

## Notes
(none)

## Original (Latin)
titulus: acervus textus: politica gamma et positionis subpixellorum (gustus; sessiones 'redde-et-aspice' recurrentes) - quis iudicat, quo ritu?

corpus:
```
Periculum I plani: qualitas perceptiva sine oraculo. Decisio non de codice sed de RITU: paginae specimen fixae (Latina XI px, Graeca cum spiritibus, Hebraica punctata, lineae bidirectionales) in schermatis veris, tempore fixo. Motor processuum (ritus invocati) huic convenit. Obstat gradum rasterizatoris (VI additamenti) solum, non PDF.
```

## Audit (2026-12-15)
verdict: still valid
evidence: no outline rasterizer exists in include/ (the drawn glyphs in
  include/glyphae_ductae.h are box/block/braille shapes drawn to cell
  size, not font rendering); no recorded decision on gamma policy in
  decreta.json.
suggest: keep
