<!-- issue 00186 | source: tabularium 01M2RHWGFW9TEDZPWTMPET9WBA | written 2026-12-15 -->
# utf8: string-aware wrappers (count, slice by character index, validation) over utf8.h

slug: utf8-string-aware-wrappers
tabularium id: 01M2RHWGFW9TEDZPWTMPET9WBA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: utf8, chorda, bibliotheca, refactio
within: none
blocked by / blocks / follows / relates to:
  related (cognatum; this ticket is side b): "utf8_latitudo: width table
    in the schema (EastAsianWidth + combining marks) - tessera 'width 1
    presumed'" (impletum, fulfilled)

## Description
STEP (b) of the three steps Fran asked about on 2026-09-17 ('is UTF-8
support better as a matter of chorda [string] wrappers?'). This step
REALLY is wrappers - mechanical work, cost perhaps an afternoon.

WHAT ALREADY EXISTS: include/utf8.h COMPLETELY covers the level of bytes
to codepoints - utf8_decodere, utf8_codere, utf8_longitudo_byte,
utf8_est_continuatio, utf8_numerare_runas, utf8_proxima_runa,
utf8_prior_runa. Eleven callers (tessera, saltuarius, paginarium,
sententia_fissio, fenestra_textus among them), with its own test
probationes/probatio_utf8.c.

WHAT IS MISSING: nothing takes a chorda itself. A chorda carries a size
and data but is NOT null-terminated, so every caller AGAIN writes index
arithmetic over data/size.

MEASURED COST of this absence: lib/excerptum.c (written by me on
2026-09-17, commit a789a5aa) carried ITS OWN continuation mask
('_continuatio') while utf8_est_continuatio already existed - a
duplication within three hours, corrected in 45e0eb3b. Proximate cause:
excerptum operates over character*/i32, not over a chorda, so the
string-aware library did not come to mind.

PROPOSED (names open to dispute):
  chorda_utf8_numerus(chorda)            -> runes
  chorda_utf8_sectio(chorda, ab, ad)     -> chorda (CHARACTER INDICES)
  chorda_utf8_validare(chorda)           -> b32 + position of the first
                                            fault
  chorda_utf8_index_octeti(chorda, n)    -> byte offset of the n-th rune

A design question BEFORE the work: where should they live? chorda.h is
already large, and utf8.h deliberately says 'no dependency except
latina.h'. Perhaps a third header (chorda_utf8.h) that includes both, so
that utf8.h does not pull in chorda nor chorda.h utf8.

LINK: step (c) [[utf8-latitudo]] carries a larger cost and is NOT a
wrapper. This step can be done before that one but need not be.

## Notes
(none)

## Original (Latin)
titulus: utf8: involucra chordae conscia (numerus, sectio per indicem characterum, validatio) super utf8.h

corpus:
```
GRADUS (b) trium graduum quos Fran 2026-09-17 quaesivit ('estne
sustentatio UTF-8 melior res involucrorum chordae?'). Hic gradus
REVERA involucra est - opus mechanicum, pretium fortasse meridies.

QUOD IAM EST: include/utf8.h gradum octetorum ad codepoints COMPLETE
tegit - utf8_decodere, utf8_codere, utf8_longitudo_byte,
utf8_est_continuatio, utf8_numerare_runas, utf8_proxima_runa,
utf8_prior_runa. Undecim vocatores (tessera, saltuarius, paginarium,
sententia_fissio, fenestra_textus inter eos), probatio propria
probationes/probatio_utf8.c.

QUOD DEEST: nihil chordam ipsam accipit. Chorda mensuram et datum
fert sed NON terminatur nullo, ergo quisque vocator arithmeticam
indicum super datum/mensura ITERUM scribit.

PRETIUM MENSURATUM huius absentiae: lib/excerptum.c (a me scriptum
2026-09-17, commissio a789a5aa) larvam continuationis SUAM
('_continuatio') portavit dum utf8_est_continuatio iam esset -
duplicatio intra horas tres, correcta in 45e0eb3b. Causa proxima:
excerptum super character*/i32 operatur, non super chordam, ergo
bibliotheca chordae-conscia in mentem non venit.

PROPONENDA (nomina disputanda):
  chorda_utf8_numerus(chorda)            -> runae
  chorda_utf8_sectio(chorda, ab, ad)     -> chorda (INDICES CHARACTERUM)
  chorda_utf8_validare(chorda)           -> b32 + sedes primi vitii
  chorda_utf8_index_octeti(chorda, n)    -> offset octeti runae n-ae

Quaestio consilii ANTE opus: ubi habitent? chorda.h iam magna est et
utf8.h consulto 'nulla dependentia praeter latina.h' dicit. Fortasse
caput tertium (chorda_utf8.h) quod ambo includit, ne utf8.h chordam
trahat nec chorda.h utf8.

NEXUS: gradus (c) [[utf8-latitudo]] pretium maius fert et NON
involucrum est. Hic gradus ante illum fieri potest sed non debet.
```

## Audit (2026-12-15)
verdict: still valid
evidence: no include/chorda_utf8.h; neither include/utf8.h mentions
  chorda nor include/chorda.h mentions utf8; no `chorda_utf8_*` symbol
  anywhere in include/. The step (c) sibling was fulfilled as the runae
  library (include/runae.h: runae_latitudo, runae_latitudo_textus,
  runae_columnam_quaerere ...), which works over bytes, not chorda, so
  it does not cover this ticket.
suggest: keep (perhaps reconsider placing the wrappers beside runae
  rather than a new chorda_utf8.h)
