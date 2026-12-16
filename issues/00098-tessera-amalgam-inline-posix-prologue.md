<!-- issue 00098 | source: tabularium 01KZ4V074C736DCDGKA0Z0504V | written 2026-12-15 -->
# tessera amalgamator: inline the postulata_posix.h prologue instead of including it

slug: tessera-amalgam-inline-posix-prologue
tabularium id: 01KZ4V074C736DCDGKA0Z0504V
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-03   last event: 2026-08-03
tags: tessera, amalgama, posix
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
The tessera.c amalgam now carries #include "postulata_posix.h" at the
top (the fixer pass 8e8161b, through tessera_pons_posix.c; the
amalgamator lifted it). The single-file property is eroding: a user
exporting tessera.c + tessera.h must also carry postulata_posix.h, and
every compile step has started to need -Iinclude (the workshop
launchers were healed 2026-08-04). The prologue is two lines (guard +
#define _DEFAULT_SOURCE 1); the amalgamator can inline it just as it
lifts the POSIX headers, and the amalgam becomes truly
self-contained again. The same holds for future amalgams that use
POSIX.

## Notes
(none)

## Original (Latin)
titulus:

    amalgamator tesserae: prologum postulata_posix.h INLINEARE, non includere

corpus (exactly as stored):

Amalgama tessera.c nunc #include "postulata_posix.h" in vertice fert (percursus emendatoris 8e8161b per tessera_pons_posix.c, amalgamator sublevavit). Proprietas plagulae-unius eroditur: usor exportans tessera.c+tessera.h etiam postulata_posix.h portare debet, et omnis gradus compilationis -Iinclude poscere coepit (launcheres officinae 2026-08-04 sanati). Prologus duarum linearum est (custos + #define _DEFAULT_SOURCE 1) — amalgamator eum inlineare potest sicut capita POSIX sublevat, et amalgama vere sui-contentum redit. Idem valet pro amalgamatis futuris quae POSIX utuntur.

## Audit (2026-12-15)
verdict: already done
evidence: tessera/amalgama/tessera.c defines _DEFAULT_SOURCE 1 at its top (:15, 'ex postulata_posix.h verbatim') and inlines the header at :4717 ('ex include/postulata_posix.h'); there is no #include "postulata_posix.h" in the amalgam. silva/amalgama/silva.c does the same (:12, :8146).
suggest: close
