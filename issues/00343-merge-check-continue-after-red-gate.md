<!-- issue 00343 | source: tabularium 01M51740MW65NDPH0GF9CECATG | written 2026-12-15 -->
# Merge time vs commit time: fusio_probare should CONTINUE after a red gate and name everything broken at once

slug: merge-check-continue-after-red-gate
tabularium id: 01M51740MW65NDPH0GF9CECATG
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: fusio, commissio, portae, silva
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Fran 2026-10-15 (worktree quarta, the tls-bearssl merge): the commit
and fusio_probare [the merge check] have the same rule - prejudgements
together, the FIRST broken test STOPS (ordered by kind and cost; commit
cycle II T5). For a commit (short time, few gates, cheap ones first)
that is right: red, quickly. For a merge (about 50 min, 40+ gates, then
cold) stopping means a whole cycle lost for each single defect.

Today: run I examen-corpus (vendor/ in percursus, R29) -> commit of the
silex-semen fix (include '../vendor/', R30) -> run II officina (pinna
imago.c, a consequence of R29, R31) - the first two would have shown
up together in one continuing run.

WANTED: different TIME semantics - commit 'stop' (as now), merge
'continue': all due gates run even after a red one, and a final table
(gate, verdict, logs, candidate commits for bisection) is printed once;
cold only if all are green (or by option).

Place: pythonica/silva.py fusio_probare (and _portas_currere / the rule
'the first broken test stops') - option pergere=True [continue] as the
default for merges.

Take care: gates that depend on earlier ones (prejudgements) still
stop; keep the live receipts as now.

Also useful: a preview of 'vendor-sensitive gates' before the long run
(tools/portae_debitae.sh -ramus).

## Notes
(none)

## Original (Latin)
titulus: tempus fusionis vs tempus commissionis: fusio_probare PERGIT
post portam rubram et omnia fracta simul nominat

corpus: Franus 2026-10-15 (quarta, fusio tls-bearssl): commissio et
fusio_probare eandem regulam habent - praeiudicia simul, probatio
PRIMA fracta SISTIT (ordo per genus et sumptum, circulus commissionis
II T5). Pro commissione (tempus breve, portae paucae, viles primum) id
rectum est: rubrum celeriter. Pro fusione (~50 min, 40+ portae, deinde
frigida) sistere = cyclus integer perditus per singulum vitium. Hodie:
cursus I examen-corpus (vendor/ in percursu, R29) -> commissio remedii
silex-semen (inclusio '../vendor/', R30) -> cursus II officina (pinna
imago.c, consequentia R29, R31) - duo priora uno cursu pergenti simul
apparuissent. DESIDERATUM: semantica TEMPORIS diversa - commissio
'sistere' (ut nunc), fusio 'pergere': omnes portae debitae currunt
etiam post rubram, tabula finalis (porta, verdictum, acta, commissiones
candidatae bisectionis) semel impressa; frigida tantum si omnes virides
(aut optio). Locus: pythonica/silva.py fusio_probare (et
_portas_currere / regula 'probatio prima fracta sistit') - optio
pergere=True ordinaria pro fusione. Cavendum: portae a prioribus
pendentes (praeiudicia) adhuc sistunt; recepta viva servari ut nunc.
Etiam utile: praevisio 'portae vendor-sensitivae' ante cursum longum
(tools/portae_debitae.sh -ramus).

## Audit (2026-12-15)
verdict: already done
evidence: pythonica/silva.py:3756-3766, _portas_currere(...,
  pergere=False), whose docstring cites "TEMPUS FUSIONIS (desideratum
  …CECATG, Franus 2026-10-15)": with pergere all tests run after a red
  one and the broken ones are named together (PortaeFractae, 3745);
  prejudgements still stop. fusio_probare (4141) calls it with
  pergere=True (4187) and prints one table, each broken gate with its
  log and bisection candidates ('FUSIO RUBRA: %d ex %d portis fractae
  (omnes cursae; frigida NON cursa, debita servata)', 4188-4199).
  tools/portae_debitae.sh -ramus exists.
suggest: close
