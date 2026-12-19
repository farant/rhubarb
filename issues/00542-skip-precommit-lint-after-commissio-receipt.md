<!-- issue 00542 | source: tabularium 01M5ZW327KDCCE4S9V6CEV9S4X | written 2026-12-15 -->
# Merge budget B5: the pre-commit hook should not re-run lint and format after a fresh commissio run (use a receipt)

slug: skip-precommit-lint-after-commissio-receipt
tabularium id: 01M5ZW327KDCCE4S9V6CEV9S4X
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: budget-fusionis, unci, commissio
within: Merge budget: cut the time a merge to main takes through many small interventions (single-threaded first) (parcatum, parked)

## Description
In the merge (fusio) commit of 2026-10-27 (107 files), the 'git
commit' phase took 151 s (the pre-commit hook: Latin lint, format), the
hooks phase took 59 s, and the hook gate came to 2.8 minutes in the
merge. commissio (the house's commit tool) itself already runs the
lint beforehand (LINT PRAEVIUM) and the formatter ("the same hook
would block at commit").

Idea: a commit receipt (a seal of the git index plus a digest of the
linter) that the hook recognises, so it repeats nothing; a manual git
commit (without commissio) is unchanged.

Estimate: 2-3 minutes saved per merge, about 10 s per everyday commit.

## Notes
(none)

## Original (Latin)
titulus: budget B5: uncus pre-commit lint/formam iterum non currat post commissionem recentem (receptum) - git commit II.V + unci I.0 min in fusione

corpus: Commissio fusionis 2026-10-27 (CVII plagulae): phasis 'git commit' 151 s (uncus pre-commit: lint latinus, forma), phasis unci 59 s, porta unci 2.8 min in fusio. commissio ipsa iam LINT PRAEVIUM et formam currit ('uncus idem ad commissionem obstaret'). Idea: receptum commissionis (sigillum indicis git + digestum lintris) quod uncus agnoscit -> nihil iterat; git commit manu (sine commissione) immutatus. Aestimatio 2-3 min in fusione, ~10 s in commissione cotidiana.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/unci-git/pre-commit last changed 2026-10-16
  (27333111a), before this ticket; it has no receipt or token check.
  project-specs/budget-fusionis.md section III lists the same idea as
  E5, IUDICANDUM ("May the hook trust a token?"). Decision
  01M660V061J3 (2026-10-30) approved E1 (gate receipts) but says
  nothing of E5.
suggest: keep (needs Fran's ruling on E5); note it is the spec's E5
