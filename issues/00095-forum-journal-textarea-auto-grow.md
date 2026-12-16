<!-- issue 00095 | source: tabularium 01KZ3Q9B0YFZQ2ARAQE768CS76 | written 2026-12-15 -->
# Forum: the journal text box should grow like the article editor (editor_crescere for more boxes)

slug: forum-journal-textarea-auto-grow
tabularium id: 01KZ3Q9B0YFZQ2ARAQE768CS76
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-03   last event: 2026-08-03
tags: forum, apps, ergonomia
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
From Fran's journal, 2026-07-31 (01KYX60657): "need to add the auto
expand text area behavior from articuli to this input". The machinery
already exists: editor_crescere / editor_crescere_mox (index.html
~1451), but it is bound ONLY to editor-corpus through getElementById.
Work: parametrise it (take an element instead of a fixed id) and apply
it to arca-diurni [the journal box] (perhaps arca-pipati [the post
box] too). Pitfalls already solved in the source comments: rAF
coalescing (typing lag), grow-without-collapse (scroll jump). A small
thing, but reading the source first is mandatory: three fixes of
2026-07-30 are recorded there.

## Notes
(none)

## Original (Latin)
titulus:

    Forum: arca diurni crescat ut editor articulorum (editor_crescere ad plures arcas)

corpus (exactly as stored):

Ex diurno Franis 2026-07-31 (01KYX60657): "need to add the auto expand text area behavior from articuli to this input". Machinatio iam adest — editor_crescere/editor_crescere_mox (index.html ~1451), sed ad editor-corpus SOLUM alligata per getElementById. Opus: parametrizare (elementum pro id fixo) et ad arca-diurni (fortasse arca-pipati quoque) applicare. Cautiones iam solutae in commentariis fontis: rAF-coalescentia (mora tactus), crescere-sine-collapso (volutio secta). Parva res, sed lectio fontis obligatoria ante — tres emendationes 2026-07-30 ibi conditae sunt.

## Audit (2026-12-15)
verdict: still valid
evidence: apps/forum/assets/index.html:2681 editor_crescere and :2714 editor_crescere_mox still read document.getElementById('editor-corpus'); arca-diurni (:517) has no grow handler (:2939 only sends its value). Line ~1451 in the ticket is now ~2681.
suggest: keep
