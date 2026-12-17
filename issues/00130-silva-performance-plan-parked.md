<!-- issue 00130 | source: tabularium 01M0BG800ZKC2Z9ZDT4TA43V51 | written 2026-12-15 -->
# silva performance: the whole RP plan parked (four constants + harness + phase arenas + file parallelism)

slug: silva-performance-plan-parked
tabularium id: 01M0BG800ZKC2Z9ZDT4TA43V51
kind: parked work (parcum)
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-18   last event: 2026-08-18
tags: silva, perficiendum, piscina, xar, consilium
within: C89 development stack (region)
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

Two documents committed in project-specs: rhubarb-performance-sententiae.md (RP, addressable sententiae with grades [observed]/[theorem]/...) + silva-performance-handoff.md (exposition). Measured 2026-07-29 against 162b3a9 (Linux/gcc - sizeof under clang to be re-confirmed, RP 1.3).

Diagnosis: the parse path is ALLOCATOR-bound (RP 2.4) - 62,596 Xar [the house segmented array] for 16,390 tokens, the pool's torture hook (piscina.c:168), 950-1070x the source.

VERIFIED 2026-08-18: NOTHING from part II applied yet (the hook remains, LXIV segments, the title remains, summa_inutilis with no caller).

Normative order RP 25: harness (11) -> four constants (6-9, 1.73x + -57%) -> const-ification (13) -> phase arenas (12, after a proof of commit aliasing) -> file parallelism (20).

POST-ANALYSIS ADDENDUM: the radius now also touches the silicetum [the projects vendored through silex] (piscina/xar vendored by silex renovare) - gate = root suite + lab probare/fumus after an update.

INFORMATION CAUTION (Fran 2026-08-18): splits must never be deleted, only moved into a side table (the byte fidelity of files with line continuations depends on them); the silva GLR reset (RP 12) should become optional, not global.

## Notes

(none)

## Original (Latin)

### titulus

silva perficiendum: consilium RP integrum parcatum (quattuor constantes + harnesium + arenae phasium + parallelismus plagularum)

### corpus

Documenta duo in project-specs commissa: rhubarb-performance-sententiae.md (RP, sententiae addressabiles gradibus [observed]/[theorem]/...) + silva-performance-handoff.md (expositio). Mensurata 2026-07-29 contra 162b3a9 (Linux/gcc - sizeof in clang re-confirmanda, RP 1.3). Diagnosis: semita parsationis ALLOCATORE ligata (RP 2.4) - 62,596 Xar pro 16,390 lexematibus, uncus tortor piscinae (piscina.c:168), 950-1070x fons. VERIFICATUM 2026-08-18: NIHIL ex parte II adhuc applicatum (uncus manet, LXIV segmenta, titulus manet, summa_inutilis sine vocatore). Ordo normativus RP 25: harnesium (11) -> constantes quattuor (6-9, 1.73x + -57%) -> constans-ificatio (13) -> arenae phasium (12, post probationem aliasing commissionis) -> parallelismus plagularum (20). ADDENDUM POST-ANALYSIN: radius nunc silicetum quoque tangit (piscina/xar vendita per silex renovare) - porta = suite radicis + lab probare/fumus post renovationem. CAUTIO INFORMATIONIS (Fran 2026-08-18): scissurae numquam delenda, solum in tabulam lateralem (fidelitas octetorum plagularum cum continuationibus linearum ea pendet); reset silvae GLR (RP 12) optionale fiat, non globale.

## Audit (2026-12-15)

verdict: partly done (rests on details no longer true)
evidence: project-specs/rhubarb-performance-sententiae.md records the
  harness and the four constants as landed 2026-09-02: 10.6 (segment
  table sized at creation, first segment 4, debug name removed,
  ratchet deleted, header 576 -> 48 bytes), 10.7 (re-measured), 11.6
  (./silva/computus.sh, silva/instrumenta/silva_computus.c, which
  now calls piscina_summa_inutilis_allocatus at line 96). include/xar.h:36
  XAR_PRIMUS_SEGMENTUM IV. Const-ification (13) appears done for the
  main table: silva/fontes/silva_tabulae_c89.c:12210 "constans
  SilvaTabulaCocta SILVA_C89_TABULA" (other tables not checked).
  Phase arenas (12) and file parallelism (20): no "landed" mark in
  the document past part 11. So "NOTHING from part II applied yet"
  is no longer true.
suggest: rewrite (record part II and the harness as done 2026-09-02;
  what is left is phase arenas (12), the rest of 13 if any, and
  file parallelism (20), with Fran's caution about splits and the
  optional GLR reset)
