<!-- issue 00274 | source: tabularium 01M4A872YWS2MDPQYS45ZF654M | written 2026-12-15 -->
# probatio_git should test against a fixed committed repository, not the live one

slug: git-test-against-fixed-repository
tabularium id: 01M4A872YWS2MDPQYS45ZF654M
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: fabrica, git, probationes, porta-aedilis
within: fabrica slice 5: gates as verdicts - common granularity first (causes, enumerations, silva.py outside), then aedilis, fabrica, generata, oratio, pythonica (clausum, closed)

## Description
Finding of fabrica-5 T5b (2026-10-06): probatio_git reads
git_aperire(".") - HEAD, refs, packs, HEAD~40, fixed old commits
(d4a89dd, 4aafde9). An honest key would invalidate it on every commit;
so porta_aedilis derives it, builds it, compares it but does NOT run it
(REPOSITORIUM_VIVUM_LISTA [live-repository list] in
tools/aedilis_porta.sh; Fran); the root runs it. Proposal: a small
fixed repository (packed objects under probationes/fixa/git/) so the
test does not depend on HEAD and can be run in the aedilis gate again.

## Notes
(none)

## Original (Latin)
titulus: probatio_git contra repositorium fixum commissum, non repositorium vivum

corpus: Inventum fabrica-5 T5b (2026-10-06): probatio_git git_aperire(".") legit - HEAD, refs, sarcinae, HEAD~40, commissiones veteres fixae (d4a89dd, 4aafde9). Clavis honesta eam omni commissione irritam facit; ergo porta_aedilis eam derivat, struit, confert sed NON currit (REPOSITORIUM_VIVUM_LISTA in tools/aedilis_porta.sh; Fran); radix eam currit. Propositum: repositorium parvum fixum (obiecta sarcinata sub probationes/fixa/git/) ut probatio ab HEAD non pendeat et in porta aedilis iterum curri possit.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: REPOSITORIUM_VIVUM_LISTA no longer exists in tools/ (grep
  finds nothing); tools/aedilis_porta.sh:10-13 says tests no longer
  run in this gate and hand lists ('repositorium vivum') became
  capability annotations; probationes/probatio_git.c:18 `<aedilis
  facultas="repositorium"/>`. The test still opens the live
  repository: probatio_git.c:125 `git_aperire(c->piscina, ".")`. No
  probationes/fixa/git/ exists.
suggest: rewrite: drop the aedilis-gate detail; ask for a fixed packed
  repository under probationes/fixa/git/ so the 'repositorium'
  capability can be dropped
