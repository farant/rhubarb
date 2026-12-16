<!-- issue 00543 | source: tabularium 01M5ZW3X95X7YS6J83K30QBAW8 | written 2026-12-15 -->
# Merge budget B7 (later, processes): run the 14 cold build parts at once, about 22 down to about 10 minutes

slug: run-cold-build-parts-in-parallel
tabularium id: 01M5ZW3X95X7YS6J83K30QBAW8
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: budget-fusionis, frigida, processus, postea
within: Merge budget: cut the time a merge to main takes through many small interventions (single-threaded first) (parcatum, parked)

## Description
The frigida (cold, from-scratch build) parts run one after another
(median minutes): radix 6.6, silva 4.9, briar 3.4, oratio 1.9,
saltuarius 1.2, crusta 0.9, md 0.8, toml/officina/ludus_tessera 0.6
each, css/tessera/html/gesta about 0.2 each. Run them as parallel
processes (not threads: house rule), since the parts are independent
and the machine has 8 cores. CPU contention (the cold builds are
already parallel through FABRICA_FILA, the build's thread count)
reduces the gain: estimate 8-12 minutes saved.

Fran, 2026-10-27: single-threaded FIRST; this one later.

## Notes
(none)

## Original (Latin)
titulus: budget B7 (postea, processus): frigida partes XIV simul (partes independentes, VIII nuclei) - ~22 -> ~10 min

corpus: frigida partes seriatim (medianae): radix 6.6, silva 4.9, briar 3.4, oratio 1.9, saltuarius 1.2, crusta 0.9, md 0.8, toml/officina/ludus_tessera 0.6, css/tessera/html/gesta ~0.2. Processus paralleli (non fila, regula domus). Contentio CPU (aedificationes frigidae iam parallelae per FABRICA_FILA) saltum minuit: aestimatio 8-12 min. Franus 2026-10-27: singulo filo PRIMUM - hoc postea.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/frigida_probare.sh:181-193 still runs the suites in a
  for-loop, each started in the background and waited for at once
  (wait "$NATUS"), so serially. project-specs/budget-fusionis.md
  section VII (2026-11-09) found the suites are NOT independent
  (briar/oratio/officina reuse what radix built) and that officina is
  red alone in a fresh clone: "B7 (suites in parallel) has to fix this
  first."
suggest: rewrite (drop "independent parts"; add the officina fresh-
  clone failure and the shared radix build as prerequisites)
