<!-- issue 00203 | source: tabularium 01M34TV0TGZBEJF5ASMBYTEWE0 | written 2026-12-15 -->
# Text stack: where the oracle corpora live (HarfBuzz test/shape with restrictively licensed fonts, Unicode bundles, FreeType goldens) - outside the tree, with the gate returning 'exit 2' when the corpus is absent?

slug: text-stack-oracle-corpora-location
tabularium id: 01M34TV0TGZBEJF5ASMBYTEWE0
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-29
tags: textus, consilium, oraculum, porta
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to:
  blocks: "A home-grown text stack ..." (parcatum, parked)

## Description
The plan: corpora outside the shipped tree, at a pinned version.
Conflict with the cold-tree gate (question 01M1QEETQY: the suite must be
green in a fresh clone). Candidate solution: the gate, with the corpus
absent, returns 'exit 2 = nothing ran', never red or green (the house
contract). It blocks the step-1 harness (the Unicode conformance bundles
- free, but large) - so the first step.

## Notes
- 2026-09-29: 2026-09-28 Fran (for the Unicode bundles only): UCD 15.1.0
  fetched once, SHA-256 recorded, committed IN THE TREE under
  probationes/fixa/unicode/15.1.0/ (no staleness, no network). The other
  corpora (HarfBuzz test/shape with fonts, FreeType goldens) remain an
  open question.
- 2026-09-29: 2026-09-29 (D8 of the runae plan): the Lapide corpus also
  IN THE TREE - specimens of 35 languages (4 KiB, whole paragraphs) under
  probationes/fixa/runae/corpus/ with PROVENANCE (lapide 7b00f3b0), ICU
  goldens (aurum_icu.txt, aurum_graphemata.txt) and folium
  (probationes/fixa/folium/) committed. frigida_probare [the cold-tree
  test] gave only U8 oratio red (another cause, the glossary) - the
  corpora in the tree did not break the cold gate. The question remains
  open for HarfBuzz/FreeType.

## Original (Latin)
titulus: acervus textus: ubi corpora oraculorum habitent (HarfBuzz test/shape cum fontibus restrictive licentiatis, fasciculi Unicode, aurea FreeType) - extra arborem, et porta corpore absente 'exitus 2' reddat?

corpus:
```
Planum: corpora extra arborem navatam, versione fixa. Conflictus cum porta arboris frigidae (quaestio 01M1QEETQY: suita in clone recenti viridis esse debet). Solutio candidata: porta corpore absente 'exitus 2 = nihil cucurrit' reddat, numquam rubrum aut viride (contractus domus). Obstat harnesium gradus I (fasciculi conformitatis Unicode - liberi, sed magni) - ergo gradum primum.
```

## Audit (2026-12-15)
verdict: partly done
evidence: the Unicode part is settled and in place, as the notes say:
  probationes/fixa/unicode/15.1.0/ exists in the tree. The HarfBuzz and
  FreeType corpora remain undecided; no shaper or font parser exists
  yet to need them.
suggest: rewrite (narrow to the HarfBuzz test/shape and FreeType
  corpora)
