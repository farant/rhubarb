<!-- issue 00588 | source: tabularium 01M6V5H5V1EGK1V37TP5M6BFN1 | written 2026-12-15 -->
# psalmodia: psalms sung to the psalm tones - a table of tones, syllabae_latinae, and a fitter (tone + pointed text -> gabc)

slug: psalm-tones-fitter-to-gabc
tabularium id: 01M6V5H5V1EGK1V37TP5M6BFN1
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-07   last event: 2026-11-07
tags: sonus, gabc, psalmodia, officium
within: -
blocked by / blocks / follows / relates to: contains (intra, this
  ticket is the parent):
  - notes (no status): "source of the tones = Antiphonale 1912
    (archive.org antiphonale00anonuoft, leaves 1026-1048)"; "one
    accent rule from the examples of AR 1912 (tone I) - forms A-D are
    outcomes, not data"; "the table of tones fully transcribed (AR
    1912, tones I-VIII, peregrinus, in directum; 246 examples) -
    4628f9ec2"
  - tasks, all perfectum (done): psalmodia-1 R1 "header
    psalmodia_tabula.h"; R2 "reading and canonical form"; R3 "table
    tests (gabc, letter, twice)"; R4 "finding signs and variants";
    psalmodia-2 T1 "header syllabae_latinae.h"; T2 "syllable division
    and accent"; T3 "header psalmodia.h"; T4 "reading a psalm's
    text"; T5 "fitter against the book's 246 examples"; T6 "writing
    gabc and return"; T7 "embedded table and -psalmus listening"; T8
    "gate psalmodia-oraculum"; psalterium T1 "header gabc_visus.h
    (STOP Fran)"; T2 "gabc_visus extracted; antiphonale file wrapper";
    T3 "headers psalterium.h, psalterium_infixum.h, organum (STOP
    Fran)"; T4 "embedded psalter; fitting with the Gloria"; T5 "pure
    helpers and index view"; T6 "psalm view"; T7 "$psalterium in
    vicus; smoke test"
  - questions, clausum (closed): "psalmodia gabc: verse 1 numbered
    but initial-style not written - '1' becomes the initial letter";
    "psalmodia: Isaac (Ps 104:9, in the mediation) - abrupt Hebrew
    word or ordinary Í-sa-ac?"
  - wishes (status none): "syllabae_latinae: consonantal i in texts
    written with 'i' for 'j'"; "syllabae_latinae: vowels in hiatus in
    Greek names and words"
  - decision (decretum): "psalmodia: Office = Breviarium Romanum
    1962 (Gallican psalter); text from Divinum Officium (MIT)"
  - wanted, apertum (open): "psalmodia: an oracle for the fitter from
    Divinum Officium Latin-gabc (psalms already in gabc in every
    tone, MIT)"
other fields: signed Opus 5.5

## Description

Spec project-specs/psalmodia-spec.md (4236b7a6a, sexta [sixth
worktree], 2026-11-07). First step with Fran's consent: the table of
tones; the form (P2) is to be shown to Fran BEFORE transcription.
Tests from the GregoBase corpus in build/: 610 antiphons with the
differentia and EUOUAE written; 35 psalms + 11 canticles written.
Open questions (spec VI): which Office (1962 or the Liturgia
Horarum), the book to transcribe from, the speed of recitation. A
first step toward the Divine Office (gabc-spec VIII).

## Notes
(none)

## Original (Latin)
titulus: psalmodia: psalmi in tonis psalmorum - tabula tonorum, syllabae_latinae, aptator (tonus + textus punctatus -> gabc)

corpus:
Spec project-specs/psalmodia-spec.md (4236b7a6a, sexta, 2026-11-07). Gradus primus Frano consentiente: tabula tonorum; forma (P2) Frano ostendenda ANTE transcriptionem. Probationes ex corpore GregoBase in build/: 610 antiphonae cum differentia et EUOUAE scripta; 35 psalmi + 11 cantica scripta. Quaestiones apertae (spec VI): quod Officium (1962 aut Liturgia Horarum), liber transcriptionis, celeritas recitationis. Primus gradus versus Officium divinum (gabc-spec VIII).

## Audit (2026-12-15)
verdict: partly done
evidence: all nineteen child tasks are perfectum; lib/psalmodia.c,
  psalmodia_tabula.c, syllabae_latinae.c, psalterium.c,
  psalterium_infixum.c and gabc_visus.c exist; musica/psalmi/ holds
  151 psalm texts from Divinum Officium. Recorded decision
  01M7BHHT1PHJTTDVQX1X5V70Y9 (2026-11-13) answers the spec's first
  open question: Office = Breviarium Romanum 1962 (Gallican psalter),
  text from Divinum Officium. Still open beneath it: the Divinum
  Officium oracle wish and the two syllabae_latinae wishes.
suggest: rewrite - mark the first and second stages done; keep only
  as parent of the three open children, or close and re-parent them.
