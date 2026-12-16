<!-- issue 00202 | source: tabularium 01M34TTTN94K33KTB3ZTWQ3YV0 | written 2026-12-15 -->
# Text stack + addresses: one identity sentence splitter (sententia_fissio or oratio_sententiae) and key normalisation (NFC, spaces, quotations) written once?

slug: identity-sentence-splitter-and-normalisation
tabularium id: 01M34TTTN94K33KTB3ZTWQ3YV0
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: textus, consilium, inscriptio, oratio
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to:
  blocks: "Text addressing: sentence locations from hash + minting
    order with redirects (a general library; first case Lapide, adopted
    into markdown)" (parcatum, parked)

## Description
The addendum: the Brighton address scheme hashes sentences, so the
splitter carries identity - one changed rule changes all ids. The house
has two splitters: sententia_fissio (old) and oratio_sententiae (the
successor, T6). Measured 2026-09-21: oratio splits falsely on Lapide's
'vers.' (10 of 259). Key normalisation (NFC, spaces, the form of
quotations) must be written once - polytonic Greek and pointed Hebrew
have several encodings of the same text. Shared with the addressing
parked item 01M32P1023; it blocks step 1 of the stack (normalisation)
AND the address library.

## Notes
(none)

## Original (Latin)
titulus: acervus textus + inscriptiones: fissor sententiarum identitatis (sententia_fissio an oratio_sententiae) et normalizatio clavium (NFC, spatia, citationes) semel scripta?

corpus:
```
Additamentum: schema inscriptionum Brighton sententias hashat, ergo fissor identitatem portat - regula una mutata omnes ids mutat. Domus duos fissores habet: sententia_fissio (vetus) et oratio_sententiae (successor, T6). Mensuratum 2026-09-21: oratio in 'vers.' Lapidis falso scindit (X ex CCLIX). Normalizatio clavis (NFC, spatia, forma citationum) semel scribenda - Graeca polytonica et Hebraica punctata codificationes plures eiusdem textus habent. Communis parco inscriptionum 01M32P1023; obstat gradum I acervi (normalizatio) ET bibliothecam inscriptionum.
```

## Audit (2026-12-15)
verdict: still valid
evidence: both splitters still exist - lib/sententia_fissio.c and
  oratio/fontes/oratio_sententiae.c; no recorded decision in
  decreta.json chooses between them or fixes key normalisation, and
  runae has no normalisation yet (include/runae.h:7-8 lists it as to
  come). Whether oratio's abbreviation table now holds 'vers.' was not
  confirmed (a quick grep did not find it).
suggest: keep
