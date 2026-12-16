<!-- issue 00482 | source: tabularium 01M5FNYERHBGC9TM0YGTGK688S | written 2026-12-15 -->
# Unicode letter/digit classification (General Category) for utf8/runae, as a generated table

slug: unicode-letter-digit-category-table
tabularium id: 01M5FNYERHBGC9TM0YGTGK688S
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: (none)
within: none
blocked by / blocks / follows / relates to: none

## Description
No house function says whether a code point is a letter or a digit
(Unicode General Category L*/N*). utf8.h does byte<->codepoint
conversion and runae [the house rune/code-point library] does
width/graphemes; neither classifies.

Found 2026-10-21 while drafting indagatio [house search] (D5,
project-specs/indagatio.md §VI): the plain-word query splitter had to
fall back to "split on spaces" and let the FTS5 tokenizer drop
punctuation; the ledger's splitter (gesta/fontes/tabularium.c:5190
`_littera_aut_cifra`) is ASCII-only and mis-splits accented Latin.

Shape: a GENERATED C table from DerivedGeneralCategory.txt (pinned UCD
version, like the width wish 01M2RHXBWP), with an API e.g.
`runae_categoria(runa)` + `runae_est_littera` / `runae_est_cifra`.
Consumers: indagatio query splitting, tabularium similar-titles, any
word-wise editing (scriba word motions).

## Notes
(none)

## Original (Latin)
titulus: utf8/runae: classis Unicode litterae/cifrae (categoria generalis) - tabula GENERATA

corpus: No house function says whether a code point is a letter or digit (Unicode General Category L*/N*). utf8.h does byte<->codepoint, runae does width/graphemes; neither classifies. Found 2026-10-21 drafting indagatio (D5, project-specs/indagatio.md §VI): the plain-word query splitter had to fall back to 'split on spaces' and let the FTS5 tokenizer drop punctuation; the ledger's splitter (gesta/fontes/tabularium.c:5190 _littera_aut_cifra) is ASCII-only and mis-splits accented Latin. Shape: a GENERATED C table from DerivedGeneralCategory.txt (pinned UCD version, like the width wish 01M2RHXBWP), API e.g. runae_categoria(runa) + runae_est_littera / runae_est_cifra. Consumers: indagatio query splitting, tabularium similar-titles, any word-wise editing (scriba word motions).

## Audit (2026-12-15)
verdict: still valid
evidence: include/runae.h declares no category / letter / digit
  function (latitudo, basis, ruptura, graphema, unitas, columna only);
  tools/runae_generare.c reads DerivedGeneralCategory.txt only for Cc
  Cs Zl Zp Mn Me. gesta/fontes/tabularium.c:5193 `_littera_aut_cifra`
  is still ASCII-only (a-z, A-Z, 0-9). Local ASCII helpers exist in
  lib/selectio.c, lib/uri.c, but no house classifier.
suggest: keep
