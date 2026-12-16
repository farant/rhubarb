<!-- issue 00497 | source: tabularium 01M5NDMQ7HG4QJJFY8QATJGSC4 | written 2026-12-15 -->
# music: an edit shows which censura findings it creates or removes (in the edited bar)

slug: music-edit-shows-censura-diff
tabularium id: 01M5NDMQ7HG4QJJFY8QATJGSC4
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: sonus, musica, emendatio, censura, agentes
within: sonus: the sound system (synthesis, mixing, output) - spec in
  worktree sexta, PROPOSED (parked, status tractum [taken up])
blocked by / blocks / follows / relates to: none

## Description
[emendatio = the house music-editing commands; censura = the
voice-leading checker.]

Composing "pastorale" 10-23 with `-ponere` / `-substituere` [put /
substitute]: my fix of bar 15 created a NEW parallel fifth (G5/C3 ->
A5/D3) that only a separate `-recensio` [review] run showed. The dry
run of `-ponere` / `-substituere` could run censura (the same regulae
[rules] as given / ordinary + `-regulae`) on the old and new book and
print the findings that appear or vanish in that bar (+ the neighbours
across its barlines, since parallels span them). One command per edit
loop instead of two. Library side: a censura diff by bar range, or
emendatio returning both books for the caller to judge.

## Notes
(none)

## Original (Latin)
titulus: musica: emendatio monstrat inventa censurae quae mutatio creat aut tollit (in mensura emendata)

corpus: Composing 'pastorale' 10-23 with -ponere / -substituere: my fix of bar 15 created a NEW parallel fifth (G5/C3 -> A5/D3) that only a separate -recensio run showed. The dry run of -ponere / -substituere could run censura (same regulae as given / ordinary + -regulae) on the old and new book and print the findings that appear or vanish in that bar (+ the neighbours across its barlines, since parallels span them). One command per edit loop instead of two. Library side: a censura diff by bar range, or emendatio returning both books for the caller to judge.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c `_emendare` (line 2182ff), the path for
  -ponere / -substituere (argv at 2534), does not call censura; censura
  is reached only through `_censuram_scribere` (line ~1496, used at
  2981). lib/emendatio.c has no reference to censura.
suggest: keep
