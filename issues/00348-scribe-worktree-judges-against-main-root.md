<!-- issue 00348 | source: tabularium 01M51JJQQ20P3E2J1SW0YMFJ7P | written 2026-12-15 -->
# The installed ~/.bin/scribe judges against the MAIN checkout's root when run in a worktree ('path outside the repository', exit 4)

slug: scribe-worktree-judges-against-main-root
tabularium id: 01M51JJQQ20P3E2J1SW0YMFJ7P
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: scribe, worktree, instrumenta, examen
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
In ../rhubarb-quarta, 'scribe probationes/rfc8448.h' wrote the file
but returned 'non iudicatum: via extra repositorium
(/Users/francisarant/Documents/projects/rhubarb)' [not judged: path
outside the repository] (exit 4): the installed binary has its own
(main) root fixed, not the git root of the caller.
./silva/scribe.sh in the worktree itself judges correctly (ACCIPE
[accept]).

Fix: scribe [the write-and-check tool] should choose its root from
'git rev-parse --show-toplevel' of the caller's directory (and call
that tree's silva.sh), or at least, on exit 4 in another tree, say
'use ./silva/scribe.sh'.

The 'THE BENCH' table in memory teaches 'scribe <path>' - it fails in
worktrees. tls13 T1 R5, 2026-10-16.

## Notes
(none)

## Original (Latin)
titulus: ~/.bin/scribe in arbore laboris iudicat contra radicem MAIN
('via extra repositorium', exitus 4)

corpus: In ../rhubarb-quarta 'scribe probationes/rfc8448.h' plagulam
scripsit sed 'non iudicatum: via extra repositorium
(/Users/francisarant/Documents/projects/rhubarb)' reddidit (exitus 4):
binarium installatum radicem suam (main) fixam habet, non radicem git
vocantis. ./silva/scribe.sh arboris ipsius recte iudicat (ACCIPE).
Emendatio: scribe radicem ex 'git rev-parse --show-toplevel'
directorii vocantis eligat (et silva.sh eius arboris vocet), aut
saltem exitus 4 in arbore aliena dicat 'utere ./silva/scribe.sh'.
Tabula 'THE BENCH' in memoria 'scribe <via>' docet - in arboribus
fallit. tls13 T1 R5, 2026-10-16.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/scribe.sh:26-27 takes its root from the script's own
  resolved location (readlink -f of BASH_SOURCE), not from
  'git rev-parse --show-toplevel' of the caller; line 83's exit-4
  message ("non iudicatum: via extra repositorium") does not suggest
  ./silva/scribe.sh. The installed ~/.bin/scribe was not seen
  (inferred to be a link to the main checkout's silva/scribe.sh).
suggest: keep
