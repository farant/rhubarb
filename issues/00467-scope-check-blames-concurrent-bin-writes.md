<!-- issue 00467 | source: tabularium 01M5BQD228FHCRK0JWXQSH2V4C | written 2026-12-15 -->
# consilium: 'wrote outside its intended scope' blames a step for another tree's concurrent writes to ~/.bin

slug: scope-check-blames-concurrent-bin-writes
tabularium id: 01M5BQD228FHCRK0JWXQSH2V4C
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-21
tags: consilium, fabrica, commissio, concurrentia, falsum-fractum
same kind as: root gate: 'wrote outside its footprint ~/.bin/...' is
  wrongly charged to the running test while another session installs
  into ~/.bin (question, open)

## Description

2026-10-19 23:54, quinta [the fifth worktree], credo memoria T3
commit. Before running the gates, commissio [the commit command] healed
the stale producer build/capsula_corpus_silicis.c (corpus_silicis) by
plan. The step was judged FRACTUM [broken]: "scripsit extra propositum
[wrote outside its intended scope]: ... ~/.bin/briar,
~/.bin/briar-spectator, ~/.bin/silex, ~/.bin/terminale". The commit was
refused and nothing ran. Those writes were not quinta's. Their
provenance names commit 026140d2, the new main HEAD: at the same minute
the tertia session had fast-forwarded main and run
`bin/fabrica sanare installata` [heal the installed tools] in main. The
scope check diffs the filesystem around a step, so any concurrent
writer in the observed locations (~ is shared by all trees) is charged
to whatever step is running. Effects: a false FRACTUM and a refused
commit (the retry, unchanged, is the remedy), and a misleading message
that reads like a forbidden worktree install. Fix directions: (a) for
shared locations (~/.bin, ~/.rhubarb), attribute only writes whose
provenance matches the step's tree or commit (`-provenientia` is
already embedded); or (b) take the installata lock, if there is one,
around the observation and name a concurrent writer; or (c) at least
say "concurrent writer possible: provenance X" when the written
artifact's provenance names another tree.

## Notes

- 2026-10-21: HIT: quinta 10-20 21:58: commissio (canon/stml const)
  refused before the gates - 'SANATIO FRACTUM silex: scripsit extra
  vestigium [healing broken, silex: wrote outside its footprint]:
  ~/.bin/mensor' while main's bin/fabrica sanare installata (another
  session) was installing mensor. 402 s lost, nothing ran. Retried
  after main's install finished.

## Original (Latin)

titulus: consilium: 'scripsit extra propositum' blames a step for another tree's concurrent writes to ~/.bin

corpus: 2026-10-19 23:54, quinta, credo memoria T3 commit. Before running the gates, commissio healed the stale producer build/capsula_corpus_silicis.c (corpus_silicis) by plan. The step was judged FRACTUM: "scripsit extra propositum: ... ~/.bin/briar, ~/.bin/briar-spectator, ~/.bin/silex, ~/.bin/terminale". The commit was refused and nothing ran. Those writes were not quinta's. Their provenance names commit 026140d2, the new main HEAD: at the same minute the tertia session had fast-forwarded main and run `bin/fabrica sanare installata` in main. The scope check diffs the filesystem around a step, so any concurrent writer in the observed locations (~ is shared by all trees) is charged to whatever step is running. Effects: a false FRACTUM and a refused commit (the retry, unchanged, is the remedy), and a misleading message that reads like a forbidden worktree install. Fix directions: (a) for shared locations (~/.bin, ~/.rhubarb), attribute only writes whose provenance matches the step's tree or commit (`-provenientia` is already embedded); or (b) take the installata lock, if there is one, around the observation and name a concurrent writer; or (c) at least say "concurrent writer possible: provenance X" when the written artifact's provenance names another tree.

## Audit (2026-12-15)
verdict: already done
evidence: commit 50e1a09c5 (2026-10-24, 'consilium: domus aliena ...
  monitum, non fractura (parcum ...QX6SQ0)'): in a secondary worktree a
  change seen under ~/ that the step did not note becomes a MONITUM
  [warning], not FRACTUM (lib/consilium.c:1333-1345, 1484-1498; test in
  probationes/probatio_consilium.c). The second message in the note
  ('scripsit extra vestigium' from a heal) is handled by the
  institutions diary: lib/fabrica_sanare.c:231-240, 370-386 (park
  ...5NQBP, Fran 2026-10-31) - a ~/ write explained by a line in
  ~/.rhubarb/institutiones.tsv is a warning. The fix took neither
  direction (a)-(c) as written but removes the false FRACTUM. Not run.
suggest: close (with the related question 01M4VJPN3WTE checked the
  same way).
