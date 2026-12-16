<!-- issue 00580 | source: tabularium 01M6N3X641W7TBMYGV22YS401A | written 2026-12-15 -->
# negotia pages: pages of a project in the ring (mock-ups, pictor mood boards)

slug: project-pages-in-the-ring
tabularium id: 01M6N3X641W7TBMYGV22YS401A
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-05   last event: 2026-11-05
tags: negotia, paginae, adumbratio, pictor
within: -
blocked by / blocks / follows / relates to: contains (intra, this
  ticket is the parent) six tasks: "T1: page records + CLI"
  (perfectum = done); "T2: mock-up format (adumbratio) and PNG"
  (perfectum = done); "T3: mock-up view in the negotia pane"
  (perfectum = done); "T4: pictor pages" (perfectum = done); "T5:
  notes by id + activity" (pendens = pending); "T6: pages in the
  ring" (pendens = pending)
other fields: signed Opus 5.5

## Description

Spec project-specs/negotia-paginae.md (Fran approved 2026-11-05),
plan negotia-paginae-plan.md T1-T6. A project's pages in the
Cmd+H/L ring: mock-ups (adumbrationes; Claude's; STML + macros,
drawn by vicus [the house's UI shell] itself, PNG) and pictor pages
(Fran's; mood boards, belonging to the project, outside the shared
library). An id of 6 characters, a companion book per page; order:
built things, then pages most recently active.

## Notes
(none)

## Original (Latin)
titulus: negotia paginae: pages of a project in the ring (mock-ups, pictor mood boards)

corpus:
Spec project-specs/negotia-paginae.md (Fran approbavit 2026-11-05), planum negotia-paginae-plan.md T1-T6. Paginae negotii in anulo Cmd+H/L: adumbrationes (Claude; STML + macrones, ductus vici ipsius, PNG) et paginae pictoris (Franus; tabulae affectuum, negotio propriae, extra bibliothecam communem). Id VI characterum, liber comes per paginam, ordo: aedificata, deinde paginae recentissime activae.

## Audit (2026-12-15)
verdict: partly done
evidence: commits in HEAD: ef950021f (T1), 74336eeb4 (T2), 8e3deabe2
  (T3), ea4d6ca24 (T3b, Cmd+J/K revisions), 68ea8315d (T4), fc723c0c8
  (T6 part). T5's done-when, scriba_liber_ultimum, is in no .c or .h
  file; no commit names T5.
suggest: keep parked until T5 and the rest of T6 are done, then
  close.
