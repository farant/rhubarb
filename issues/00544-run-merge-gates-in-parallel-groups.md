<!-- issue 00544 | source: tabularium 01M5ZW4A1FNR4JWN12DWT0AK5X | written 2026-12-15 -->
# Merge budget B8 (later, processes, needs its own spec): run the merge gates at once in independent groups; 52 minutes in series today

slug: run-merge-gates-in-parallel-groups
tabularium id: 01M5ZW4A1FNR4JWN12DWT0AK5X
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: budget-fusionis, processus, postea
within: Merge budget: cut the time a merge to main takes through many small interventions (single-threaded first) (parcatum, parked)

## Description
fusio_probare (the merge-testing tool) runs the gates in series (only
the pre-checks run at the same time). The gates share build/, the
build's lock and the tree, so a design is needed: groups with no
shared writes, a lock per step, isolation. Estimate: 15-25 minutes
saved, but low confidence until the design exists. Later (Fran: single-
threaded first).

## Notes
(none)

## Original (Latin)
titulus: budget B8 (postea, processus, spec propria): portae fusionis simul per greges independentes - LII min seriatim hodie

corpus: fusio_probare portas seriatim currit (praeiudicia solum simul). Portae build/, seram fabricae et arborem communicant - designatio necessaria (greges sine scripturis communibus, sera per gradum, isolatio). Aestimatio 15-25 min sed fiducia humilis ante designationem. Postea (Franus: singulo filo primum).

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/silva.py:4141-4155, fusio_probare: gates run in
  commit order, only the pre-checks at once (_portas_currere). E1
  (4a938445, receipts sealed on content) now skips gates already green
  on the same content, which cuts time but does not parallelise.
suggest: keep
