<!-- issue 00458 | source: tabularium 01M5B3DX29X00Y0TGYE1QCSH8N | written 2026-12-15 -->
# credo III (8): documentation tests - run the FAQ's recipes as tests

slug: credo-doc-tests-for-faq-recipes
tabularium id: 01M5B3DX29X00Y0TGYE1QCSH8N
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, interrogationes, documentatio
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)

## Description

Documentation tests (Rust doctests, Python doctest): run the recipes of
the interrogationes [the typed FAQ] (anchors of kind imperium
[command]) as tests, so that a 'Caution: unfixed' and the code going
out of step turn red.

The typed FAQ (lib/S.interrogationes.stml, 813 questions, 11 command
anchors) holds recipes. The audit's cautions ('Caution (audit
2026-10-18, unfixed): ...') are the places where recipe and code
disagree. A documentation test: the recipe runs; when the bug is
fixed, the caution turns red until it is deleted (like an expected
failure turning INOPINATA [unexpected]).

## Notes

(none)

## Original (Latin)

titulus: credo III (8): probationes documentorum (Rust doctests, Python doctest) - recepta interrogationum (ancorae imperium) ut probationes curre, ut 'Caution: unfixed' et codex discordantes rubeant

corpus: FAQ typatum (lib/S.interrogationes.stml, 813 interrogationes, imperia XI ancorae) recepta continet. Cautiones auditus ('Caution (audit 2026-10-18, unfixed): ...') = locus ubi receptum et codex discordant. Probatio documenti: receptum currit; cum vitium emendatur, cautio rubet usque ad deletionem (ut exspectata_fracta INOPINATA).

## Audit (2026-12-15)
verdict: still valid
evidence: the FAQ is now 99 files lib/<unit>.interrogationes.stml (the
  body's 'lib/S.interrogationes.stml' names this pattern); 30 lines
  'Caution (audit 2026-10-18, unfixed)' remain across them. Command
  anchors (imperium) are only rendered by tools/fabrica_interrogationes.c
  (lines 233, 477-482); nothing found that runs them as tests.
suggest: keep (update the counts when rewritten).
