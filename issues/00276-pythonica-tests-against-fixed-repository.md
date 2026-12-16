<!-- issue 00276 | source: tabularium 01M4BN39GTVWNRNBS5E2CM651F | written 2026-12-15 -->
# pythonica: commit-machinery tests should run against a FIXED repository, not the live one - otherwise the verdict is invalidated by every commit

slug: pythonica-tests-against-fixed-repository
tabularium id: 01M4BN39GTVWNRNBS5E2CM651F
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: fabrica, pythonica, verdictum, git, photographia
within: fabrica slice 5: gates as verdicts - common granularity first (causes, enumerations, silva.py outside), then aedilis, fabrica, generata, oratio, pythonica (clausum, closed)

## Description
fabrica-5 T11 (2026-10-07): the pythonica suite under the reads log
[liber lectionum] (pythonica/lectiones.py + C children) writes 3,748
thousand lines; the honest key holds .git/HEAD, .git/index and the HEAD
commit object (photographiae [snapshots] = clones of the live
repository at HEAD; sigillum_arboris [tree seal] makes 210 git calls) -
every commit invalidates the verdict: maximum reuse 0%. Besides that,
~/.rhubarb/umbrae (snapshots, 41,500) - a declarable trace. Proposal:
tests of snapshots / commits / debt gates against a fixed repository
(git init in build/, fake commits) and UMBRAE_DIR under a declared
area; then re-assess the pythonica gate as a verdict. Joined with
...6RME / ...4WYGT / ...JFQ99 (time).

## Notes
(none)

## Original (Latin)
titulus: pythonica: probationes machinae commissionis contra repositorium FIXUM, non vivum - aliter verdictum omni commissione irritum

corpus: fabrica-5 T11 (2026-10-07): suita pythonica sub libro lectionum (pythonica/lectiones.py + C filii) MMMDCCXLVIII mille lineas scribit; clavis honesta .git/HEAD, .git/index et obiectum commissionis HEAD tenet (photographiae = clones repositorii vivi ad HEAD; sigillum_arboris CCX git vocationes) - omnis commissio verdictum irritat: reusus maximus 0%. Praeterea ~/.rhubarb/umbrae (photographiae, XLI mille D) - vestigium declarabile. Propositum: probationes photographiae/commissionis/portarum debitarum contra repositorium fixum (git init in build/, commissiones fictae) et UMBRAE_DIR sub area declarata; tunc porta pythonica ut verdictum iterum aestimanda. Coniunctum cum ...6RME/...4WYGT/...JFQ99 (tempus).

## Audit (2026-12-15)
verdict: partly done
evidence: pythonica/probare.sh (header) splits the suite (2026-10-23,
  wanted …VXWK8) into a pure part (probatio_silva.py, fake/temporary
  worlds) and a live-tree part (-arboris, `<porta titulus="pythonica-
  arboris" legit="*">`); UMBRAE_DIR is redirected to a temporary
  directory in probatio_silva.py:1624-1635. No fixed repository (no
  'git init' in pythonica/); whether the pure part still touches live
  HEAD (e.g. probatio_silva.py:315, 532 sigillum_arboris()) not
  checked by running.
suggest: rewrite: say what remains after the split (live-repo reads in
  the pure part, if any)
