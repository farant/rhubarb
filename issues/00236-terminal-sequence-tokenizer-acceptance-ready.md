<!-- issue 00236 | source: tabularium 01M3MJ8S3C44P3T4QEAETVVE4Q | written 2026-12-15 -->
# Terminal sequence tokenizer (terminal-planning module 002, Williams automaton): acceptance is ready - 27 owed vectors (108 forms)

slug: terminal-sequence-tokenizer-acceptance-ready
tabularium id: 01M3MJ8S3C44P3T4QEAETVVE4Q
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-28   last event: 2026-09-28
tags: tessera, lexemator, 002, vectores
within: tessera - terminal library (region)
anchored to: tessera/probationes/vectores_initus.h,
  tessera/fontes/tessera_eventum.c
blocked by / blocks / follows / relates to: born of (natum-de): note
  "tessera input vectors COMPLETE (2026-09-28): 238 vectors from
  OpenTUI, input suite 68 -> 1338 assertions, nine reader defects found
  and fixed, 108 forms to the tokenizer" (note, no status)

## Description
[lexemator = tokenizer; tessera = the terminal library; vectores =
test vectors.]

Extraction of the terminal stream grammar out of tessera_eventum.c into
a library of its own (a DEC/Williams state automaton, both directions:
terminal input, and output for a future emulator). The acceptance is
already written and named: 27 owed vectors = 108 forms (whole /
two-part / single / sequential), five causes:
- CAUSA_H2 (8 vectors): OSC/DCS/APC (ESC ] / P / _) not understood -
  alt+X + payload as phantom keys.
- CAUSA_H7 (11): a partial sequence after a delay is returned as escape
  + phantoms; decided: discarded, ESC O/[ = alt.
- CAUSA_H8 (3): mouse split across a delay; decided: kept + the
  continuation recovered.
- CAUSA_ALIENA (3): Linux console [[A, putty [[5~, rxvt $ - phantom
  tail; decided: silently.
- CAUSA_FUGAE_PRAEFIXUM (2): ESC ESC [ A; decided: key + ALT.
The mechanism 'debitum solutum - promove' [debt paid - promote] forces
promotion when the tokenizer resolves them. Also: the suite
probatio_tessera_eventum (68) and all VALET [valid] vectors (1162
assertions) must pass WITHOUT CHANGE - the test that the extraction
kept the meaning. Decisions: the decision of the same day (tessera
region). Plan: terminal-planning/modules/002-sequence-tokenizer.md
(interview before code; Fran's names).

Signed: Opus 5.5.

## Notes
- 2026-09-28: tessera 1.2: the GLUTINA [paste] table (19 vectors, VALET)
  and probatio_tessera_glutinum are added to the tokenizer's
  ACCEPTANCE - the tokenizer must preserve bracketed paste (CSI 200~
  ... 201~, the end across reads, 3 s silence); drag (bit 32) and modes
  ?1002/?2004 too. The debts remain 108 forms.

## Original (Latin)
titulus: lexemator seriei terminalis (terminal-planning modules/002, automaton Williams) - ACCEPTATIO parata: XXVII vectores debiti (CVIII formae) in tessera/probationes/vectores_initus.h

corpus: Extractio grammaticae fluminis terminalis ex tessera_eventum.c in bibliothecam propriam (automaton status DEC/Williams, ambas directiones: initus tesserae, effusio pro emulatore futuro). Acceptatio iam scripta et nominata: 27 vectores debiti = 108 formae (integra/bipartita/singula/sequens), causae quinque:
- CAUSA_H2 (8 vect.): OSC/DCS/APC (ESC ] / P / _) non comprehensa - alt+X + onus ut claves phantasma.
- CAUSA_H7 (11): series partialis post moram ut fuga + phantasmata redditur; decisum: abicitur, ESC O/[ = alt.
- CAUSA_H8 (3): mus trans moram scissus; decisum: servatur + continuatio recuperatur.
- CAUSA_ALIENA (3): Linux console [[A, putty [[5~, rxvt $ - cauda phantasma; decisum: tacite.
- CAUSA_FUGAE_PRAEFIXUM (2): ESC ESC [ A; decisum: clavis + ALTERUM.
Mechanismus 'debitum solutum - promove' promotionem cogit cum lexemator ea solvit. Plus: suita probatio_tessera_eventum (68) et omnes vectores VALET (1162 assertiones) SINE MUTATIONE transire debent - probatio extractionem sensum servasse. Decisa: decretum eiusdem diei (regio tessera). Consilium: terminal-planning/modules/002-sequence-tokenizer.md (interview ante codicem; nomina Frani).

## Audit (2026-12-15)
verdict: already done
evidence: tessera/probationes/vectores_initus.h:67-70 now says no
  CAUSA_* debts remain - 'debita XXVII (CVIII formae) a lexematore
  series_terminalis soluta et promota (eventus B1b, 2026-10-02; vide
  lib/eventus.phase-log.md)'. The tokenizer exists as
  lib/series_terminalis.c, behind include/rivus_terminalis.h, and the
  tessera reader uses it (tessera/fontes/tessera_eventum.h:141).
suggest: close
