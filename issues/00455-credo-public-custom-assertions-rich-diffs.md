<!-- issue 00455 | source: tabularium 01M5B3DQ4FKT45P8RYNR8G8FZ8 | written 2026-12-15 -->
# credo III (5): a public API for custom assertions, plus rich diffs

slug: credo-public-custom-assertions-rich-diffs
tabularium id: 01M5B3DQ4FKT45P8RYNR8G8FZ8
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, API, diagnostica
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)

## Description

A public API for custom assertions (credo_notare [record] with values
and location) plus rich differences (a unified diff of multi-line
strings) - so that a library can write CREDO_STML_AEQUALIS [STML
equal] (with the tree path) or name the first difference.

_credo_notare, with its '_' prefix, is internal: a library cannot
properly write a house assertion of its own (stml equality with the
node path, the silva tree with location, a table with order). Composed
matchers (Hamcrest/gmock/Catch2) do not work in C89 - house helpers
over a public credo_notare do. Differences: pytest assertion
rewriting, Rust pretty_assertions - a broken multi-line string shown
as a unified diff, not as two blocks.

## Notes

(none)

## Original (Latin)

titulus: credo III (5): API publicum assertionum propriarum (credo_notare cum valoribus et loco) + differentiae divitiae (diffa unificata chordarum multilinearium) - ut bibliotheca CREDO_STML_AEQUALIS (via arboris) aut primam differentiam nominet

corpus: _credo_notare praefixo '_' internum est: bibliotheca assertionem domesticam (stml aequalis cum via nodi, arbor silvae cum loco, tabula cum ordine) recte scribere non potest. Matchers compositi (Hamcrest/gmock/Catch2) in C89 non valent - adiutores domestici super credo_notare publicum valent. Differentiae: pytest assertion rewriting, Rust pretty_assertions - chorda multilinearis fracta ut diffa unificata, non duo massae.

## Audit (2026-12-15)
verdict: partly done
evidence: the recording functions are all still '_'-prefixed
  (_credo_notare and ~25 variants, include/credo.h:553-768); no public
  credo_notare. String assertions now show both values and a window
  round the first difference, with a 'Differentia:' line
  (include/credo.h:236-243, comment dated credo III 2026-10-19); no
  unified diff of multi-line strings found (grep 'unificat|diffa' in
  lib/credo.c: nothing).
suggest: rewrite: keep the public-API half and the unified diff; say
  first-difference windows already exist.
