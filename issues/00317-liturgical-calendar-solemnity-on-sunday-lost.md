<!-- issue 00317 | source: tabularium 01M4V0QWQ2A6CYS3RY04KC11SH | written 2026-12-15 -->
# calendarium_liturgicum: a solemnity falling on a Sunday in Ordinary Time is lost

slug: liturgical-calendar-solemnity-on-sunday-lost
tabularium id: 01M4V0QWQ2A6CYS3RY04KC11SH
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: (none)
within: (none)

## Description
(Written in English in the original.) Found 2026-10-13 (secunda [the
second worktree], kalendarium A2b test):
calendarium_obtinere_diem(2026-11-01) returns 'Dominica XXXI per Annum'
[31st Sunday in Ordinary Time], colour green (gradus V [rank 5]).
Nov 1 2026 is a Sunday; All Saints is a solemnity, which outranks
Sundays of Ordinary Time (and of Christmas Time) in the Table of
Liturgical Days; only Sundays of Advent, Lent and Easter outrank
solemnities.

The cause looks structural: GradusCelebrationis [the celebration rank
enum] puts GRADUS_DOMINICA (V) above GRADUS_SOLLEMNITAS (IV) for every
Sunday. The same class likely hits other solemnities falling on an
Ordinary Time Sunday (e.g. Sts Peter and Paul, Assumption; the
Immaculate Conception rules differ - check the table). The fix belongs
in lib/calendarium_liturgicum.c, with tests in probatio_calendarium.c
(rank by season, transfer rules). The kalendarium month view shows
whatever the library says.

## Notes
- 2026-10-13: Review done 2026-10-13 (background agent,
  probe-verified): 15 findings, including this one as a class (132
  dates 1970-2100), All Souls never shown, feasts of the Lord on
  Ordinary Time Sundays dropped, movable celebrations unused, no
  transfers, Holy Week colours, memorials taking privileged days.
  Report + probes: project-specs/liturgia-recensio/. Fran: the calendar
  is US; other calendars later; this becomes the next project after
  the calendar widget.

## Original (Latin)
titulus: calendarium_liturgicum: sollemnitas in dominica per annum perit

corpus: Found 2026-10-13 (secunda, kalendarium A2b test): calendarium_obtinere_diem(2026-11-01) returns 'Dominica XXXI per Annum', colour green (gradus V). Nov 1 2026 is a Sunday; All Saints is a solemnity, which outranks Sundays of Ordinary Time (and of Christmas Time) in the Table of Liturgical Days - only Sundays of Advent, Lent and Easter outrank solemnities. Cause looks structural: GradusCelebrationis puts GRADUS_DOMINICA (V) above GRADUS_SOLLEMNITAS (IV) for every Sunday. Same class likely hits other solemnities falling on an OT Sunday (e.g. Sts Peter and Paul, Assumption, Immaculate Conception rules differ - check the table). Fix belongs in lib/calendarium_liturgicum.c with tests in probatio_calendarium.c (rank by season, transfer rules). The kalendarium month view shows whatever the library says.

## Audit (2026-12-15)
verdict: already done
evidence: lib/calendarium_liturgicum.worklog.md '2026-10-15 -
  liturgia-plan L1: precedence by OrdoTabulae' (commit 2dcc48433):
  precedence now goes by a public OrdoTabulae rank (the Table of
  Liturgical Days, 1-13) instead of raw gradus, naming exactly this
  fault ('every Sunday swallowed every solemnity (RECENSIO F1)'); its
  2000-2040 sweep asserts 'a solemnity loses only to rank I-II'. L2-L5
  (a649d0ab9, 3ad502e79, 29edec92b, 229628a49) add the US proper,
  transfers, the USCCB sanctorale and obligation. The GRADUS_DOMINICA
  (V) / GRADUS_SOLLEMNITAS (IV) enum values remain
  (include/calendarium_liturgicum.h:54-55) but are now display kinds
  only. Read at dd41b2c2e, not run.
suggest: close
