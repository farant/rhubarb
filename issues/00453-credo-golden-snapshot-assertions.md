<!-- issue 00453 | source: tabularium 01M5B3DK29RE0302Z23W80RG5G | written 2026-12-15 -->
# credo III (3): golden (snapshot) assertions with an update mode

slug: credo-golden-snapshot-assertions
tabularium id: 01M5B3DK29RE0302Z23W80RG5G
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, aurea, snapshot
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)

## Description

Golden (snapshot) assertions with an update mode:
CREDO_AUREUM("title", string) against a saved file;
CREDO_AUREA_RENOVARE=1 rewrites it, and the difference is reviewed
through git (as in insta, Jest, Go -update).

Formatters, printers, emitters, the silva tree, effect summaries: large
parts of the silva/md/html/toml suites hold expected strings written by
hand. Officina already does golden output for a suite's WHOLE output
(captare.sh), not per assertion. Golden files = fixtures (the fixture's
job); updating never happens in a gate (by hand only). Caution: a
frozen input is a lesson (vindex, canon_corpus 2026-10-19).

## Notes

(none)

## Original (Latin)

titulus: credo III (3): assertiones aureae (snapshot) cum modo renovandi - CREDO_AUREUM("titulus", chorda) contra plagulam servatam, CREDO_AUREA_RENOVARE=1 rescribit, differentia per git recensetur (insta, Jest, Go -update)

corpus: Formatores, impressores, emissores, arbor silvae, compendia effectus: magnae partes suitarum silva/md/html/toml chordas exspectatas manu scriptas tenent. Officina aureum per effusionem TOTAM suitae iam facit (captare.sh), non per assertionem. Plagulae aureae = fixturae (munus fixtura); renovatio numquam in porta (solum manu). Cave: initus congelatus doctrina est (vindex, canon_corpus 2026-10-19).

## Audit (2026-12-15)
verdict: still valid
evidence: no CREDO_AUREUM or CREDO_AUREA_RENOVARE in include/credo.h or
  lib/credo.c.
suggest: keep
