<!-- issue 00509 | source: tabularium 01M5WB106GKFFXJPPD9SMJFT28 | written 2026-12-15 -->
# probatio_processus: old sections leave "sleep" processes behind (sleep 30 x2, sleep 3 x2)

slug: process-tests-leave-sleep-processes
tabularium id: 01M5WB106GKFFXJPPD9SMJFT28
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: probationes, processus, relicti
within: none
blocked by / blocks / follows / relates to: none

## Description
Found while grex_proprius [own process group] (the fabrica MONITUM
[warning] "processus post exitum relicti" [processes left after exit])
was being tested, 2026-10-26, in worktree quinta: the old sections of
probatio_processus (timeout/abort via `sh -c`) leave grandchild
`sleep` processes alive after the suite exits. The MONITUM now names
this correctly (a true positive). Remedy: grex_proprius in those
sections, or explicitly kill/wait for the grandchildren.

## Notes
(none)

## Original (Latin)
titulus: probatio_processus sectiones veteres processus 'sleep' relinquunt (sleep 30 x2, sleep 3 x2)

corpus: Inventum dum grex_proprius (fabrica MONITUM 'processus post exitum relicti') probabatur 2026-10-26 in quinta: sectiones antiquae probatio_processus (timeout/abrumpere per sh -c) nepotes sleep post exitum suitae vivos relinquunt. MONITUM nunc id recte nominat (verum positivum). Remedium: grex_proprius in illis sectionibus aut nepotes explicite occidere/expectare.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: probationes/probatio_processus.c was rewritten for Windows
  (95d86c142, 2026-12-12: the test starts itself as the child). The
  old sections no longer use `sh -c ... sleep 30`; sections XVII/XVIII
  run `--infans nepos 8000` (lines 918, 947: the child leaves an
  8-second grandchild holding the pipes) and XX/XXI run
  `--infans claude 3000` under a 500 ms limit (1011, 1039). None of
  them sets grex_proprius (used only in `_sectio_grex_proprius`,
  1364ff). So a leftover grandchild is probably still left, but now
  the test binary itself for up to 8 s, not `sleep`. Not run.
suggest: rewrite (name the new sections and the self-child
  grandchildren; same remedy)
