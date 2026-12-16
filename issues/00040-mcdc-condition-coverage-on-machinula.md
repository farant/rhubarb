<!-- issue 00040 | source: tabularium 01KXR08648J8ZZ0C8H8DN5JH8V | written 2026-12-15 -->
# MC/DC: measuring condition coverage on the machinula (DO-178B horizon)

slug: mcdc-condition-coverage-on-machinula
tabularium id: 01KXR08648J8ZZ0C8H8DN5JH8V
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: officina, machinula, silva, visio, probationes
within: debugger (a region)

## Description
A long-term vision (conversation 2026-07-17, after the VANA harvest):
the SQLite/TH3 standard = 100% MC/DC [modified condition/decision
coverage] (DO-178B level A) — every condition in every decision must
be shown to change the outcome INDEPENDENTLY.

OUR POSITION IS UNUSUALLY GOOD: (1) short-circuit lowering ALREADY
spells && || out into basic blocks — the conditions in the marrow
[the compiler's IR] are already decomposed into separate branches;
MC/DC independence pairs = specific paths through the blocks; (2)
the origin on every instruction (pin: provenance = a product feature)
maps IR branches back to source conditions; (3) the machinula [the
small interpreter / virtual machine] becomes a coverage collector FOR
FREE — no source instrumentation, the interpreter records branch
outcomes; (4) a source-level alternative: the silva transformation DSL
(<%replace>) can inject probes, byte-faithful emission; (5) the pool
= the ONE seam for OOM injection (TH3-style anomalies); (6) the
census-as-measurer pattern for the remainder ("a condition with no
independence pair shown" = a board to burn down); (7) the MC/DC
remainder and the tautology checks are COMPLEMENTARY: the static side
kills the provably dead, the dynamic side points out the untested.

CAVEAT: interpreted measurement != native path (M5) — source-to-object
traceability is a known DO-178 question; we own the whole pipeline.
The author of vectors = a human / agent with the
colloquium/interpretare loop — the measurer says WHICH vector is
missing. NOT TO BE BUILT NOW — after the officina [the compiler
workshop] matures; architectural pin: nothing that reduces the origin
density in condition lowering.

## Notes
(none)

## Original (Latin)
titulus: MC/DC: mensura tectionis conditionum super machinulam (horizon DO-178B)

corpus: Visio longi temporis (colloquium 2026-07-17, post messem VANA): norma SQLite/TH3 = 100% MC/DC (DO-178B gradus A) - quaeque conditio in quaque decisione INDEPENDENTER exitum mutare demonstranda. POSITIO NOSTRA INSOLITE BONA: (1) demissio circuitum brevem IAM in massas fundamentales explicat - conditiones && || in medulla iam decompositae sunt in ramos separatos; paria independentiae MC/DC = semitae specificae per massas; (2) origo in omni instructione (pin: provenientia = res producti) ramos IR ad conditiones fontis remittit; (3) machinula collector tectionis GRATIS fit - nulla instrumentatio fontis, interpres exitus ramorum notat; (4) alternativa fonte-gradu: DSL transformationis silvae (<%replace>) probas inicere potest, emissio byte-fidelis; (5) piscina = sutura UNA pro iniectione OOM (TH3-stilus anomaliae); (6) exemplar census-ut-mensor pro residuo ("conditio sine pari independentiae demonstrato" = tabula ardenda); (7) residuum MC/DC et gradus tautologici COMPLEMENTARII: staticus occidit probabiliter-mortuos, dynamicus indicat non-probatos. CAVEAT: mensura interpretata != semita nativa (M5) - traceabilitas fons-ad-obiectum quaestio nota DO-178; nos totam fistulam possidemus. Auctor vectorum = homo/agens cum ansa colloquium/interpretare - mensor dicit QUI vector deest. NON AEDIFICANDUM NUNC - post maturitatem officinae; pin architecturae: nihil quod densitatem origo in demissione conditionum minuat.

## Audit (2026-12-15)
verdict: still valid
evidence: the machinula exists (officina/fontes/officina_machinula.c)
  but I found no coverage or MC/DC code in it or in silva (searched
  for tectio, coverage, MC/DC). The item is a deliberate horizon
  ("not to be built now").
suggest: keep
