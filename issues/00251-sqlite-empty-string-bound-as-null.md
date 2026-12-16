<!-- issue 00251 | source: tabularium 01M3WSVXF827MNJZ0Q9M43BVN7 | written 2026-12-15 -->
# scrinium_ligare_textum: an empty string (data pointer NIHIL) is bound as SQL NULL, not ''

slug: sqlite-empty-string-bound-as-null
tabularium id: 01M3WSVXF827MNJZ0Q9M43BVN7
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-01   last event: 2026-10-01
tags: scrinium, sqlite, post-1b
other fields: natura = consilium (a design decision)
within: "Fabrica: the annotation should DECLARE the artifact + recipe,
  not the output path (silent staleness measured twice)" (01KZYN4VPZ,
  parked work, parcatum = parked)
blocked by / blocks / follows / relates to: (none)

## Description
Found in fabrica 1b T7 (2026-10-01): sqlite3_bind_text with a NIHIL
[null] data pointer binds NULL - the empty cause of a heal broke with
'NOT NULL constraint failed'; worked around in tools/fabrica.c with a
local remedy (TEXTUS_VACUUS [empty text]). Question for Fran: should
`scrinium_ligare_textum` [scrinium = the sqlite wrapper; bind text]
ALWAYS bind an empty string as '' (NULL only through
`scrinium_ligare_nihil` [bind null])? Changing lib/scrinium.c touches
every consumer (tabularium, forum...) - hence not in 1b. Risk today:
any caller writing an empty string silently writes NULL.

## Notes
(none)

## Original (Latin)
titulus: scrinium_ligare_textum: chorda vacua (datum NIHIL) ligatur ut SQL NULL, non ''

corpus: Inventum fabrica 1b T7 (2026-10-01): sqlite3_bind_text cum datum NIHIL NULL ligat - causa vacua sanati 'NOT NULL constraint failed' frangebat; in tools/fabrica.c locali remedio (TEXTUS_VACUUS) circumventum. Quaestio Frano: debetne scrinium_ligare_textum chordam vacuam SEMPER ut '' ligare (NULL per scrinium_ligare_nihil solum)? Mutatio lib/scrinium.c omnes consumptores (tabularium, forum...) tangit - ideo non in 1b. Periculum hodie: quivis vocator chordam vacuam scribens NULL tacite scribit.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/scrinium.c:466-476 scrinium_ligare_textum still passes textus.datum straight to sqlite3_bind_text; the workaround TEXTUS_VACUUS now lives in tools/fabrica_memoria.c:569 (not tools/fabrica.c).
suggest: keep (Fran to decide); rewrite the file name of the workaround
