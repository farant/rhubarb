<!-- issue 00156 | source: tabularium 01M1JF8ZMDFQMGD9FZ5HSYXRZZ | written 2026-12-15 -->
# lib/git: two named gaps — does not follow a '.git' file (worktree 'gitdir:'), does not read objects/info/alternates (clone -s)

slug: lib-git-worktree-and-alternates-gaps
tabularium id: 01M1JF8ZMDFQMGD9FZ5HSYXRZZ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-03   last event: 2026-09-29
tags: git, bibliotheca, umbra, lacuna
within: (none)
blocked by / blocks / follows / relates to: duplicated by (duplicat)
  "lib git: git_aperire cannot open a worktree — does not follow the
  '.git' file 'gitdir:'" (wanted, impletum = fulfilled)

## Description

Found 2026-09-02 in the pythonica snapshot shadow [the shadow clone
used by the test gates]:
(I) the house git library opens <root>/.git/HEAD as a path
(lib/git.c ~459) — in a git worktree '.git' is a file holding
'gitdir: <path>' -> repository not found, and the measurer silently
writes nothing;
(II) alternates (objects/info/alternates, clone -s) are not read ->
HEAD looks empty, and the diff calls the whole file ADDED (a false red
gate).

Both are worked around: a local clone (objects hardlinked) instead of
a worktree / shared clone. To do when another consumer (the daemon, a
tabularium action) has to read a copied repository: follow gitdir
(and commondir for refs/objects), add alternates as a chain of object
locations. Test: HEAD and a blob read through a worktree and through a
clone -s are the same as through the main repository.

## Notes

- 2026-09-05: HIT: 2026-09-04, again in ../rhubarb-briar (git worktree
  add) — probatio_git red in a cold build; duplicate item 01M1QEC86Y
  filed before the search (the duplicate guard saw it after the fact).
- 2026-09-29: 2026-09-28 part (I) DONE 059fe759: git_aperire follows a
  '.git' FILE ('gitdir: <path>', relative to the tree root; malformed
  -> NIHIL [null] without climbing, as git does) and reads 'commondir'
  (GitRepositorium.via_communis: objects, refs, packed-refs, config;
  HEAD and refs/bisect|worktree|rewritten stay per-worktree). Proven by
  synthetic worktrees in probatio_git and by a real cold worktree
  (tools/frigida_probare.sh, 14/14). Part (II) objects/info/alternates
  (clone -s) NOT done — remains open here.

## Original (Latin)

titulus: lib/git: duae lacunae nominatae - '.git' plagula (worktree: 'gitdir: via') non sequitur, objects/info/alternates (clone -s) non legit

corpus: Inventae 2026-09-02 in umbra photographica pythonicae: (I) bibliotheca git domus <radix>/.git/HEAD ut viam aperit (lib/git.c ~459) - in git worktree '.git' plagula est 'gitdir: <via>' -> repositorium non inventum, mensor tacite non scribit; (II) alternates (objects/info/alternates, clone -s) non leguntur -> HEAD vacuum videtur, differre -git plagulam totam ADDITAM dicit (porta rubra falsa). Ambae circumitae: clone localis (obiecta hardlinked) pro worktree/clone communi. Facere cum consumens alius (daemon, actio tabularii) repositorium copiatum legere debet: gitdir sequi (et commondir pro refs/objects), alternates ut catenam locorum obiectorum addere. Probatio: HEAD et blob per worktree et per clone -s idem ac per repositorium principale.

## Audit (2026-12-15)
verdict: partly done
evidence: part (I) is in lib/git.c (_gitdir_ex_plagula, lines
  449-517, reads 'gitdir: ' and commondir). Part (II): no mention of
  'alternates' or 'objects/info' in lib/git*.c (grep), so clone -s is
  still not read.
suggest: rewrite — retitle to the alternates gap alone
