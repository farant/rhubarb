<!-- issue 00557 | source: tabularium 01M64ZQXB33ZP1TWMQTN5H33VK | written 2026-12-15 -->
# communio: sync the pictures drawn in vicus (paginae-proba.volumen) to the phones

slug: sync-vicus-pictures-to-phones
tabularium id: 01M64ZQXB33ZP1TWMQTN5H33VK
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-29   last event: 2026-10-29
tags: communio, pictor, vicus, phase-5-sequel

## Description
Fran asked (2026-10-29) whether pictures drawn in vicus's pictor pane
(~/.rhubarb/paginae-proba.volumen) will sync to the phones after phase
5. They won't: only apps/pictor/pictor.c (pictor.volumen) opens
communio (the sync client), and the unit of sync is the whole volume
(spec D2/D2b), so paginae-proba (about 30k acts: day books, etc.) must
not be synced as it is. Options when it matters: (1) a one-time copy
of its pictures into pictor.volumen (origo, the origin, recorded, like
Edit a copy); (2) vicus gets a client with a pictures-only act filter,
a spec change, so its own small phase. Fran: "we don't have to worry
about that for now". Not part of plan-5.

## Notes
(none)

## Original (Latin)
titulus: communio: picturae vicus (paginae-proba.volumen) ad telephona

corpus: Fran asked (2026-10-29) whether pictures drawn in vicus's pictor pane (~/.rhubarb/paginae-proba.volumen) will sync to the phones after phase 5. They won't: only apps/pictor/pictor.c (pictor.volumen) opens communio, and the unit of sync is the whole volume (spec D2/D2b), so paginae-proba (~30k acts: day books, etc.) must not be synced as-is. Options when it matters: (1) one-time copy of its pictures into pictor.volumen (origo recorded, like Edit a copy); (2) vicus gets a client with a pictures-only act filter, a spec change, so its own small phase. Fran: "we don't have to worry about that for now". Not part of plan-5.

## Audit (2026-12-15)
verdict: still valid
evidence: no lib/vicus*.c file calls communio_; apps/pictor/pictor.c
  is still the only sync client. Fran deferred it ("we don't have to
  worry about that for now").
suggest: keep (deferred)
