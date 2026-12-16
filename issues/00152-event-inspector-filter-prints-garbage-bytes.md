<!-- issue 00152 | source: tabularium 01M1G8NN7FZ30GEYA4T6WATBNB | written 2026-12-15 -->
# probatio_eventus_inspector: the value of property 'filtrum_quaestio' prints raw bytes (dangling string data?)

slug: event-inspector-filter-prints-garbage-bytes
tabularium id: 01M1G8NN7FZ30GEYA4T6WATBNB
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-02   last event: 2026-09-02
tags: probatio, persistentia, chorda, eventus, latens
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Found 2026-09-02 because the root suite's output was invalid UTF-8
(which killed the worker of the pythonica shadow [the shadow-clone test
runner]). In the full-run log, section probatio_eventus_inspector,
event [1656] PONERE_PROPRIETAS (set property) 792e30d3-...
(LibrariumStatus) prints `filtrum_quaestio=(` followed by the bytes
`\xa6\xd1o\x01` — not text.

_imprimere_chorda itself is careful (prints with %c per byte up to the
length, capped at 50), so the DATA of the value's chorda [the house
string type] is itself spurious: dangling data (memory freed or never
set) in the persistence log or in the test fixture. The test stays
green because it asserts nothing about the value.

To investigate: where the 'filtrum_quaestio' value in the event log
comes from (persistentia_memoria.c:250 EVENTUS_PONERE_PROPRIETAS), and
why the length is > 0 when the data is spurious.

## Notes

(none)

## Original (Latin)

titulus: probatio_eventus_inspector: valor proprietatis 'filtrum_quaestio' octetos crudos imprimit (datum chordae pendens?)

corpus: Inventum 2026-09-02 quia effusum radicis UTF-8 invalidum erat (operarium umbrae pythonicae necavit). In acta cursus pleni, sectio probatio_eventus_inspector, eventus [1656] PONERE_PROPRIETAS 792e30d3-... (LibrariumStatus) filtrum_quaestio=( sequitur octetis \xa6\xd1o\x01 - non textus. _imprimere_chorda ipsa cauta est (%c per octetum usque ad mensuram, tectum L), ergo DATUM chordae valoris ipsum spurium est: datum pendens (memoria liberata aut numquam posita) in acta persistentiae aut in fixtura probationis. Probatio viridis manet quia nihil de valore asserit. Investigandum: unde valor 'filtrum_quaestio' in acta eventuum (persistentia_memoria.c:250 EVENTUS_PONERE_PROPRIETAS) veniat et cur mensura > 0 cum datum spurium.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the value is now copied from an interned string:
  lib/librarium_visus.c:2414 "Ponere filtrum - internare quaestio pro
  stabilitate memoriae" [intern the query for memory stability], and
  the save path copies at most 127 bytes into a NUL-terminated buffer
  (lib/librarium_visus.c:2612-2625). That looks like a fix for a
  dangling string, but the repository's history starts 2026-10-08, so
  when it came cannot be seen, and the test was not run.
  lib/persistentia_memoria.c ~250 only stores the pointer it is given.
suggest: keep until probatio_eventus_inspector is run once and its
  output checked for non-text bytes; close if clean
