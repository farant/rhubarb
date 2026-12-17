<!-- issue 00295 | source: tabularium 01M4K30AM9AS3PVQGCBSYV3QXC | written 2026-12-15 -->
# TMPDIR leftovers: '<word>-probatio-<epoch>/textus' (312 directories, 10-05..10-09) - an unknown test does not delete its scratch

slug: unknown-test-leaves-tmpdir-scratch
tabularium id: 01M4K30AM9AS3PVQGCBSYV3QXC
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-10   last event: 2026-10-10
tags: credo, tmpdir, reliquiae, probationes
within: (none)

## Description
Found in credo II T5 (2026-10-10, quinta): $TMPDIR holds 312 empty
directories of the form '<word>-probatio-<epoch>/textus' (words:
bibliotheca emendatio fontes indicis lectio nota registrum seminatio
signa stilus structura titulus typi; ~24 runs, mtime 10-05..10-09). The
letters '-probatio-' are in no .c file of this tree - the name is
perhaps composed at run time (a subsystem? another tree?). Remedy once
found: credo_area(c) (credo II T5) - an area per context, deleted after
purgare [cleanup]. A small matter in size, but 'red gate on code you
did not touch -> look in /tmp' (volumen_temporarium) teaches that
leftovers do harm in the end.

## Notes
(none)

## Original (Latin)
titulus: reliquiae TMPDIR: '<verbum>-probatio-<epocha>/textus' (312 directoria, 10-05..10-09) - probatio ignota scratch non delet

corpus: Inventum in credo II T5 (2026-10-10, quinta): $TMPDIR tenet 312 directoria vacua forma '<verbum>-probatio-<epocha>/textus' (verba: bibliotheca emendatio fontes indicis lectio nota registrum seminatio signa stilus structura titulus typi; ~24 cursus, mtime 10-05..10-09). Literae '-probatio-' in nullo .c huius arboris - nomen fortasse tempore cursus compositum (subsystema? arbor alia?). Remedium cum inventum: credo_area(c) (credo II T5) - area per contextum, post purgare deleta. Res parva magnitudine, sed 'red gate on code you did not touch -> look in /tmp' (volumen_temporarium) docet reliquias tandem nocere.

## Audit (2026-12-15)
verdict: cannot tell
evidence: No source writes '<word>-probatio-<epoch>' (grep for
  '-probatio-' finds only villa fixtures 'villa-probatio-temporaria'
  and specs/worklogs that cite this ticket). Fran's TMPDIR cannot be
  seen from here.
suggest: keep, or close if TMPDIR no longer gains such directories
