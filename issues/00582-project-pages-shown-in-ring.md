<!-- issue 00582 | source: tabularium 01M6N3Y3C3H42GK093JBAV96K7 | written 2026-12-15 -->
# negotia pages T6: pages in the ring

slug: project-pages-shown-in-ring
tabularium id: 01M6N3Y3C3H42GK093JBAV96K7
kind: task
status: pendens (pending)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-05   last event: 2026-11-06
tags: (none)
within: "negotia pages: pages of a project in the ring (mock-ups,
  pictor mood boards)" (parcum, parcatum = parked)
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

Done when = the ring: built things, then pages by activity (actum
[last act], notes, pictor); refreshed while the project is open; a
live test with Fran. Anchor: project-specs/negotia-paginae-plan.md
Task 6.

## Notes
- 2026-11-06: Part I committed fc723c0c8 (2026-11-06): mock-up pages
  in the Cmd+H/L ring, most recent first; the anulus_negotii system
  refreshes the active tab's ring. Remaining: pictor (after T4), notes
  (after T5), activity = the maximum over page/notes/pictor, the live
  test, phase-log.

## Original (Latin)
titulus: negotia paginae T6: pages in the ring

corpus:
Perfectum = anulus: aedificata, deinde paginae per activitatem (actum, notae, pictor); renovatio dum negotium apertum; probatio viva cum Frano. Ancora: project-specs/negotia-paginae-plan.md Task 6.

## Audit (2026-12-15)
verdict: partly done
evidence: fc723c0c8 (mock-up pages in the ring) is in HEAD, and after
  T4 (68ea8315d) the ring builder in lib/vicus_applicatio.c (~5757-
  5785) also takes pictor pages, ordered by pictor_documentum_ultimum.
  Notes activity is missing because T5 is not built; the live test
  with Fran and the phase-log were not found.
suggest: rewrite - remaining = notes in the activity order (after T5)
  and the live test.
