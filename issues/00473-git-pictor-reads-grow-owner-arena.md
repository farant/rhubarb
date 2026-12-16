<!-- issue 00473 | source: tabularium 01M5DWCWHCV4Q1Q8Z8767WTA47 | written 2026-12-15 -->
# git + pictor: read functions grow the owner's arena

slug: git-pictor-reads-grow-owner-arena
tabularium id: 01M5DWCWHCV4Q1Q8Z8767WTA47
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: credo, examen-94, git, pictor, arena, audit-fix
links: none

## Description

git + pictor: reads grow the owner's arena (repositorium->piscina,
pf->doc->piscina).

Found by examen 94 PROFUNDUM [the deep form of silva's lint rule 94]
(the credo fixture read-only rule, quinta 10-20). Pure read functions
allocate scratch memory in the OWNER's arena, not the caller's:
git_commissum_legere / git_massam_per_viam / git_ref_resolvere /
git_sha_per_viam / git_arbores_differre / git_obiectum_legere /
git_arborem_legere allocate in repositorium->piscina (lib/git.c ~1217,
1341, 1579...) even when the caller passes its own piscina [arena];
pictor_imago_fons -> pictor_documentum_sigillum_hex(pf->doc,
pf->doc->piscina) and delineare_mandata(ctx->pf) do the same against
the document arena. Consequences: (1) every credo section that reads a
git object grows the suite fixture's arena (state changes across
sections; not counted as section memory, never freed between
sections); (2) a long-running app reading many objects grows the
repository arena forever. Results stay deterministic so tests pass.
Fix (audit-fix territory, Fran's OK): scratch into the caller's
piscina; then the read functions can take constans GitRepositorium* /
constans PictorFons* [const pointers] and the tolerations in
probationes/probatio_git.c (27 sites) and
probationes/probatio_pictor_figurae.c (3) go away - a tolera
[tolerate] that absorbs nothing turns IRRITUM [void], so removing them
is forced once the API is const.

## Notes

(none)

## Original (Latin)

titulus: git + pictor: lectiones arenam possessoris crescunt (repositorium->piscina, pf->doc->piscina)

corpus: Found by examen 94 PROFUNDUM (credo fixture read-only rule, quinta 10-20). Pure read functions allocate scratch memory in the OWNER's arena, not the caller's: git_commissum_legere / git_massam_per_viam / git_ref_resolvere / git_sha_per_viam / git_arbores_differre / git_obiectum_legere / git_arborem_legere allocate in repositorium->piscina (lib/git.c ~1217, 1341, 1579...) even when the caller passes its own piscina; pictor_imago_fons -> pictor_documentum_sigillum_hex(pf->doc, pf->doc->piscina) and delineare_mandata(ctx->pf) the same against the document arena. Consequences: (1) every credo section that reads a git object grows the suite fixture's arena (state changes across sections; not counted as section memory, never freed between sections); (2) a long-running app reading many objects grows the repository arena forever. Results stay deterministic so tests pass. Fix (audit-fix territory, Fran's OK): scratch into the caller's piscina; then the read functions can take constans GitRepositorium* / constans PictorFons* and the tolerations in probationes/probatio_git.c (27 sites) and probationes/probatio_pictor_figurae.c (3) go away - a tolera that absorbs nothing turns IRRITUM, so removing them is forced once the API is const.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/git.c still allocates in repositorium->piscina inside
  read functions (lines 1219, 1230, 1343, 1357, 1361, 1369, 1375; 19
  uses in all); git_obiectum_legere (1199) and git_commissum_legere
  (1818) still take a non-const GitRepositorium*. 'tolera' still
  appears 29 times in probationes/probatio_git.c and 3 in
  probationes/probatio_pictor_figurae.c. pictor side not re-read.
suggest: keep
