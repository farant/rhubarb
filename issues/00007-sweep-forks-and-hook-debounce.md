<!-- issue 00007 | source: tabularium 01KXJ2KW1DV3896AE0QK2XN5FX | written 2026-12-15 -->
# Rung 4 sweep forks and the hook debounce (two observations)

slug: sweep-forks-and-hook-debounce
tabularium id: 01KXJ2KW1DV3896AE0QK2XN5FX
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-07-15   last event: 2026-07-15
tags: nexus, perf, silva, messis-2026-07
within: legati - lsp (the legatus code-intelligence / LSP region)
blocked by / blocks / follows / relates to: none

## Description
The forks of the sweep are now MARGINAL (a full sweep is rare after
rung 5; only commits that touch the tools trigger one). The hook's
debounce of 600s could be lowered (a quiet run takes 0.3s). Both are
observations, not requests.

## Notes
(none)

## Original (Latin)
Rung 4 furcae + debounce unci

Furcae sweep nunc MARGINALES (plenus rarus post rung 5 - commissiones
instrumentorum solum); debounce unci 600s minui potest (cursus quietus
0.3s). Ambae observationes, non postulata.

## Audit (2026-12-15)
verdict: cannot tell
evidence: looked for a 600s hook debounce in the tracked hooks
  (.claude/hooks/*.sh), silva/nexus.sh, officina/legatus.sh and
  tools/*.sh and did not find it; the hook is probably in .git/hooks
  or outside the repository. The ticket itself says both points are
  observations, not requests.
suggest: close (observations only), unless Fran wants the debounce
  lowered
