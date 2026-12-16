<!-- issue 00250 | source: tabularium 01M3WSVWAA4V240Z5E94RBB6X0 | written 2026-12-15 -->
# fabrica: measure COLD traces (in a fresh tree)

slug: fabrica-measure-cold-traces-fresh-tree
tabularium id: 01M3WSVWAA4V240Z5E94RBB6X0
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-01   last event: 2026-10-01
tags: fabrica, vestigia, post-1b
within: "Fabrica: the annotation should DECLARE the artifact + recipe,
  not the output path (silent staleness measured twice)" (01KZYN4VPZ,
  parked work, parcatum = parked)
blocked by / blocks / follows / relates to:
  - contains the note: "healing time outside the run = sorting the
    snapshot (xar_ordinare O(n^2))" (01M3XBJ5W6, note)

## Description
The proof of fact T5 (70/70, no write outside the trace) was HOT
[warm-tree] only. Cold paths (corpus, silva/build, objects) were found
piecemeal (B1, T6). Work: in a fresh tree (a git worktree from a
commit, as frigida_probare does) run every action in order through
'bin/fabrica sanare' [heal] - the wrapper names writes outside the
trace; complete the declarations from what is found. Also: prove the
regeneration judgment (writing) by the trace - D5/D6 showed the judge
writing into the tree.

## Notes
(none)

## Original (Latin)
titulus: fabrica: vestigia FRIGIDA mensurare (arbor recens)

corpus: Probatio facti T5 (70/70, nulla scriptura extra vestigium) CALIDA tantum. Viae frigidae (corpus, silva/build, obiecta) per partes inventae (B1, T6). Opus: in arbore recenti (git worktree a commisso, ut frigida_probare) omnes actiones per 'bin/fabrica sanare' ordine currere - involucrum scripturas extra vestigium nominat; declarationes ex inventis complere. Etiam: iudicium regenerationis (scriptura) vestigio probare - D5/D6 iudicem arborem scribere ostenderunt.

## Audit (2026-12-15)
verdict: cannot tell
evidence: Not checked against fabrica's current trace code; no record of a cold-tree trace run looked for.
suggest: keep
