<!-- issue 00448 | source: tabularium 01M5AWE2MVWJTFY9Y2NX3AHG53 | written 2026-12-15 -->
# knotapel N18: umbra nodes, for pro-drop (dropped subjects) in the toy Latin slot library

slug: knotapel-n18-umbra-nodes-pro-drop
tabularium id: 01M5AWE2MVWJTFY9Y2NX3AHG53
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: knotapel, proposal, oratio
within: knotapel research (status not given)
relates to [natum-de, born from]: "knotapel N14: toy Latin Sudoku -
  slot library, exact propagation and settling" (apertum, open)

## Description
D131 required an overt subject; real Latin drops it. Add an umbra
[shadow] node per verb: an optional subject whose features come from
the verb's ending (nominative, the verb's number, gender open). This
is Sudoku with "empty" as a candidate. Re-run D131's measures at the
four morphology levels: how much pro-drop raises ambiguity and garden
paths, and which crossings it newly licenses or blocks. Argument:
knotapel/demo-proposals.md N18; brainstorm XV.

## Notes
(none)

## Original (Latin)
titulus: knotapel N18: umbra nodes - pro-drop in the toy Latin slot library

corpus:
D131 required an overt subject; real Latin drops it. Add an umbra node per verb: an optional subject whose features come from the verb's ending (nominative, the verb's number, gender open). This is Sudoku with "empty" as a candidate. Re-run D131's measures at the four morphology levels: how much pro-drop raises ambiguity and garden paths, and which crossings it newly licenses or blocks. Argument: knotapel/demo-proposals.md N18; brainstorm XV.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md still lists N18 (line 668, ### at
  776) as a proposal. knotapel/demo_134_umbra_width exists but is
  proposal N17 and uses "umbra" for a different thing (open strand
  ends a reader carries), not a pro-drop subject node; no demo
  implements N18.
suggest: rewrite (rename the node, e.g. "empty-subject node", so it
  does not collide with D134's 'umbra')
