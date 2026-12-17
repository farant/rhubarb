<!-- issue 00116 | source: tabularium 01KZYJ7D3341MF5B41VNXF0JS9 | written 2026-12-15 -->
# Test-suite preflight: 66 seconds that IGNORE the filter (JS/oracle tests + generare)

slug: test-preflight-ignores-filter
tabularium id: 01KZYJ7D3341MF5B41VNXF0JS9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-13   last event: 2026-08-13
tags: probationes, perf, mensura, praevolatus, instrumenta
within: none
blocked by / blocks / follows / relates to: none

## Description
MEASURED 2026-08-13 with mensor [the timing tool] (its first
instrumented run, 131 tests, 180.6 s):

    test runs     95.1s  (53%)
    compilation   19.4s  (11%)
    PREFLIGHT     66.1s  (37%)

Compilation per test is MINIMAL: the slowest link is 0.30 s.

THE PREFLIGHT RUNS ON EVERY RUN, IGNORING THE FILTER. Visible in the
output: after "Libraries up to date" come
  - generare (0 directives from 0 files)
  - speculum velamen: JS test
  - forum velamen: JS test
  - mensa logica: JS test
  - qr gyrus (CoreImage oracle)
So './compile_tests.sh imago_png' took 43.9 s for a test of 1.2
seconds. Anyone working on a narrow task pays this on every run.

WHAT TO DO (not yet decided):
 (a) wrap the individual phases in 'mensor mensurare', so the flame
     picture breaks the preflight into its children; then we know WHICH
     of them holds the 66 seconds. A small change; the data already
     nests.
 (b) then consider whether the preflight should honour the filter:
     when './compile_tests.sh X' is run, the JS tests of other
     applications should perhaps be skipped.
NOTE: (a) BEFORE (b). Today we do not know which phase holds the time,
only the total.

The tool that found this was built the same day; this was its first
finding.

## Notes
(none)

## Original (Latin)
titulus:

    Praevolatus suitae: LXVI secunda quae filtrum NEGLEGUNT (probationes JS/oraculi + generare)

corpus (exactly as stored):

MENSURATUM 2026-08-13 per mensor (primus cursus instrumentatus, CXXXI probationes, CLXXX.6s):
    cursus probationum   95.1s  (53%)
    compilatio           19.4s  (11%)
    PRAEVOLATUS          66.1s  (37%)
Compilatio per probationem MINIMA est - nexus tardissimus 0.30s.

PRAEVOLATUS OMNI CURSU CURRIT, FILTRO NEGLECTO. In effusione visibilis: post "Libraries up to date" sequuntur
  - generare (0 directivae ex 0 filis)
  - speculum velamen: probatio JS
  - forum velamen: probatio JS
  - mensa logica: probatio JS
  - qr gyrus (oraculum CoreImage)
Ideo './compile_tests.sh imago_png' XLIII.9s cepit pro probatione unius secundae et duarum decimarum. Qui in opere angusto laborat id omni cursu solvit.

QUOD FACIENDUM (nondum decretum):
 (a) phases singulas 'mensor mensurare' involvere, ut pictura flammae praevolatum in filias solvat - tunc scitur QUAE earum LXVI secunda tenet. Mutatio parva; datum iam nidificatur.
 (b) deinde deliberare an praevolatus filtrum honorare debeat: cum './compile_tests.sh X' curritur, probationes JS aliarum applicationum fortasse omittendae sunt.
NOTA: (a) ANTE (b). Nunc nescimus quae phasis tempus tenet - solum summam.

Instrumentum quod hoc invenit eodem die aedificatum est; hoc primum inventum eius fuit.

## Audit (2026-12-15)
verdict: partly done
evidence: compile_tests.sh:1098-1113 now names the residual as
  'suita.tempus.praevolatus' in the timing tree (the comment cites the
  66 s of 180 measured 2026-08-13), and compile_tests.sh:272 speaks of
  a preflight cost 'retired 2026-08-25'. Speculum generation honours
  the filter (compile_tests.sh:623-624, inside run_speculum). But the
  JS syntax gate and the JS shell tests still run on every run with no
  filter check: compile_tests.sh:667-700 (js_syntaxis, speculum
  velamen probatio_velaminis.js, forum velamen probatio_fori.js), on
  macOS only. Not timed today; whether preflight still costs ~66 s is
  unknown.
suggest: rewrite: (a) is in part done (the residual is named, not yet
  broken into children); keep (b), make the JS tests honour the filter
