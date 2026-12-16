<!-- issue 00577 | source: tabularium 01M6MFYK7GZ22WV99J68RJFQR9 | written 2026-12-15 -->
# processus_incipere: set CLOEXEC on the parent's pipe read ends (children inherit their siblings' pipes)

slug: process-spawn-pipes-need-cloexec
tabularium id: 01M6MFYK7GZ22WV99J68RJFQR9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-04   last event: 2026-11-04
tags: processus, fistula, puncta-parallela
within: -
blocked by / blocks / follows / relates to: -
other fields: anchored to lib/processus_posix.c; signed Opus 5.5

## Description

T4 review of puncta-parallela (L7): processus_incipere (start a
process) sets no FD_CLOEXEC on the parent's pipe read ends, so child
k inherits 3 fds per earlier sibling (lsof: 2, 5, 8, 11 for four
uncinus_mensura workers). Harmless for L3 (orphans still die on
SIGPIPE at their next line), but any caller spawning several children
leaks fds into them and could keep a pipe open past a sibling's exit.
Fix belongs in lib/processus_posix.c (fcntl F_SETFD FD_CLOEXEC on the
parent-side ends), with a test that a second child does not hold the
first child's pipe; touches every processus caller, so not done
inside L3.

## Notes
(none)

## Original (Latin)
titulus: processus_incipere: CLOEXEC in finibus legendi fistularum (filii fistulas fratrum hereditant)

corpus:
T4 review of puncta-parallela (L7): processus_incipere sets no FD_CLOEXEC on the parent's pipe read ends, so child k inherits 3 fds per earlier sibling (lsof: 2, 5, 8, 11 for four uncinus_mensura workers). Harmless for L3 (orphans still die on SIGPIPE at their next line), but any caller spawning several children leaks fds into them and could keep a pipe open past a sibling's exit. Fix belongs in lib/processus_posix.c (fcntl F_SETFD FD_CLOEXEC on the parent-side ends), with a test that a second child does not hold the first child's pipe; touches every processus caller, so not done inside L3.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/processus_posix.c:1095-1098 makes fistula_ef,
  fistula_er, fistula_exec and (new) fistula_in with plain pipe();
  the only FD_CLOEXEC is line 1108, on fistula_exec[I]. The file was
  changed on 2026-12-09 (a39a49ee4, stdin introitus) without adding
  CLOEXEC to the parent-side ends. Not run.
suggest: keep (the new fistula_in write end needs the same).
