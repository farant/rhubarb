<!-- issue 00321 | source: tabularium 01M4VJPN3WTEAJFAGP0HW4F2Q1 | written 2026-12-15 -->
# radix gate: 'wrote outside trace ~/.bin/...' is wrongly charged to the running test while another session installs into ~/.bin

slug: trace-blames-test-for-concurrent-installs
tabularium id: 01M4VJPN3WTEAJFAGP0HW4F2Q1
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-30
tags: fabrica, portae, vestigium, ictus
within: (none)
same kind as (idem-genus, this ticket is side b): "consilium: 'scripsit
  extra propositum' [wrote outside its purpose] blames a step for
  another tree's concurrent writes to ~/.bin" (parcum [parked work],
  parcatum = parked)
answered by (respondet-ad, this ticket is side b):
  - note: "radix in secunda after merging main: 'wrote outside trace'
    in other tests' read logs (vicus_claves/comites ->
    probatio_vicus_admonitiones.tsv) - full run of 430 members"
  - note: "quarta too (105dde10, the same merge of main d948241a):
    probatio_vicus_claves 'wrote outside trace'
    probatio_vicus_admonitiones.tsv - a defect of main, not of the
    tree"

## Description
(Written in English in the original.) 2026-10-13 about 17:27 in
rhubarb-quarta [the fourth worktree]: the commit's radix [root] gate
failed 301/302, the only member probatio_pictor_glutinatio, 'FRACTUM
[broken]: scripsit extra vestigium [wrote outside the trace]:
~/.bin/briar-spectator, ~/.bin/silex'. The test touches nothing in
~/.bin. `ls -T`: ~/.bin/briar 17:26:54, briar-spectator 17:26:55, silex
17:26:56 - written by another session (an install in main) DURING the
gate. The tracer sees a change in a watched path inside the member's
window and charges it to whoever is running.

Consequence: an innocent commit is refused (nothing harmful, but a
false red that looks like a real fault). Possible fixes: exclude ~/.bin
from the tracer when the tree is a worktree (installs there are
forbidden anyway), or attribute only writes by the member's own process
tree (fs_usage/pid), or compare against the install log of
`fabrica sanare installata` [heal the installed set]. Retry: the same
commissio [commit] succeeded after the installs (only the failed
member reruns).

## Notes
- 2026-10-14: ICTUS [hit, an occurrence]: 2026-10-13 23:52, quinta
  [the fifth worktree], commit analytica T4 2b: silva gate red -
  probatio_silva_arbor_plagula 'wrote outside trace:
  ~/.bin/briar-spectator, ~/.bin/silex' (mtimes 23:52:38/52, another
  session was installing; quarta was running a commit at the same
  time). The test passed 30/30. Retried without change. Note: the body
  of the broken commit is now in the diurna [daily journal] (analytica
  T4) and carries the whole cause - a bare note 'silva gate not
  healthy' would hide it.
- 2026-10-17: ICTUS: 2026-10-16 22:27 quinta: `bin/fabrica sanare
  bin/aedilis` (consilium S3c, form healing) FRACTUM 'wrote outside
  trace: ~/.bin/mensor' - ~/.bin/mensor written by another session at
  the same time (stat 22:27:49), yet bin/aedilis was RECENS [fresh].
  The trace snapshot sees all of ~/.bin, not the writes of the process
  itself. Related remedy: a read log (the process's S letters) instead
  of a snapshot, or ~/.bin outside the snapshot in a secondary tree.
- 2026-10-20: (English in the original) ICTUS: 2026-10-19 23:54: same
  mechanism in commissio's pre-gate heal (consilium step
  corpus_silicis). main's `sanare installata` from tertia was charged
  to quinta and refused its commit. See …V4C.
- 2026-10-30: (English in the original) ICTUS: 2026-10-30 secunda
  navigator comites commit: probatio_vicus_quies blamed for
  ~/.bin/briar, briar-spectator, silex written 19:49:30-32; installed
  briar = main's build/fabrica/scriptura/institutio_briar/briar
  (19:49:31, sha 7444b7b5). Retry.

## Original (Latin)
titulus: porta radix: 'scripsit extra vestigium ~/.bin/...' falso attribuitur probationi currenti dum sessio alia in ~/.bin installat

corpus: 2026-10-13 ~17:27 in rhubarb-quarta: the commit's radix gate failed 301/302, the only member probatio_pictor_glutinatio, 'FRACTUM: scripsit extra vestigium: ~/.bin/briar-spectator, ~/.bin/silex'. The test touches nothing in ~/.bin. ls -T: ~/.bin/briar 17:26:54, briar-spectator 17:26:55, silex 17:26:56 - written by another session (an install in main) DURING the gate. The tracer sees a change in a watched path inside the member's window and charges it to whoever is running. Consequence: an innocent commit is refused (nothing harmful, but a false red that looks like a real fault). Possible fixes: exclude ~/.bin from the tracer when the tree is a worktree (installs there are forbidden anyway), or attribute only writes by the member's own process tree (fs_usage/pid), or compare against the install log of fabrica sanare installata. Retry: the same commissio succeeded after the installs (only the failed member reruns).

## Audit (2026-12-15)
verdict: partly done
evidence: since 2026-11-10 the default mode for test MEMBERS is `liber`
  (lib/fabrica.worklog.md '2026-11-10 - walk-free (`liber`) is the
  default'): a member is judged from the git-tracked snapshot
  (_secuta_legere, tools/fabrica_sutura.c:1484, reads the git index
  only) plus its own read-log S lines, so other sessions' writes to
  ~/.bin should no longer be charged to it (inferred from the code, not
  run). The worklog's shadow pass noted 'the expected ... ~/.bin
  disagreements did not appear'. The whole-tree walk, which includes
  ~/.bin (lib/fabrica.worklog.md:617), is kept for non-member actions
  and `-conferre`, which is the case of the 2026-10-17 and 2026-10-20
  notes (`sanare bin/aedilis`, consilium's pre-gate heal). The last
  recorded hit (2026-10-30) predates the change.
suggest: rewrite (narrow to non-member actions and consilium; merge
  with "consilium: 'scripsit extra propositum' blames a step for
  another tree's concurrent writes to ~/.bin")
