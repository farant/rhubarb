<!-- issue 00605 | source: tabularium 01M7DG3S0RCCJW8M9ENHZKJK61 | written 2026-12-15 -->
# M5b: a native path for the cursor (run the root test suites through the native back end)

slug: cursor-native-differential-path
tabularium id: 01M7DG3S0RCCJW8M9ENHZKJK61
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: officina, cursor, m5b, dorsum
within: compiler (a regio, i.e. an area of the codebase)
blocked by / blocks / follows / relates to:
  blocked in fact (named in the body, not linked) by parked ticket
  01M6H28D (credo v2 not interpretable); status not in this chunk

## Description
cursor.sh [the cursor: runs the repository's root test suites under
the interpreter] runs the root suites interpreted; a differential
`-nativum` path (interpreted against native, per suite) was deferred
by decision A2 in M5b. It is in fact blocked by the parked ticket
01M6H28D (credo v2 [the test framework] is not interpretable: getpid,
setjmp, fork, signal) - without that no suite runs, native or not.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: M5b: semita nativa cursoris (suitae corporis per dorsum nativum)

corpus: cursor.sh suitas corporis interpretatas currit; semita -nativum differentialis (interpretata contra nativam per suitam) decreto A2 in M5b dilata. Impeditur re ipsa parco 01M6H28D (credo v2 non interpretabilis: getpid, setjmp, fork, signal) - sine eo nulla suita currit, nec nativa.

## Audit (2026-12-15)
verdict: still valid, but its blocker is out of date
evidence: officina/cursor.sh has no differential native-back-end
  path (its `-nativa` flag is about captured clang-native output for
  the gate, lines 95-113, not the officina back end). The section II
  REPORT still names "cursor -nativum" as section III
  (officina/phase-log.md:7221-7341). OUT OF DATE: the stated blocker
  01M6H28D (credo v2 not interpretable) - M5b section I's REPORT
  (phase-log.md:6456-6464, 2026-11-30) says the root credo suites now
  run in the interpreter unmodified (215 of 476 passed then; 251 by
  II.10), and project-specs/officina-m5b-plan-1.md:406 plans that
  park's closing.
suggest: rewrite - remove the 01M6H28D blocker; say it waits on the
  reentrant machinula / section III instead
