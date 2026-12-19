<!-- issue 00104 | source: tabularium 01KZEJABR059D7NKZPK6MWM78V | written 2026-12-15 -->
# Sigils (# and .) in .genera files too, so the dictionary adopts census's reference grammar

slug: genera-adopt-sigil-reference-grammar
tabularium id: 01KZEJABR059D7NKZPK6MWM78V
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-07   last event: 2026-08-07
tags: canon, natura, signa, referentia, futurum
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
Decision II of the canon-referentia species: sigils are for DOCUMENTS
ONLY for now (the dictionary carries corpus-unique names and the loader
checks them; there is no ambiguity there). Fran, however: "at some
point we might want to add this to genera as well" (2026-08-07). When
it is taken up: relatum ad="carl_linnaeus" becomes "#carl_linnaeus",
ad="apis" becomes ".apis", so there is ONE reference grammar across the
dictionary and census. Touches: lib/natura.c (the loader),
natura_examen, natura.canon, the 33 .genera files. The old citation
branch in lib/canon.c is already ready (bare = the key stays verbatim
until migration happens).

## Notes
(none)

## Original (Latin)
titulus:

    Signa (# / .) in .genera quoque - dictionarium grammaticam census adoptet

corpus (exactly as stored):

Decretum II speciei canon-referentia: signa DOCUMENTIS SOLIS nunc (dictionarium nomina corpus-unica fert et onerator ea examinat - ambiguitas nulla ibi). Fran tamen: "at some point we might want to add this to genera as well" (2026-08-07). Cum trahatur: relatum ad="carl_linnaeus" fit "#carl_linnaeus", ad="apis" fit ".apis" - grammatica referentiae UNA per dictionarium et censum. Tangit: lib/natura.c (onerator), natura_examen, natura.canon, plagulas .genera XXXIII. Ramus vetus citationis in lib/canon.c iam paratus est (nudum = clavis verbatim manet donec migratio fiat).

## Audit (2026-12-15)
verdict: still valid
evidence: No ad="#..." or ad=".…" references in any natura/*.genera file (all bare keys); the migration has not been made.
suggest: keep
