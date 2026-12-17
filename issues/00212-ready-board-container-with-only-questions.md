<!-- issue 00212 | source: tabularium 01M35SD0DPQ2PNY7VF9QM8383G | written 2026-12-15 -->
# parata: a container whose only open children are questions drops out of the summary board

slug: ready-board-container-with-only-questions
tabularium id: 01M35SD0DPQ2PNY7VF9QM8383G
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: tabularium, parata, consilium, continens, regio-tabularii
within: Gesta K4.5: affordantiae nuclei [Gesta K4.5: core affordances] (parked work, status tractum = in progress)
blocked by / blocks / follows / relates to: none

## Description
Question as filed: in parata [the "ready" board], a container whose
open children are SOLELY questions vanishes from the summary board (the
rule 'filii narrant' [the children tell the story]) - should a parked
item blocked by its own questions stand as one row with their summary?

Observed 2026-09-22 when the text-stack (acervus textus) questions were
placed inside a park: the park itself fell out of the BLOCKED section
of the summary board (a container with open children is in no class),
blocked count 6 -> 5 with nothing resolved. The children tell the story
('impedit 1' [blocks 1] on each), but the row 'acervus textus impeditur
a IV quaestionibus' [the text stack is blocked by 4 questions] was lost.
Options: (a) the rule stays - parata {intra} [the ready view filtered to
"within"] gives it; (b) a container whose open children are solely
questions (no tasks, no parks) stands in a class of its own with
'quaestiones apertae N' [open questions N]; (c) a new section
'PROPOSITA' [proposals] = parked containers with a summary of children
by class. A deliberation front for the tabularium; Fran's judgment on
how the board reads.

Nature: consilium [a design decision].

## Notes
(none)

## Original (Latin)
titulus: parata: continens cuius filii aperti SOLAE quaestiones sunt e tabula summa evanescit (regula 'filii narrant') - an parcum impeditum a suis quaestionibus ut ordo unus cum earum summa stare debeat?

corpus: Observatum 2026-09-22 cum quaestiones acervi textus intra parcum collocatae sunt: parcum ipsum ex IMPEDITA tabulae summae cecidit (continens cum filiis apertis in nulla classe), impedita 6 -> 5 nihilo soluto. Filii narrant ('impedit 1' quaeque), sed ordo 'acervus textus impeditur a IV quaestionibus' periit. Optiones: (a) regula manet - parata {intra} et res eam dant; (b) continens cuius filii aperti solae quaestiones sunt (nulla opera, nulla parca) in classe sua stat cum 'quaestiones apertae N'; (c) sectio nova 'PROPOSITA' = parca continentia cum summa filiorum per classem. Frons deliberandi tabularii; iudicium Frani de lectione tabulae.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c:2636 still states the rule
  '(continens cum filiis apertis in nulla classe: filii narrant)'; no
  'PROPOSITA' section or 'quaestiones apertae N' class was found in
  gesta/fontes/*.c. No decision in decreta.json settles it.
suggest: keep (it waits on Fran's choice among options a/b/c)
