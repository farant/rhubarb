<!-- issue 00010 | source: tabularium 01KXJ2R0Z1SWJREBZ7M54YJ6CD | written 2026-12-15 -->
# The -corpus test exclusions drift silently between runs

slug: corpus-exclusions-silent-drift
tabularium id: 01KXJ2R0Z1SWJREBZ7M54YJ6CD
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-27
tags: examen, vectis, silva, messis-2026-07
within: none
relates to (is confirmed by): "examen_vectis -corpus already BROKEN
  before today: two tessera files in the corpus REJECT but are not
  pinned" (desideratum, impletum: fulfilled)

## Description
The baseline of the test exclusions SILENTLY drifts between -corpus
runs (the phase A drift stayed hidden for a day; it was found only
because a milestone bar forced a run). A 50s run is an expensive
guard; re-pinning at milestone bars seems to be enough. An
observation, not a request.

## Notes
- 2026-07-25: PREDICTION FULFILLED, MEASURED 2026-07-25 (ten days
  later). This observation ("the baseline drifts SILENTLY between
  -corpus runs; the drift hid for a day; found only because a bar
  forced a run") now has a named instance: vectis [the corpus check]
  -corpus stands RED, with two tessera [rhubarb's ANSI-terminal TUI
  library] files in the corpus that REJECT but are not pinned
  (tessera/instrumenta/principalia/amalgamator.c,
  fontes_generata.h). Proven NOT to be caused by today's changes:
  with all my changes removed by 'git stash', it stays BROKEN. So it
  was red before today, and for how long is unknown, which is itself
  the point of the question. The estimate "a 50s run = an expensive
  guard; re-pinning at milestone bars seems enough" was tested
  against reality today: with no automatic gate at all (neither
  compile_tests nor amalgamare nor the vectis hook runs -corpus), the
  red COULD stay silent, and it did. An expensive guard that is
  skipped is not a rare guard but NO guard. Actionable wish:
  01KYDPHSZR, with the open question of how the pinning itself should
  NAME its reason (the same instinct as 'caput=' in <externa>), so
  that the list does not age silently.
- 2026-07-27: RE-INVENTORY 2026-07-27: half the question is FULFILLED.
  Pinning-with-reason has shipped (01KYDPHSZR, format path+reason,
  pins XLIII -> V [43 down to 5], vectis diffs against the corpus).
  A list that silently ages no longer exists: whenever vectis runs,
  drift is named LOUDLY. WHAT REMAINS is a question of CADENCE, not of
  format: no automatic gate runs vectis -corpus (about 2 min), so red
  can still sit silently between manual runs, exactly what the
  2026-07-25 note measured ("an expensive guard skipped is not a rare
  guard but NO guard"). Options for Fran: (a) accept milestone cadence
  as a named risk, and close; (b) insert vectis -corpus into an
  existing rite (amalgamare.sh? the silva commit?). A small decision,
  but Fran's.

## Original (Latin)
Exclusiones -corpus deriva tacita

Baseline exclusionum examinis inter cursus -corpus TACITE derivat
(deriva phase A diem latuit; inventa solum quia barra cursum coegit).
Cursus 50s = custodia cara; re-pin ad barras milestone sufficere
videtur - observatio, non postulatum.

## Audit (2026-12-15)
verdict: already done (settled by a decision)
evidence: the remaining cadence question was option (b), put vectis
  -corpus into a rite. Decision "portae in duos gradus: commissio (~V
  min obligatoriae) et fusio in main (plenae)" (2026-10-15) lists
  examen-corpus among the gates run at merge into main, and
  silva/examen_vectis.sh:27 carries `<porta titulus="examen-corpus"
  gradus="fusio" ...>`. The decision of 2026-10-26 (examen_corporis
  judge, unitates.stml:122) also reworked how its verdicts are
  compared to the pins. Not run, so whether the merge rite actually
  runs it was not checked.
suggest: close (answered by the 2026-10-15 gate decision)
