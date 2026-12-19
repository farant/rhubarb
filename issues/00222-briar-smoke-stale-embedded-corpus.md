<!-- issue 00222 | source: tabularium 01M3A8VDNFAQZQN8KC5HD15R2M | written 2026-12-15 -->
# briar smoke test: rebake the embedded-corpus binaries, or name their staleness, before section XII

slug: briar-smoke-stale-embedded-corpus
tabularium id: 01M3A8VDNFAQZQN8KC5HD15R2M
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-24   last event: 2026-09-24
tags: briar, fumus, corpus, staleness
within: thistle files (region)
blocked by / blocks / follows / relates to: none

## Description
Title as filed: briar fumus [smoke test]: the binaries carrying an
embedded corpus (briar, briar-spectator, silex) - it should rebake them
itself or NAME the staleness before section XII.

Trap hit at least twice (briar.worklog.md Plant XIV lesson; 2026-09-24
commit of ba1dcc8f). After ANY lib/ mtime change (edit, plant restore,
even formator -scribere), tools/corpus_infixum.sh regenerates the
corpus only for the binary being rebuilt; bin/briar-spectator keeps the
previous stamp and fumus XII fails with 'pagina spectatoris et pagina
-html DIFFERUNT' [the viewer page and the -html page differ] - a red
for a reason unrelated to the change, costing a full owed-gate cycle
inside commissio [the commit tool].

Fix options: (a) briar_fumus.sh rebakes all three before XII; (b) XII
first compares the corpus stamps of both binaries and names
'spectator stalus: recoque' [viewer stale: rebake] instead of the
generic diff. (b) keeps the fumus a pure judge; a gate that NAMES beats
one that counts.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: briar fumus: binaria corpus infixum ferentia (briar, briar-spectator, silex) ipse recoquat aut staleness NOMINET ante XII

corpus: Trap hit at least twice (briar.worklog.md Plant XIV lesson; 2026-09-24 commit of ba1dcc8f). After ANY lib/ mtime change (edit, plant restore, even formator -scribere), tools/corpus_infixum.sh regenerates the corpus only for the binary being rebuilt; bin/briar-spectator keeps the previous stamp and fumus XII fails with 'pagina spectatoris et pagina -html DIFFERUNT' - a red for a reason unrelated to the change, costing a full owed-gate cycle inside commissio. Fix options: (a) briar_fumus.sh rebakes all three before XII; (b) XII first compares the corpus stamps of both binaries and names 'spectator stalus: recoque' instead of the generic diff. (b) keeps the fumus a pure judge; a gate that NAMES beats one that counts.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/briar_fumus.sh:438-455 (section XII) still compares
  the two pages with a bare cmp and fails with the generic
  'pagina spectatoris et pagina '-html' DIFFERUNT'; no corpus-stamp
  comparison and no rebake (no corpus_infixum call) in that script.
suggest: keep
