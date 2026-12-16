<!-- issue 00553 | source: tabularium 01M600Y93SVHM9ERAHDHAGVB0W | written 2026-12-15 -->
# probatio_vicus_saltus is flaky: 'transaction read changed' on ~/.rhubarb/mensurae.volumen in the radix gate

slug: vicus-saltus-test-flaky-shared-volume
tabularium id: 01M600Y93SVHM9ERAHDHAGVB0W
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-28   last event: 2026-10-28
tags: probationes, fluctuatio, vicus

## Description
2026-10-27, in the sexta worktree: the peregrinatio commit (281c6a70)
failed the first time: radix 439/440, probatio_vicus_saltus 'not
judged: transaction read changed: ~/.rhubarb/mensurae.volumen' - the
volume was changed while being read (another session writing
measurements?). Run again: green. The test reads state outside the
tree.

## Notes
(none)

## Original (Latin)
titulus: probatio_vicus_saltus fluctuat: 'lectio transitus mutata' ~/.rhubarb/mensurae.volumen in porta radix

corpus: 2026-10-27 sexta, commissio peregrinatio (281c6a70) prima vice fracta: radix 439/440, probatio_vicus_saltus 'non iudicata: lectio transitus mutata: ~/.rhubarb/mensurae.volumen' - volumen dum legitur mutatum (sessio alia mensuras scribens?). Iterum: viridis. Probatio statum extra arborem legit.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the message comes from fabrica, not the test:
  lib/fabrica.c:2072-2076 ("lectio transitus mutata: "), when a file
  the action read changed during the run.
  probationes/probatio_vicus_saltus.c does not name mensurae.volumen;
  no commit found that excludes ~/.rhubarb/mensurae.volumen from
  fabrica's recorded reads. A flake cannot be judged by reading.
suggest: keep (parked) until it recurs
