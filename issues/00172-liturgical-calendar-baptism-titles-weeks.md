<!-- issue 00172 | source: tabularium 01M2C6QN6M99RWPCW0GXQ6S96K | written 2026-12-15 -->
# calendarium_liturgicum: unfixed note — Baptism on Monday when Epiphany is Sunday, titles of movable solemnities, Christmas-season weeks

slug: liturgical-calendar-baptism-titles-weeks
tabularium id: 01M2C6QN6M99RWPCW0GXQ6S96K
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-13   last event: 2026-09-13
tags: calendarium, liturgia, kalendarium
within: (none)
blocked by / blocks / follows / relates to: (none)
anchored to: symbol computare_anchorae, symbol
  calendarium_formare_titulum, lib/calendarium_liturgicum.worklog.md

## Description

Found 2026-09-12 by reading lib/calendarium_liturgicum.c (see
lib/calendarium_liturgicum.worklog.md, first note).
(1) computare_anchorae fixes Epiphany on 6 Jan, but if 6 Jan is a
Sunday it moves the Baptism to Monday 7 Jan — the rule of nations that
transfer Epiphany to a Sunday, applied to a calendar that does not
transfer it; universally the Baptism would be Sunday 13 Jan (2030,
2036).
(2) the day's title never names a movable feast: Christ the King is
'Dominica XXXIV per Annum' [34th Sunday in Ordinary Time], Palm Sunday
'Dominica VI Quadragesimae' [6th Sunday of Lent] — only a sanctoral
entry >= FESTUM [feast rank] changes the title.
(3) all days of the Christmas season are week 1.
None of this is in probatio_calendarium.c.

## Notes

(none)

## Original (Latin)

titulus: calendarium_liturgicum: nota non emendata - Baptisma feria II cum Epiphania dominica, tituli sollemnitatum mobilium, hebdomadae Nativitatis

corpus: Inventa 2026-09-12 legendo lib/calendarium_liturgicum.c (vide lib/calendarium_liturgicum.worklog.md, nota prima). (1) computare_anchorae Epiphaniam VI Ian figit, sed si VI Ian dominica est Baptisma in feriam II VII Ian movet - regula nationum quae Epiphaniam in dominicam transferunt, calendario quod non transfert applicata; universaliter Baptisma esset dominica XIII Ian (2030, 2036). (2) titulus diei festum mobile numquam nominat: Christus Rex 'Dominica XXXIV per Annum', Dominica in Palmis 'Dominica VI Quadragesimae' - solum sanctorale >= FESTUM titulum mutat. (3) omnes dies Temporis Nativitatis hebdomada I. Nihil horum in probatio_calendarium.c.

## Audit (2026-12-15)
verdict: partly done
evidence: (1) changed: lib/calendarium_liturgicum.c:138-149 now puts
  Epiphany (USA) on the Sunday between 2 and 8 Jan, and the Baptism on
  the following Sunday, or the Monday when Epiphany falls on 7 or 8 Jan.
  Its comment cites this finding ("F8: olim Epiphania 6 Ian fixa ...
  etiam calendario generali falsum" [formerly Epiphany fixed on 6 Jan
  ... wrong even for the general calendar]). (2) still open:
  kalendarium.thistle:1177 "Christ the King reads *Dominica XXXIV per
  Annum*". (3) still open: calendarium_liturgicum.c:455-458
  TEMPUS_NATIVITATIS sets info.hebdomada = I for every day.
suggest: rewrite to (2) and (3)
