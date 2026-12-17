<!-- issue 00536 | source: tabularium 01M5ZT11BHENTM1K9XCM5J3KS9 | written 2026-12-15 -->
# mensor quaestio facta: query facts (measurements attached to a parent run) by title, with statistics, per composite, with the parent run's title

slug: mensor-query-facts-by-title
tabularium id: 01M5ZT11BHENTM1K9XCM5J3KS9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: mensor, analytica, fabrica-8, facta
within: merge budget: cut merge time on main through many small
  interventions (single thread first) (parcum, parcatum = parked)
blocked by / blocks / follows / relates to: (none)

## Description
2026-10-27 (fabrica-plan-8): the facts fabrica.photographia /
fabrica.secuta / fabrica.umbra_discordia are written per member run,
but 'mensor quaestio' [the measurement tool's query command] only
queries CURSUS (runs) (facts only through 'graves', I believe from
memory). The answer to Fran ("how about analytics?") needed raw SQL on
~/.rhubarb/mensurae.volumen (acts of genus 'mensura', data TSV: id,
sessio, parens, titulus, valor, unitas, momentum [id, session, parent,
title, value, unit, time]; a join with the 'cursus' acts for the
member's title). Wanted: 'mensor quaestio facta titulus=X
[praefixum=compositum] [post=]' -> n, median, p90, sum; and per member
(the parent run's title) - e.g. named shadow discrepancies > 0. First
measurement: 377 runs, ambulatio [walk] median 602 ms; 133 compared,
secuta [followed] median 50 ms, discrepancies 0.

## Notes
(none)

## Original (Latin)
titulus: mensor quaestio facta: facta (mensurae parenti adhaerentes) per titulum quaerere - statistica, per compositum, cum titulo cursus parentis

corpus: 2026-10-27 (fabrica-plan-8): facta fabrica.photographia / fabrica.secuta / fabrica.umbra_discordia per cursum membri scribuntur, sed 'mensor quaestio' solum CURSUS quaerit (facta tantum per 'graves', memoria credo). Responsum Frano ('quomodo analytica?') SQL crudum in ~/.rhubarb/mensurae.volumen poscebat (acta genus 'mensura', datum TSV: id, sessio, parens, titulus, valor, unitas, momentum; iunctio cum actis 'cursus' pro titulo membri). Desideratum: 'mensor quaestio facta titulus=X [praefixum=compositum] [post=]' -> n, mediana, p90, summa; et per membrum (titulus cursus parentis) - e.g. discordiae umbrae > 0 nominatae. Mensura prima: CCCLXXVII cursus, ambulatio mediana 602 ms; CXXXIII collati, secuta mediana 50 ms, discordiae 0.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/mensor.c 'quaestio' names are acta, cohortes,
  commissiones, currentes, discus, filii, fracta, fusio, graves,
  historia, iudicia, lentescentes, numquam, sectiones, statistica,
  summa, tendentia, ultimum - no 'facta'. 'statistica' (line 3258;
  help at 2810 "per titulum: n, mediana, max, fracti") works over runs
  (cursus_quaerere_statistica), not over facts attached to a parent.
suggest: keep
