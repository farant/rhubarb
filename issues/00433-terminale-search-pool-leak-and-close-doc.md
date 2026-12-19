<!-- issue 00433 | source: tabularium 01M5AJV64Q53M6FEZ05N5R3ZEX | written 2026-12-15 -->
# terminale: one medium and one low-severity finding (library audit of 2026-10-18)

slug: terminale-search-pool-leak-and-close-doc
tabularium id: 01M5AJV64Q53M6FEZ05N5R3ZEX
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, terminale, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- tc->scrutinium [the terminal's search state], created with
  piscina_generare_dynamicum [make a dynamic pool] in
  applicationem_struere [build the application], is never destroyed.
  terminale_claudere [close the terminal] only calls
  aemulator_hospes_claudere [close the emulator host], and destroying
  the caller's piscina does [the text breaks off here in the original]
  (lib/terminale.c:1224: tc->scrutinium =
  piscina_generare_dynamicum("terminale_scrutinium", LXIV * MXXIV);
  the body of terminale_claudere in lib/terminale.c is only
  aemulator_hospes_claudere)

Low-severity findings (1):

- The header says terminale_applicatio_aedificare [build the terminal
  application] closes pt [the pseudo-terminal] when it returns FALSUM.
  In the code, the FALSUM returns after aemulator_hospes_creare (which
  then owns pt) do not call aemulator_hospes_claude[re; breaks off]
  (include/terminale.h:90-92 vs lib/terminale.c applicationem_struere:
  'redde FALSUM' [return false] after app->hospes is set, around lines
  1241-1259)

Probes [sondae]: build/sonda/terminale_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: terminale: 1 media, 1 humilia (audit 2026-10-18)

corpus:
MEDIA (1):
- tc->scrutinium, created with piscina_generare_dynamicum in applicationem_struere, is never destroyed. terminale_claudere only calls aemulator_hospes_claudere, and destroying the caller's piscina does  (lib/terminale.c:1224 (tc->scrutinium = piscina_generare_dynamicum("terminale_scrutinium", LXIV * MXXIV);) ; lib/terminale.c terminale_claudere body = only aemulator_hospes_claudere)

HUMILIA (1):
- The header says terminale_applicatio_aedificare closes pt when it returns FALSUM. In the code, the FALSUM returns after aemulator_hospes_creare (which then owns pt) do not call aemulator_hospes_claude (include/terminale.h:90-92 vs lib/terminale.c applicationem_struere (redde FALSUM after app->hospes is set, around lines 1241-1259))

Sondae: build/sonda/terminale_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid (first finding checked)
evidence: lib/terminale.c:1225 still creates tc->scrutinium with
  piscina_generare_dynamicum; terminale_claudere (lines 1442-1449)
  still only calls aemulator_hospes_claudere. The header/close-pt
  finding was not re-checked.
suggest: keep
