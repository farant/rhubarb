<!-- issue 00294 | source: tabularium 01M4K0M35CSPKSCDR6YHJ1FV3X | written 2026-12-15 -->
# silva.planta: the red summary quotes an 'ok' line, not the FRACTUM line (credo gate)

slug: planta-summary-quotes-ok-line
tabularium id: 01M4K0M35CSPKSCDR6YHJ1FV3X
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-10   last event: 2026-10-10
tags: silva, planta, instrumenta, credo
within: (none)
other fields: anchored to pythonica/silva.py

## Description
credo II T4 (2026-10-10, quinta): a plant [planta = a deliberately
broken input to prove a gate goes red] over the 'credo' gate
(tools/credo_fumus.sh) returned "fractae: credo (ok   I suita mixta:
exitus 1 (erat 1))" [broken: credo (ok  1 mixed suite: exit 1 (was
1))] - a passing line; the log (build/portae/credo.planta_rubra.acta)
had the right one ("FRACTUM X sine gradu campus vacuus ..." [BROKEN X
without step, field empty]). A summary that names the wrong line is
worse than none: the reader believes the plant was caught where it was
not. Remedy: the break excerpter should prefer FRACTUM (smoke) /
FRACTA (credo) lines; 'ok' never. Meanwhile: read the log.

## Notes
(none)

## Original (Latin)
titulus: silva.planta: compendium rubrum lineam 'ok' citat, non FRACTUM (porta credo)

corpus: credo II T4 (2026-10-10, quinta): planta super porta 'credo' (tools/credo_fumus.sh) reddidit "fractae: credo (ok   I suita mixta: exitus 1 (erat 1))" - linea transiens; acta (build/portae/credo.planta_rubra.acta) rectam habebat ("FRACTUM X sine gradu campus vacuus ..."). Compendium quod lineam falsam nominat peius est quam nullum: lector credit plantam ubi non est deprehendisse. Remedium: excerptor fractarum lineas FRACTUM (fumus) / FRACTA (credo) praeferat; 'ok' numquam. Interim: actam lege.

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/silva.py `_summa_fracturae` (~line 1855) prefers
  'FRACTA (' then 'FRACTUM', but otherwise falls back to the first
  relatio line; `_relatio` keeps at most 14 lines and `_RELATIO_RE`
  (lines 1777-1779) matches 'exitus', so an 'ok ... exitus 1' line can
  still enter and be quoted. The rule ''ok' never' is not in the code.
  Not run.
suggest: keep
