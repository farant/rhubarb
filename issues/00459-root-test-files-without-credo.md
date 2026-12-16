<!-- issue 00459 | source: tabularium 01M5B3ETJXZ1ZZ4TP1EHJV0W6X | written 2026-12-15 -->
# probationes/: 17 probatio_* files that do not use credo

slug: root-test-files-without-credo
tabularium id: 01M5B3ETJXZ1ZZ4TP1EHJV0W6X
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, probationes, fenestra
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)
relates to (named in the body): credo III (7): benchmarks as a kind of
  section (01M5B3DV3ZPP, wanted, open)

## Description

probationes/ [the root test folder]: 17 probatio_* files without credo
[the house test framework] - 12 fenestra [window] programs
(demonstrations; pure tests inside tempus/delineare/gradientum to be
extracted into real suites, fenestra with -imago [render to image]),
capsula + libri (hand-made: to be converted to credo v2),
flatura_benchmark (not a test: under tools/ or a measurement kind),
combinado + capsula_caudae (arguments).

Census 2026-10-19: compile_tests.sh only builds 14 files as 'GUI',
never runs them (a hand-kept list, ~line 702): fenestra delineare
tempus pagina elementa gradientum imago dithering navigator combinado
vitrea vitrea_tabella vitrea_hospes capsula_caudae - 12 of them open a
window and stay in the event loop (the -sanitare [sanitizer] cover now
skips them: fenestra_creare without CREDO_, b82d00df). They run as
tests but are hand-made: capsula (770 lines, proba_* functions
returning VERUM/FALSUM [true/false]), libri (Summa successus/fallitae
[summary of passes/failures]). flatura_benchmark always exits 0.

Proposal: (a) tests of pure functions inside the demonstrations go
into credo suites (the tag 'fenestra' already exists for sections that
truly need a window); a demonstration with an -imago mode (as pictor /
scriba do); (b) capsula + libri to v2 by hand; (c) flatura_benchmark to
measurements (01M5B3DV3ZPP); (d) compile_tests' GUI list derived from
an annotation/unit, not kept by hand.

## Notes

(none)

## Original (Latin)

titulus: probationes/: XVII plagulae probatio_* sine credo - XII programmata fenestrae (demonstrationes; probationes purae intra tempus/delineare/gradientum in suitas veras extrahendae, fenestra cum -imago), capsula + libri (manu factae: in credo v2 convertendae), flatura_benchmark (non probatio: sub tools/ aut genus mensurationis), combinado + capsula_caudae (argumenta)

corpus: Census 2026-10-19: compile_tests.sh XIV plagulas ut 'GUI' struit solum, numquam currit (indice manu ~linea 702): fenestra delineare tempus pagina elementa gradientum imago dithering navigator combinado vitrea vitrea_tabella vitrea_hospes capsula_caudae - XII fenestram aperiunt et in gyro eventuum manent (tegmen -sanitare eas nunc omittit: fenestra_creare sine CREDO_, b82d00df). Currunt ut probationes sed manu factae: capsula (DCCLXX lineae, proba_* functiones VERUM/FALSUM), libri (Summa successus/fallitae). flatura_benchmark semper exitus 0. Propositum: (a) probationes functionum purarum intra demonstrationes in suitas credo (signum 'fenestra' iam exstat pro sectionibus quae fenestram vere petunt); demonstratio cum modo -imago (exemplar pictor/scriba); (b) capsula + libri in v2 manu; (c) flatura_benchmark ad mensurationes (01M5B3DV3ZPP); (d) index GUI compile_tests ex annotatione/unitate, non manu.

## Audit (2026-12-15)
verdict: still valid
evidence: grep -L CredoSectio probationes/probatio_*.c lists exactly
  the 17 named files (capsula, capsula_caudae, combinado, delineare,
  dithering, elementa, fenestra, flatura_benchmark, gradientum, imago,
  libri, navigator, pagina, tempus, vitrea, vitrea_hospes,
  vitrea_tabella) plus credo and credo_processus. compile_tests.sh
  still has its GUI section (lines 82, 157-160); the hand list at ~702
  not re-read.
suggest: keep
