<!-- issue 00460 | source: tabularium 01M5B73Q7DB5XG62A2NFDS626A | written 2026-12-15 -->
# House library: exact stratified permutation test (from D133)

slug: library-exact-stratified-permutation-test
tabularium id: 01M5B73Q7DB5XG62A2NFDS626A
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: knotapel, bibliotheca
within: knotapel research (region)

## Description

D133's main.c holds an exact stratified permutation test. Group labels
are permuted within strata; per stratum it computes the subset-sum
count distribution by dynamic programming with magnus [the house
big-integer library] (two alternating pools keep memory bounded); the
strata are convolved; p = P(T >= t) is an exact fraction, the null mean
is exact, and the smaller group's sum is used with reflection. It is
checked against brute force and against both reflection directions.
This is a general algorithm; promote it to a house library (with an API
sketch for Fran's approval) when a second consumer appears.
knotapel/demo_133_labels_distance/main.c (subset_counts, convolve,
run_test).

## Notes

(none)

## Original (Latin)

titulus: house library: exact stratified permutation test (from D133)

corpus: D133's main.c holds an exact stratified permutation test. Group labels are permuted within strata; per stratum it computes the subset-sum count distribution by dynamic programming with magnus (two alternating pools keep memory bounded); the strata are convolved; p = P(T >= t) is an exact fraction, the null mean is exact, and the smaller group's sum is used with reflection. It is checked against brute force and against both reflection directions. This is a general algorithm; promote it to a house library (with an API sketch for Fran's approval) when a second consumer appears. knotapel/demo_133_labels_distance/main.c (subset_counts, convolve, run_test).

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo_133_labels_distance/main.c has subset_counts
  (761), convolve (813), run_test (959). subset_counts appears only
  there and in that demo's demo-snapshot.c; no second consumer and no
  house library for it found (grep 'permutation test' in knotapel/
  outside D133: nothing).
suggest: keep (it waits on a second consumer by design).
