<!-- issue 00568 | source: tabularium 01M6F4RV64T479TG47AHF582FH | written 2026-12-15 -->
# lib/git: a light HEAD resolver (without pack indexes) so that aedilis does not call git

slug: lightweight-git-head-resolver
tabularium id: 01M6F4RV64T479TG47AHF582FH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-02   last event: 2026-11-02
tags: git, aedilis, budget-fusionis
anchored to: lib/git.c, tools/aedilis.c

## Description
J6 (d64c97ba) gave a commit via AEDILIS_COMMISSUM and a per-process
memo (48 -> 7 ms per derivation). What remains: aedilis (the build-
steward tool), when the environment does not supply it, calls git
rev-parse once. git_aperire (open repository) reads ALL the pack
indexes at once (perhaps costlier than forking git).

Proposal: git_caput_resolvere(via, sha_exitus) (resolve HEAD: path,
output sha), or a git_aperire that is lazy about packs; HEAD ->
refs/heads/X -> loose or packed-refs; the worktree's commondir; a test
in probatio_git (loose, packed, worktree); a fixed 8-hex sha. Fran
2026-11-02: 'if its helpful to expand the functionality of our own git
library we always can too'.

## Notes
(none)

## Original (Latin)
titulus: lib/git: resolutor CAPITIS levis (sine indicibus sarcinarum) ut aedilis git non vocet

corpus: J6 (d64c97ba) commissum per AEDILIS_COMMISSUM + memoriam per processum dedit (48 -> 7 ms per derivationem). Reliquum: aedilis sine ambitu git rev-parse semel vocat. git_aperire indices sarcinarum OMNES statim legit (sumptus fortasse maior quam furca git). Propositum: git_caput_resolvere(via, sha_exitus) aut git_aperire pigre in sarcinas; HEAD -> refs/heads/X -> laxum aut packed-refs; commondir arboris operis; probatio in probatio_git (laxum, compactum, arbor operis); sha VIII hex fixa. Franus 2026-11-02: 'if its helpful to expand the functionality of our own git library we always can too'.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/aedilis.c:228-240, _commissum_ex_git, still runs
  system("git rev-parse --short HEAD > ..."); no git_caput_resolvere or
  similar in lib/git.c or include/git.h.
suggest: keep
