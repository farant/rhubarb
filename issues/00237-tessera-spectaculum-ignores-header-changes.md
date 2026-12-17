<!-- issue 00237 | source: tabularium 01M3N66QKQ34BRHETHAJYNGYXF | written 2026-12-15 -->
# tessera/spectaculum.sh ignores headers: an object is rebuilt only if its .c is newer

slug: tessera-spectaculum-ignores-header-changes
tabularium id: 01M3N66QKQ34BRHETHAJYNGYXF
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-28   last event: 2026-09-28
tags: tessera, aedificatio
within: tessera - terminal library (region)
blocked by / blocks / follows / relates to: none

## Description
Title as filed: tessera/spectaculum.sh [the tessera demo/showcase build
script] ignores headers: an object is rebuilt only if the .c is newer -
a change to tessera_modi.h alone would run the showcase with OLD escape
sequences.

compile_probationes.sh has newest_header, spectaculum.sh does not.
Today it is fresh only because the test runner shares tessera/build/;
plants leave planted objects there (rebuild after plants). Remedy:
carry newest_header over from compile_probationes.sh (or
saltuarius.sh). Found in tessera 1.2 T3 (worklog tessera_eventum
2026-09-28).

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: tessera/spectaculum.sh capita neglegit: objectum solum si .c recentior - mutatio tessera_modi.h sola spectaculum cum effugiis VETERIBUS curreret

corpus: compile_probationes.sh newest_header habet, spectaculum.sh non. Hodie recens solum quia cursor probationum tessera/build/ communicat; plantae objecta plantata ibi relinquunt (post plantas iterum aedificare). Remedium: newest_header ex compile_probationes.sh (aut saltuarius.sh) transferre. Inventum in tessera 1.2 T3 (worklog tessera_eventum 2026-09-28).

## Audit (2026-12-15)
verdict: still valid
evidence: tessera/spectaculum.sh:29-30 and :38-39 rebuild an object
  only when it is missing or older than its .c ('-nt "$src"'); no
  newest_header in tessera/spectaculum.sh.
suggest: keep
