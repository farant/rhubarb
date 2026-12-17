<!-- issue 00607 | source: tabularium 01M7DG3Z2RZ5HBMN3X1PHADKCF | written 2026-12-15 -->
# Native back end: what remains after M5 (address folding, adrp, mutual recursion, 8/16-bit arithmetic, float remainder and float branch)

slug: native-backend-remaining-gaps-after-m5
tabularium id: 01M7DG3Z2RZ5HBMN3X1PHADKCF
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: officina, dorsum, m5b
within: compiler (a regio, i.e. an area of the codebase)
blocked by / blocks / follows / relates to: none

## Description
Limits of the back end (dorsum) after M5 T10, all refused by name or
not optimised:
(1) addresses are loaded as constants, without adrp and without
folding base+offset into the addressing mode (loads and stores always
go through a computed register);
(2) mutual recursion is refused (a function called while still being
compiled);
(3) arithmetic on 8- and 16-bit types is refused;
(4) floating-point remainder and branching on a float register are
refused;
(5) float aggregates passed to builtins through the bridge are not
tested.
Measurement at T10 (M2, interpreter built at -O0): native is 25x-55x
faster than interpreted even without these - measure before
optimising (officina/mensura_nativa.sh).

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: dorsum nativum: reliqua post M5 (plicatio inscriptionum, adrp, recursio mutua, arithmetica VIII/XVI bitorum, residuum et ramus fluitans)

corpus: Limites dorsi post M5 T10, omnes nominatim recusati aut non optimizati: (1) inscriptiones ut constantes onerantur, sine adrp et sine plicatione basis+offset in modum inscriptionis (legere/scribere semper per registrum computatum); (2) recursio mutua recusata (functio in opere vocata); (3) arithmetica typorum VIII et XVI bitorum recusata; (4) residuum fluitantium et ramus in registro fluitante recusati; (5) aggregata fluitantia ad aedificata per pontem non probata. Mensura T10 (M2, -O0 interpretis): nativa 25x-55x velocior interpretata sine his - metire ante optimizationem (officina/mensura_nativa.sh).

## Audit (2026-12-15)
verdict: partly done
evidence: DONE (2): mutual recursion - M5b II.8 "recursion groups"
  (officina/phase-log.md:7051-7106; "recursio mutua" 1,080 -> 0 in
  the census). DONE (3): 8- and 16-bit arithmetic - M5b II.7
  (phase-log.md:6915-6958; _angustam_emittere in
  officina/fontes/officina_dorsum.c; comment at line 1071 "integra
  angusta (VIII, XVI) per _angustam_emittere"). STILL OPEN (1): no
  "adrp" anywhere in officina_dorsum.c. STILL OPEN (4, remainder):
  MEDULLA_OP_RESIDUUM is not in the float-accepting case list
  (officina_dorsum.c:1060-1077) and falls to the default at 1158-1163,
  which refuses non-integer types. (4, float branch) and (5) not
  checked.
suggest: rewrite - strike (2) and (3) as done in II.7/II.8; keep (1),
  (4), (5)
