<!-- issue 00217 | source: tabularium 01M36508ST90BQ36M4E1X2NGCM | written 2026-12-15 -->
# json: every parsed (and looked-up) key is interned in the global table forever - do long-lived residents grow without bound?

slug: json-keys-interned-globally-forever
tabularium id: 01M36508ST90BQ36M4E1X2NGCM
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: json, internamentum, memoria, residens
within: Rhubarb libraries (region)
blocked by / blocks / follows / relates to: none

## Description
Found 2026-09-22 closing the json audit (park 01M35TSSMM). json interns
EVERY parsed object key into internamentum_globale() [the global
string-interning table] (a process-lifetime table, never freed), and
json_objectum_capere / capere_chorda [the object lookup functions]
intern the LOOKUP key too - even when it is absent. Residents
(tabularium, forum, legatus) live for weeks; keys are mostly fixed
schema names so growth is bounded in practice, but a client sending
objects with many unique keys (an arbitrary 'datum' JSON, generated
keys) grows memory without limit, and every distinct miss-lookup adds
an entry.

Two halves:
(1) LOOKUP - easy: find the canonical pointer without inserting
(tabula_dispersa_invenire [hash-table find] directly / a non-inserting
internamentum_quaerere); absent key = NIHIL [null], no growth.
(2) PARSE - design: keys must be interned for pointer comparison;
options = a per-document intern table living in the caller's piscina
[memory arena] (keys die with the document; cross-document pointer
equality lost - does any consumer compare JsonPar.clavis across
documents?), or keep it global and accept bounded-by-vocabulary
growth.

Needs measuring: the current global table size in a long-lived
resident.

Nature: consilium [a design decision].

## Notes
(none)

## Original (Latin)
titulus: json: omnis clavis parsata (et quaesita) in internamentum GLOBALE in aeternum - residentes diuturni sine limite crescunt?

corpus: Found 2026-09-22 closing the json audit (park 01M35TSSMM). json interns EVERY parsed object key into internamentum_globale() (a process-lifetime table, never freed), and json_objectum_capere / capere_chorda intern the LOOKUP key too - even when it is absent. Residents (tabularium, forum, legatus) live for weeks; keys are mostly fixed schema names so growth is bounded in practice, but a client sending objects with many unique keys (an arbitrary 'datum' JSON, generated keys) grows memory without limit, and every distinct miss-lookup adds an entry. Two halves: (1) LOOKUP - easy: find the canonical pointer without inserting (tabula_dispersa_invenire directly / a non-inserting internamentum_quaerere); absent key = NIHIL, no growth. (2) PARSE - design: keys must be interned for pointer comparison; options = per-document intern table living in the caller's piscina (keys die with the document; cross-document pointer equality lost - does any consumer compare JsonPar.clavis across documents?), or keep global and accept bounded-by-vocabulary growth. Needs measuring: current global table size in a long-lived resident.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/json.c:69-97 (_clavem_internare / _literis) still calls
  chorda_internare into internamentum_globale(); the lookup functions
  still intern the key they look for (lib/json.c:1546 in
  json_objectum_capere, :1583 in json_objectum_capere_chorda, also
  :1936 and :1987). No non-inserting lookup was found.
suggest: keep (the lookup half is a small fix; the parse half needs
  Fran's design choice)
