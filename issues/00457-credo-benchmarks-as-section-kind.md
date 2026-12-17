<!-- issue 00457 | source: tabularium 01M5B3DV3ZPP2MPRKXJZWYS89C | written 2026-12-15 -->
# credo III (7): benchmarks as a kind of section

slug: credo-benchmarks-as-section-kind
tabularium id: 01M5B3DV3ZPP2MPRKXJZWYS89C
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, mensura
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)

## Description

Measurements as a kind of section (as Go testing.B, criterion.rs):
warm-up, iterations, statistics, comparison with mensor's history [the
house timing recorder] (a named regression).

A hand-made example: probationes/probatio_flatura_benchmark.c (always
exits 0, is not a test - to be placed under tools/ or in a measurement
kind). History through mensor already exists; what is missing is a
section that controls iterations and statistics and judges against
history.

## Notes

(none)

## Original (Latin)

titulus: credo III (7): mensurationes ut genus sectionis (Go testing.B, criterion.rs) - calefactio, iterationes, statistica, comparatio cum historia mensoris (regressio nominata)

corpus: Exemplar manu factum: probationes/probatio_flatura_benchmark.c (semper exitus 0, non probatio - sub tools/ aut genere mensurationis collocandum). Historia per mensorem iam exstat; deest sectio quae iterationes et statisticam regit et contra historiam iudicat.

## Audit (2026-12-15)
verdict: still valid
evidence: probationes/probatio_flatura_benchmark.c still in
  probationes/, ends 'redde 0;' (line 210), no CredoSectio; no
  benchmark/measurement section kind in include/credo.h.
suggest: keep
