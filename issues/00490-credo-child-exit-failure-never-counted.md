<!-- issue 00490 | source: tabularium 01M5KPSRY322ZDTESHJEAMK6NH | written 2026-12-15 -->
# probatio_credo section II (CREDO_CULPA in a child) cannot fail: _exit(I) is counted as a pass by credo_processus_iudicare

slug: credo-child-exit-failure-never-counted
tabularium id: 01M5KPSRY322ZDTESHJEAMK6NH
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: credo, probationes, vacua
within: none
blocked by / blocks / follows / relates to: none

## Description
Found 2026-10-23 while writing probatio_credo_volumina.c.
credo_processus_iudicare [credo = the house test framework; judge a
forked child] with signum_exspectatum 0 [expected signal 0] passes on
ANY normal exit (WIFEXITED) - it never reads WEXITSTATUS (it was built
for CREDO_NON_RUIT: "did not crash"). probatio_credo.c section II
signals failure in the child with `_exit(I)`, so the check "CREDO_CULPA
counts one failure and denies success" can never go red [an empty,
vacuous test].

Fix: fail the child with raise(SIGKILL) (as probatio_credo_volumina.c
does), and plant a fault to prove it. Also audit other suites for the
same child-`_exit(I)` pattern: grep credo_processus_incipere +
`_exit(I)`. Children also INHERIT the parent's failure counters
across fork - judge inner work by the increment of
credo_numerus_fracti(), not by an inner suite verdict.

## Notes
(none)

## Original (Latin)
titulus: probatio_credo sectio II (CREDO_CULPA in filio) vacua: _exit(I) a credo_processus_iudicare ut praeteritum numeratur

corpus: Found 2026-10-23 while writing probatio_credo_volumina.c. credo_processus_iudicare(signum_exspectatum 0) passes on ANY normal exit (WIFEXITED) - it never reads WEXITSTATUS (built for CREDO_NON_RUIT: 'did not crash'). probatio_credo.c II signals failure in the child with _exit(I), so the check 'CREDO_CULPA counts one failure and denies success' can never go red. Fix: fail the child with raise(SIGKILL) (as probatio_credo_volumina.c does), plant to prove. Also audit other suites for the same child-_exit(I) pattern: grep credo_processus_incipere + _exit(I). Children also INHERIT the parent's failure counters across fork - judge inner work by the increment of credo_numerus_fracti(), not by an inner suite verdict.

## Audit (2026-12-15)
verdict: still valid
evidence: probationes/probatio_credo.c:52-66 still ends the child of
  section II with `_exit(I);` and judges it with
  credo_processus_iudicare(..., ZEPHYRUM, ...); lib/credo.c ~1493
  still sets `praeteritus = (b32)(WIFEXITED(status) != ZEPHYRUM);`
  when the expected signal is 0, without reading WEXITSTATUS (a
  comment there now argues this is deliberate). Other suites not
  re-grepped.
suggest: keep
