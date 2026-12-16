<!-- issue 00377 | source: tabularium 01M5AJA6MD7XNGS6X05NK7J0ZX | written 2026-12-15 -->
# Audit 2026-10-18: UB in library code found by sanitizers in the suites (insula.c:552, diurna.c:228, nuntium.c:762) and UB in the probatio_tempus suite; slow suites to be re-run under sanitizers

slug: sanitizer-sweep-ub-insula-diurna-nuntium
tabularium id: 01M5AJA6MD7XNGS6X05NK7J0ZX
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, sanitatores, ub, insula, nuntium
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
From the sanitizer sweep (./tools/tegmen_probationum.sh -sanitare
-omnes [the test-coverage script, with sanitizers, all suites],
2026-10-18):
- lib/insula.c:552: a zero offset applied to a NIHIL [NULL] pointer
  (UB) - through four suites (insula, organum_montatio, terminale,
  vicus).
- lib/diurna.c:228: the same pattern.
- lib/nuntium.c:762: left shift of a negative value (UB).
- probationes/probatio_tempus.c 180-276: negative f32 converted to
  unsigned (UB in the suite itself, not the library).
- Suites that hit the 300 s limit under sanitizers (the machine was
  loaded): cellae, delineare, dithering, elementa, pagina - re-run with
  -mora 1500 [timeout] (results in the report).
- capsula_caudae, imago: these suites need files/arguments that the
  sweep does not give (not found).
Note: the 21 'teardown suites' once reported were really 11
(probationes/), all fixed by the credo v2 migration; 10 were silva
[the code-forest index] false positives.

## Notes
(none)

## Original (Latin)
titulus: audit 2026-10-18: UB in codice bibliothecarum per sanitatores in suitis (insula.c:552, diurna.c:228, nuntium.c:762) et UB in suita probatio_tempus; suitae lentae sub sanitatoribus iterum currendae

corpus: Ex verritione sanitatorum (./tools/tegmen_probationum.sh -sanitare -omnes, 2026-10-18):
- lib/insula.c:552: offset nullus ad monstratorem NIHIL applicatus (UB) - per IV suitas (insula, organum_montatio, terminale, vicus).
- lib/diurna.c:228: idem exemplar.
- lib/nuntium.c:762: left shift valoris negativi (UB).
- probationes/probatio_tempus.c 180-276: f32 negativa in unsigned convertuntur (UB in suita ipsa, non bibliotheca).
- Suitae quae sub sanitatoribus terminum CCC s tetigerunt (machina onerata): cellae, delineare, dithering, elementa, pagina - iterum curruntur cum -mora MD (eventus in relatione).
- capsula_caudae, imago: suitae fasciculos/argumenta egent quae verritio non dat (non inventa).
Nota: XXI 'suitae teardown' olim nuntiatae revera XI erant (probationes/), omnes per migrationem credo v2 emendatae; X silva falsae positivae fuerunt.

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e, read only, nothing re-run. insula.c
  inter_systemata (lib/insula.c:532-556): the loop runs i <= mensura,
  so an empty {0,NIHIL} systemata still reaches 'systemata.datum +
  initium' (line 552). diurna.c (lib/diurna.c:217-229): the same
  pattern on textus from filum_legere_totum (line 228). nuntium.c
  nuntium_zigzag_encode (now ~line 760) still does 'valor << I' on a
  signed s64. probationes/probatio_tempus.c still casts f32 results
  to (i32) at 155-236 (i32 is unsigned in this house). Whether the
  slow suites were since re-run under sanitizers: cannot tell from
  the tree.
suggest: keep; rewrite line numbers (nuntium 762 -> ~760)
