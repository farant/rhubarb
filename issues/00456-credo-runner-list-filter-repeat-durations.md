<!-- issue 00456 | source: tabularium 01M5B3DS3H6QHAHM44KSHVW12Y | written 2026-12-15 -->
# credo III (6): runner conveniences - list, pattern filter, repeat, slowest

slug: credo-runner-list-filter-repeat-durations
tabularium id: 01M5B3DS3H6QHAHM44KSHVW12Y
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, cursor
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)
answers to: compile_tests filter = substring: CREDO_SECTIO with a
  filter that catches several suites goes red (parked work, parked)

## Description

Conveniences of the runner: list sections without running them
(CREDO_INDEX), filter by pattern rather than exact title,
CREDO_ITERA=N [repeat N times] (go test -count, for flakiness), the
slowest sections (pytest --durations, from mensor [the house timing
recorder]).

Small, each a few lines. Listing is useful to tools: the build and
agents can see a suite's sections without running it
(--gtest_list_tests, pytest --collect-only, cargo test -- --list).
CREDO_SECTIO today accepts only the EXACT title (cf. park 01M56A5A35:
compile_tests' filter is a substring, and CREDO_SECTIO with a filter
that catches several suites goes red). Timing data per section is
already in the annals (mensor) - what is missing is the report, not
the measurement.

## Notes

(none)

## Original (Latin)

titulus: credo III (6): commoda cursoris - sectiones enumerare sine cursu (CREDO_INDEX), filtrum per formam non titulum exactum, CREDO_ITERA=N (go test -count, fluctuationes), sectiones lentissimae (pytest --durations, ex mensore)

corpus: Parva, singula paucarum linearum. Enumeratio utilis instrumentis: fabrica et agentes sectiones suitae videre possunt sine executione (--gtest_list_tests, pytest --collect-only, cargo test -- --list). CREDO_SECTIO hodie titulum EXACTUM solum accipit (cf. parcum 01M56A5A35: filtrum compile_tests substringum, CREDO_SECTIO plures suitas capiens rubet). Data temporum per sectionem iam in annalibus (mensor) - relatio deest, non mensura.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/credo.c:3134-3164 - CREDO_SECTIO is still matched by exact
  strcmp against section titles; no CREDO_INDEX, no CREDO_ITERA, no
  durations report in include/credo.h or lib/credo.c.
suggest: keep
