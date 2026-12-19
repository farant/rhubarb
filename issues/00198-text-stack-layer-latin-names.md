<!-- issue 00198 | source: tabularium 01M34TSNG5ME2TCB7BR7QJ3MCB | written 2026-12-15 -->
# Text stack: the Latin names of the layers (Unicode core, font parser, shaper, outlines, rasterizer, cache, layout, display list, PDF)?

slug: text-stack-layer-latin-names
tabularium id: 01M34TSNG5ME2TCB7BR7QJ3MCB
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-29
tags: textus, consilium, nomina
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to:
  blocks: "A home-grown text stack ..." (parcatum, parked)

## Description
From the plan text-stack-visio.md: 'names are left unsealed here'. This
BLOCKS the first commit of each step (files, functions and tests carry
the name). The house ceremony: names sealed once, never changed. Options
open; candidates to be proposed after consulting the glossary
(oratio/glossarium.stml).

## Notes
- 2026-09-29: 2026-09-28 Fran: Unicode core = `runae` (a library over
  utf8; runa = codepoint in the house's usage). First stone: width +
  graphemes (UAX #29), plan project-specs/unicode-width-graphemes-plan.md
  (rhubarb-secunda 24d34ab2). Normalisation, case, line breaks, bidi
  later IN THE SAME library when they are pulled. The other layers (font
  parser, shaper, ...) still without names.
- 2026-09-29: 2026-09-29: the FIRST layer named - Unicode core = 'runae'
  (Fran, D1 of the unicode-width-graphemes plan; prefix runae_). The
  other layers (font parser, shaper, outlines, rasterizer, cache,
  layout, display list, PDF) still without names.

## Original (Latin)
titulus: acervus textus: nomina Latina stratorum (nucleus Unicode, parsator fontium, formator, lineamenta, rasterizator, cache, dispositio, index exhibitionis, PDF)?

corpus:
```
Ex planum text-stack-visio.md: 'names are left unsealed here'. OBSTAT commissum primum cuiusque gradus (plagulae, functiones, probationes nomen ferunt). Caerimonia domus: nomina sigillata semel, numquam mutata. Optiones apertae; candidati proponendi cum glossario (oratio/glossarium.stml) consulto.
```

## Audit (2026-12-15)
verdict: partly done
evidence: the first layer is named and built - include/runae.h,
  lib/runae.c (prefix runae_). No header for any other layer (font
  parser, shaper, outlines, rasterizer, cache, layout, display list,
  PDF) was found in include/, and no recorded decision in decreta.json
  names them.
suggest: rewrite (narrow the title to the layers still unnamed)
