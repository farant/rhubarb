<!-- issue 00379 | source: tabularium 01M5AJAD8GCNDHPNG7JKH7AV14 | written 2026-12-15 -->
# Applications: a method for memory leaks - arena lifetime mismatch, a shared memory channel, and a soak test as a gate for application units; vicus as the first case

slug: app-memory-leak-method-soak-test
tabularium id: 01M5AJAD8GCNDHPNG7JKH7AV14
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: applicationes, memoria, effluxus, unitates, vicus
within: none
blocked by / blocks / follows / relates to: follows (sequitur) "credo:
  memory per section - a registry of live arenas in piscina + a process
  footprint (memoria_processus), peak per section in SECTIO, a guard
  CREDO_MEMORIA_MB that names the section" (wanted; impletum,
  fulfilled)
signature: Opus 5.5

## Description
Fran, 2026-10-19: the library/application distinction helps -
applications run for a long time, and that is where leaks are serious.
A leak in a house of arenas = a LIFETIME MISMATCH: per-frame/per-event
work allocates from the application-lifetime arena, which grows without
end (vicus [the terminal app] at 4 GB observed 2026-10-19; candidate:
the vicus_applicatio responsum_disponere loop, parked ticket ...JEPW).

I. Observable arenas (shared with the credo memory wish): a registry of
live arenas + a footprint.

II. A memory channel in the shared application loop (fenestra/insula
[window/island layers]), not per app: RHUBARB_MEMORIA=path:interval
appends a TSV of arenas; a key/signal takes a snapshot; the difference
between snapshots names the growing arena.

III. Soak test: the app with no window (-fumus/-imago [smoke/image
modes]) runs N identical cycles (open/close a document, events,
frames); after warm-up the slope per arena is ~0 or named ('arena X
grows Y MB per cycle'); macOS 'leaks' at the end for malloc/ObjC
outside the arenas (the .m layer).

IV. Unit policy (U5 c): an application unit declares its cycle in
unitas.stml; the application kind owes the soak gate (at the merge
step or nightly), a library never; the timer keeps the slopes.

V. Doctrine: arena lifetime levels (application, document, view,
frame/event); later a silva [code index] lint: a function reachable
from a frame/event call that allocates from the application-state
arena.

A short 'memoria' specification (together with the credo memory wish)
before code.

## Notes
(none)

## Original (Latin)
titulus: applicationes: methodus effluxuum memoriae - discordia vitae arenarum, canalis memoriae communis, probatio diuturna (soak) ut porta unitatum applicatio; vicus casus primus

corpus: Franus 2026-10-19: distinctio bibliotheca/applicatio adiuvat - applicationes diu currunt, ibi effluxus graves sunt. Effluxus in domo arenarum = DISCORDIA VITAE: opus per quadrum/eventum ex arena vitae applicationis allocat, quae sine fine crescit (vicus IV G observatus 2026-10-19; candidatus vicus_applicatio responsum_disponere cyclus, parcum ...JEPW).
I. Arenae observabiles (communis cum desiderato credo memoriae): registrum vivarum + vestigium.
II. Canalis memoriae in cyclo applicationum communi (fenestra/insula), non per app: RHUBARB_MEMORIA=via:intervallum appendit TSV arenarum; clavis/signum photographiam dat; differentia photographiarum arenam crescentem nominat.
III. Probatio diuturna: app sine fenestra (-fumus/-imago) N cyclos identicos (documentum aperire/claudere, eventa, quadra); post calefactionem acclivitas per arenam ~ 0 aut nominata ('arena X crescit Y MB per cyclum'); 'leaks' macOS ad finem pro malloc/ObjC extra arenas (stratum .m).
IV. Politica unitatum (U5 c): unitas applicatio cyclum suum in unitas.stml declarat; genus applicatio portam diuturnam debet (gradus fusio aut nocturnus), bibliotheca numquam; mensor acclivitates servat.
V. Doctrina: gradus vitae arenarum (applicatio, documentum, visus, quadrum/eventum); postea lint silvae: functio a vocatione quadri/eventus attingibilis quae ex arena status applicationis allocat.
Specificatio brevis 'memoria' (cum desiderato credo memoriae) ante codicem.

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. The prerequisite it follows exists:
  project-specs/credo-memoria-spec.md and include/memoria_processus.h
  (process footprint). Not found: any RHUBARB_MEMORIA channel (grep
  of lib/, include/, tools/ empty), any soak-test runner or soak gate
  (grep for soak in lib/, tools/, include/ empty), or a separate
  application 'memoria' specification under project-specs/. Unit
  cycle declarations in unitas.stml not checked.
suggest: keep
