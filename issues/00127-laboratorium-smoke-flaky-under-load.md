<!-- issue 00127 | source: tabularium 01M0B7RJQPMD2QJDQ60YG5F9BQ | written 2026-12-15 -->
# laboratorium full smoke run: timing slips under load - a DIFFERENT file each time (0003, then 0014)

slug: laboratorium-smoke-flaky-under-load
tabularium id: 01M0B7RJQPMD2QJDQ60YG5F9BQ
kind: question (quaestio)
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-08-18   last event: 2026-08-18
tags: laboratorium, fumus, lapsus, onus
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

Twice now: in the full run (25-26 files, each opening a window) ONE file fails once, is always green alone, and green when the full run is repeated. 2026-08-18a: 0003. 2026-08-18b: 0014 (broken in the full run, green alone, green in the repeated full run).

A different file each time = not a single faulty test but a CLASS: shared resources under load (window creation/manus, wait timeouts). Suspects: CREDO_MANUS [a manus assertion macro] delays under system load, or no port/volume collisions (each has its own ports).

If it happens a third time: measure manus delays under load, or run the full runs serially and more slowly.

## Notes

(none)

## Original (Latin)

### titulus

laboratorium fumus totus: lapsus temporis sub onere - plica ALIA quaque vice (0003, deinde 0014)

### corpus

Bis iam: in cursu toto (25-26 plicae, quaeque fenestram aperit) plica UNA semel fallit, sola semper viridis et in cursu toto repetito viridis. 2026-08-18a: 0003. 2026-08-18b: 0014 (fracta in toto, viridis sola, viridis in toto repetito). Plica alia quaque vice = non probatio singula vitiosa sed CLASSIS: opes communes sub onere (generatio fenestrarum/manus, tempora exspectationis). Suspecta: morae CREDO_MANUS sub onere systematis, aut portus/volumen collisiones nullae (portus proprii). Si tertium accidet: morae manus sub onere metiendae, aut cursus toti seriatim lentius agendi.

## Audit (2026-12-15)

verdict: cannot tell
evidence: the laboratorium's experiment files (0003, 0014) are not in
  /home/claude/farant/rhubarb (find for a laboratorium directory found
  only project-specs/laboratorium-spec.md and natura/laboratorium.genera;
  the lab store is reached through silex, lib/silex.worklog.md
  ~line 502). No record of a third occurrence or of a load
  measurement found by grep in the worklogs. Related but not the
  same: lib/manus.worklog.md "2026-09-02 - deadlines per handle"
  reworked manus wait deadlines.
suggest: keep (or close if the full run has been green since; that
  needs the lab's own run history)
