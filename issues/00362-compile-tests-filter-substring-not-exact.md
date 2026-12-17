<!-- issue 00362 | source: tabularium 01M56A5A35WGC6HV738Q20GF9X | written 2026-12-15 -->
# compile_tests matches its filter as a substring, so CREDO_SECTIO with a filter that catches several suites turns red

slug: compile-tests-filter-substring-not-exact
tabularium id: 01M56A5A35WGC6HV738Q20GF9X
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: compile_tests, credo, planta, instrumenta
within: none
blocked by / blocks / follows / relates to: answers to (respondet-ad)
  "credo III (6): runner conveniences - list sections without running
  them (CREDO_INDEX), filter by pattern rather than exact title,
  CREDO_ITERA=N (like go test -count, for flaky tests), slowest
  sections (like pytest --durations, from the timer)" (wanted; apertum,
  open)
signature: Opus 5.5

## Description
The compile_tests filter is turned into 'probatio_*FILTRUM*.c' [a glob
over test files named probatio_*.c] - there is no exact match. So the
filter 'probatio_exemplar' also catches dithering_exemplaria,
exemplaria, pictor_exemplar and stml_exemplaria. With CREDO_SECTIO=iter
[run only the named section] the other suites report 'sectio nulla'
[no such section] as FRACTA [broken], so silva.planta [the planting /
landing step] shouts 'porta post reversionem non viridis' [gate not
green after the revert] even though the patch was restored (hospitium
v3 T8, 2026-10-17). The fix used at the time: give the test a unique
name (probatio_exemplar_applicatio). The real fix: a form of exact
matching (e.g. 'exemplar$' or '=exemplar'), or an unknown CREDO_SECTIO
in suites not named is not counted as broken, or planta sets an exact
filter.

## Notes
(none)

## Original (Latin)
titulus: compile_tests filtrum = substringum: CREDO_SECTIO cum filtro qui plures suitas capit rubet

corpus: Filtrum compile_tests in 'probatio_*FILTRUM*.c' vertitur - nulla congruentia exacta. 'probatio_exemplar' etiam dithering_exemplaria, exemplaria, pictor_exemplar, stml_exemplaria capit. Cum CREDO_SECTIO=iter suitae ceterae 'sectio nulla' FRACTA dant, ergo silva.planta 'porta post reversionem non viridis' clamat etsi plagula restituta est (hospitium v3 T8, 2026-10-17). Remedium tum: probatio nomine unico (probatio_exemplar_applicatio). Remedium verum: forma congruentiae exactae (e.g. 'exemplar$' aut '=exemplar'), aut CREDO_SECTIO ignota in suitis non nominatis non fracta, aut planta filtrum exactum ponat.

## Audit (2026-12-15)
verdict: still valid
evidence: compile_tests.sh:572 and :806 still build the filter as
  find ... -name "probatio_*${FILTER}*.c" (substring, no exact form);
  lib/credo.c:3161 still prints "FRACTA: CREDO_SECTIO '%s' - sectio
  nulla in suita" for a suite without the named section. Did not
  check silva.planta itself.
suggest: keep (or merge with the "credo III (6): runner conveniences"
  wish it answers)
