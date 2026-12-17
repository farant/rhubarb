<!-- issue 00097 | source: tabularium 01KZ44SP3M9CGTDBVZJS1W087E | written 2026-12-15 -->
# genera_biblia has drifted: biblia_dr.c carries functions that the generator does not emit

slug: biblia-generator-missing-hand-added-functions
tabularium id: 01KZ44SP3M9CGTDBVZJS1W087E
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-03   last event: 2026-08-03
tags: fixa, gesta, lint
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
Found 2026-08-03 (the Linux pass, the cast-qual fix): regenerating
biblia_dr.c from reference/events.db would DELETE about 100 lines.
_character_minusculus + the b32 helper + the biblia_invenire_librum
family live in the artifact but are NOT emitted by
tools/genera_biblia.c (they were scraped in after generation, against
the rule 'generated sources are to be drawn, not scraped', 5b9d8d2).

The fix for this: port the missing functions into the generator
(printf-wrap them); then regeneration converges.

MEANWHILE: the qualifier-bridge fix (a union for the const cast, gcc
-Wcast-qual) was made in BOTH places: the generator emits it
(tools/genera_biblia.c region :492) AND the artifact was matched by
hand (the same line the new generator would emit), so future
divergence is reduced, not increased. Regeneration is SAFE only after
the functions are ported.

## Notes
(none)

## Original (Latin)
titulus:

    genera_biblia derivavit: biblia_dr.c functiones fert quas generator non emittit

corpus (exactly as stored):

Inventum 2026-08-03 (percursus Linux, emendatio cast-qual): regeneratio biblia_dr.c ex reference/events.db ~100 lineas DELERET - _character_minusculus + adiutor b32 + familia biblia_invenire_librum in artefacto vivunt sed in tools/genera_biblia.c NON emittuntur (radere post generationem factum est, contra legem 'fontes generata haurienda non radenda' 5b9d8d2). Emendator huius: functiones amissas in generatorem portare (printf-involvere), tunc regeneratio convergit. INTERIM: emendatio pontis qualificatoris (unio pro casto const, gcc -Wcast-qual) in AMBOBUS facta - generator emittit (tools/genera_biblia.c:492 regio) ET artefactum manu aequatum (linea eadem quam generator novus emitteret) - divergentia futura minuta, non aucta. Regeneratio TUTA solum post portationem functionum.

## Audit (2026-12-15)
verdict: superseded
evidence: Commit c5ffc64e9: the hand-added functions (accessors and biblia_invenire_librum) moved to the new lib/biblia.c; lib/biblia_dr.c is now labelled DATA ('olim a tools/genera_biblia productum; functiones: biblia.c') and its false 'Generated - DO NOT EDIT' header removed. The drift between generator and artifact is settled by no longer calling the file generated. (lib/biblia_dr.c still holds _character_minusculus at :123, which the generator does not emit.)
suggest: close
