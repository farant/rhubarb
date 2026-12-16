<!-- issue 00305 | source: tabularium 01M4SZQX0DM0K9E8QT267CH1CJ | written 2026-12-15 -->
# fabrica: snapshotting the WHOLE tree before and after every heal wave costs about 7 s of the 13.5 s css 'probare -vis' (the write-outside-trace guard)

slug: fabrica-whole-tree-snapshot-cost
tabularium id: 01M4SZQX0DM0K9E8QT267CH1CJ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: fabrica, celeritas, cursores-ad-gradus
within: (none)

## Description
Measured 2026-10-13 (cursores ad gradus [runners onto steps] T3b, with
`sample`): _vestigium_capere -> _arborem_photographare (stat/lstat of
the whole repository, recursively) runs before and after every action
wave in fabrica_sanare [fabrica's heal]. In 'probare -vis
probationes_css' [test, verbose, the css tests] (10 members) it took
about 7 s of the 15.6 s of samples; the real work (the tests
themselves) was about 2 s. The same happens on every library change
that reruns many members (a commit).

This is a hermeticity question, not a simple optimisation: the
'scriptura extra vestigium' [write outside the trace] guard has to see
the whole tree. Possible ways: one shared snapshot per wave (already
so?), skipping unmoved directories by directory mtime, FSEvents/kqueue,
or members in an area of their own (volumen [volume], fabrica vision
V). Spec: project-specs/cursores-gradus-spec.md; worklog
lib/fabrica.worklog.md 2026-10-13 T3b.

## Notes
- 2026-10-13: Partly done (cursores ad gradus T3c, Fran 2026-10-13):
  cost = 2 x members RUN x tree entries (110 thousand; about 0.35 s
  per snapshot). 64% of the tree was build/aedilis/obiecta/actiones;
  the store's parts (blobs, actions, generations) are now skipped
  (fabrica_via_thesauri): writing there is always allowed by
  fabrica_ordo, so skipping changes no verdict. css '-vis' 13.5 ->
  8.2 s, toml 54 -> 37 s; smoke test 50 [fumus L]. About 2.8 s remains
  in css -vis: the rest of build/ and the sources, still per member
  (snapshot per wave, directory mtime, FSEvents, or a volume area).

## Original (Latin)
titulus: fabrica: photographia ARBORIS TOTIUS ante et post quamque undam sanationis - ~7 s ex 13.5 s 'probare -vis' css (scriptura extra vestigium)

corpus: Mensuratum 2026-10-13 (cursores ad gradus T3b, sample): _vestigium_capere -> _arborem_photographare (stat/lstat repositorii totius, recursive) ante et post omnem undam actionis in fabrica_sanare; in 'probare -vis probationes_css' (X membra) ~7 s ex 15.6 s samplorum, opus verum (probationes ipsae) ~2 s. Idem in omni mutatione bibliothecae quae membra multa iterum currit (commissio). Quaestio hermeticitatis, non optimizatio simplex: custodia 'scriptura extra vestigium' arborem totam videre debet. Viae possibiles: photographia semel per unam undam communis (iam?), directoria immota per mtime directorii omittere, FSEvents/kqueue, aut membra in area sola (volumen, fabrica-visio V). Spec: project-specs/cursores-gradus-spec.md; worklog lib/fabrica.worklog.md 2026-10-13 T3b.

## Audit (2026-12-15)
verdict: already done
evidence: lib/fabrica.worklog.md '2026-11-10 - walk-free (`liber`) is
  the default (Fran's decision after T5)': with FABRICA_VESTIGIUM unset,
  members are judged from the git-tracked snapshot (_secuta_capere,
  tools/fabrica_sutura.c:1541) plus the S lines of their read log, with
  no tree walk; measured there radix -vis liber 570 s vs photographia
  789 s. The walk remains only for no git index, `-conferre`, and
  non-member actions. Read at dd41b2c2e, not run.
suggest: close
