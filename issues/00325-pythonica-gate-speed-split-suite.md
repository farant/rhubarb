<!-- issue 00325 | source: tabularium 01M4WJ62GAEFWANDS78KPRYJ22 | written 2026-12-15 -->
# The pythonica gate takes about 7.5 min (the dearest gate): measure, then cheapen the fake-commit fixtures and split the suite into a parallel composite

slug: pythonica-gate-speed-split-suite
tabularium id: 01M4WJ62GAEFWANDS78KPRYJ22
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-14   last event: 2026-10-14
tags: pythonica, perficientia, portae, analytica
within: "merge budget: cut the time of merging into main by many small
  interventions (one thread first)" (parcum [parked work], parcatum =
  parked)

## Description
Measured through the analytica [analytics] queries (2026-10-14, quinta
[the fifth worktree]): porta:pythonica [the Python gate] median 443 s,
maximum 501 s (n=2) - the dearest gate of all (silva 160, aedilis 125).
Fran: 'optimizing pythonica tests might be worthwhile'. The suite is
ONE Python plagula [source file], without sections: the annales [run
annals] see only the whole of it.

Steps: (1) MEASURE before changing - time per test group, or cProfile
once (suspects, not verified: a dozen-plus fake commits with real
phases - the formatter, the lint oratio/vocabula.sh refreshing its
index, git; commissio_umbra [shadow commit] clones; house binaries
called again). (2) cheap fixtures: fake the lint in tests that do not
test the lint (as fabrica is already faked), a shared shadow clone.
(3) split the suite into several plagulae = members of the composite
probationes_pythonica: reuse helps little (nearly all depend on
silva.py), but fabrica runs members IN PARALLEL (~7.5 -> ~1.5-2 min
estimated, not measured), and time per group comes free in the annales.
After analytica (T5-T7), as a slice of its own.

## Notes
- 2026-10-14: MEASURED 2026-10-14 (analytica T6a, groups
  pythonica#<grex> in the annales, query 'sectiones titulus=pythonica'):
  total about 400 s over 57 groups; THREE groups are half: pondera.py,
  the generator of the decider's weight table (T38 b), 76 s; umbra:
  receptum sigillo ligatum [shadow: receipt bound to a hash] 58 s;
  portae debitae: commissio addit et currit (FICTA) [owed gates: the
  commit adds and runs (FAKE)] 57 s; then fracturae [breakages] 27 s,
  probatio_currere 18 s, Prosa 16.5 s, photographia [snapshot] 13 s,
  Prosa.sententia/oraculum md/Refactio 11-12 s; the other 47 about
  60 s. Order of work: (1) pondera.py in a small fixture, (2) umbra: a
  shared clone or a minimal tree, (3) fake the lint in fake commits
  where the lint is not under test - estimate ~7 -> ~3 min before
  parallelism (not measured). n=1: measure again after the change
  ('tendentia' [trend] / 'sectiones').
- 2026-10-14: Night of 2026-10-14 (quinta): 400 s -> 158 s. 0914b499:
  oratio/oraculum.sh out of its closure (excubitor [the watcher] 13 s
  per call) - group pondera.py 69 -> 7.6 s. 2997c09c: the snapshot LINKS
  rather than clones the store build/aedilis/obiecta (13.4 -> 4.9 s per
  clone); group portae debitae FICTA without a real fabrica judgement
  and without the snapshot (58 -> 4 s); umbra 56 -> 17 s; fracturae 32
  -> 8.7 s. Remainder: all groups now under 17 s; splitting into a
  parallel composite not tried.

## Original (Latin)
titulus: porta pythonica ~7.5 min (porta carissima): metiri, deinde fixturas commissionis fictae vilescere et suitam in compositum parallelum findere

corpus: Mensuratum per quaestiones analyticae (2026-10-14, quinta): porta:pythonica mediana 443 s, maxima 501 s (n=2) - porta carissima omnium (silva 160, aedilis 125). Franus: 'optimizing pythonica tests might be worthwhile'. Suita = plagula Pythonica UNA, sine sectionibus: annales eam solum totam vident. Gradus: (1) METIRI ante mutationem - tempus per gregem probationum aut cProfile semel (suspecta non verificata: commissiones fictae duodecim+ cum phasibus veris - formator, lint oratio/vocabula.sh indicem refovens, git; commissio_umbra clones; binaria domus iterum vocata). (2) fixturae viles: lint in probationibus quae lint non probant fingere (ut fabrica iam ficta est), clonem umbrae communem. (3) suitam in plagulas plures findere = membra compositi probationes_pythonica: reusus parum adiuvat (fere omnia silva.py pendent) sed fabrica membra PARALLELE currit (~7.5 -> ~1.5-2 min aestimatum, non mensuratum) et tempus per gregem in annalibus gratis. Post analyticam (T5-T7), slice propria.

## Audit (2026-12-15)
verdict: partly done
evidence: the ticket's own notes record 400 s -> 158 s (2026-10-14).
  pythonica/pythonica.worklog.md '2026-10-23 - pythonica split: pura
  (probatio_silva.py) + arboris (probatio_silva_arboris.py)': the suite
  is now two gates (pura 197 s + arboris 72 s as measured there),
  'Option 1 of the composite discussion (desideratum …VXWK8: the real
  fabrica migration comes later)'. A parallel composite of many members
  was not built. Read at dd41b2c2e, not run.
suggest: close (measure and cheapen are done and the split happened;
  the remaining parallel-composite idea belongs to desideratum
  …VXWK8)
