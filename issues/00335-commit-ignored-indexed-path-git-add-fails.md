<!-- issue 00335 | source: tabularium 01M50PKWPT9ZRD096C2Y9CK2B8 | written 2026-12-15 -->
# silva.commissio: a path that is ignored but already in the index by 'git add -f' makes 'git add' refuse after all the gates have passed

slug: commit-ignored-indexed-path-git-add-fails
tabularium id: 01M50PKWPT9ZRD096C2Y9CK2B8
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: commissio, silva, vendor
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
2026-10-15, worktree quarta (bearssl T1, 659d0e38):
vendor/bearssl/build/.do_not_remove (from the upstream tree; the root
.gitignore's 'build/' and upstream's '/build/' both ignore it) stood in
the index through 'git add -f'. The commit took the path among its
paths, and 'git add -- paths' (silva.py ~3434) refused AFTER the gates
had gone green ('paths are ignored').

Evaded: the path was removed from the paths (the commit commits the
WHOLE index).

Remedy: paths already in the index and ignored (git check-ignore +
git ls-files --cached) should be left out of the 'to be added' list -
as ignored deletions are already left out; or refuse them by name
before the gates.

It will recur with every vendored tree (build/ is common in upstream
trees).

## Notes
(none)

## Original (Latin)
titulus: silva.commissio: via IGNORATA sed 'git add -f' iam in indice
-> 'git add' recusat POST portas omnes

corpus: 2026-10-15 quarta (bearssl T1, 659d0e38):
vendor/bearssl/build/.do_not_remove (arbor upstream; .gitignore
radicis 'build/' et upstream '/build/' eam ignorant) per 'git add -f'
in indice stabat; commissio viam in viis accepit et 'git add -- viae'
(silva.py ~3434) POST portas virides recusavit ('paths are ignored').
Elusum: via ex viis remota (commissio indicem TOTUM committit).
Remedium: viae iam in indice et ignoratae (git check-ignore + git
ls-files --cached) ab 'addendae' omittendae - ut deletae ignoratae iam
omittuntur; aut ante portas nominatim recusare. Recurret cum omni
arbore vendicata (build/ in arboribus upstream frequens).

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/silva.py:3974-3995 skips only paths that are
  deleted in the index and absent or ignored on disk; a path that is
  tracked, ignored and present is still passed to 'git add --' after
  the gates have run (_portas_currere at 3973).
  vendor/bearssl/build/.do_not_remove is still tracked (git ls-files).
  Not run: whether today's git refuses an explicitly named tracked
  but ignored path was not tested.
suggest: keep
