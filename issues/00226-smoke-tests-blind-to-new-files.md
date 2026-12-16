<!-- issue 00226 | source: tabularium 01M3BAEC2FPY7JQX3VVWS2XDXX | written 2026-12-15 -->
# vexilla_fumus (and other 'git ls-files' smoke tests) cannot see NEW files in the commit that adds them

slug: smoke-tests-blind-to-new-files
tabularium id: 01M3BAEC2FPY7JQX3VVWS2XDXX
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-25   last event: 2026-11-02
tags: porta, caecitas, vexilla
within: automatic calculation of relevant tests (region)
blocked by / blocks / follows / relates to: relates to (cognatum):
  "vocabula lint: untracked files must be judged before commit
  (quaere.sh by hand fails)" (wanted, impletum = fulfilled)

## Description
Title as filed: vexilla_fumus [the compiler-flags smoke test] (and the
smoke tests using 'git ls-files') do not see NEW files in their birth
commit - the gate turns red after the commit.

Found in phase V T6b (2026-09-25): silva/materia_substratum.sh (T6a,
ce8ac9c9) named GCC_FLAGS without vexilla.sh [the shared flags script].
The vexilla gate was GREEN in the T6a commit, because rule III is
written to read through 'git ls-files *.sh' - a file not yet indexed is
invisible. The following commit (T6b, in no way connected with it)
turned red. So the gate never catches the fault of a NEW file in its
own commit, but later breaks someone else's commit. Probable remedy:
smoke tests over 'git ls-files' should also read the commit's paths
(silva.commissio knows them) or 'git ls-files --others
--exclude-standard'; or portae_debitae [owed gates] should hand the new
path explicitly to the smoke test. Look for other smoke tests of the
same form (grep 'git ls-files' in tools/*fumus*.sh).

Signed: Opus 5.5.

## Notes
- 2026-10-16: (fifth session, U5 exploration): still alive.
  tools/vexilla_fumus.sh:36/40/61 and tools/diagnostica_fumus.sh:42 use
  'git ls-files *.sh' (tracked files only) + manual exclusion
  ('grep -v /fixa/', 'grep -v ^probationes/fixa/crusta/'). Remedy now
  at hand: tools/iudex_unitatum.sh IUDEX [the units judge] (seam
  'git ls-files -co --exclude-standard' = new files too) with a judge in
  unitates.stml - the birth blindness and the exclusion index fall
  together (U4 form). The diagnostica_materiae judge already exists;
  the vexilla judge is still to be written.
- 2026-11-02: ICTUS [hit]: 2026-11-02 fifth session: a gesta commit (E3)
  added tools/nexus_probationis.sh (a comment naming the flags table);
  vexilla green because untracked; the next commit (officina) red.
  Local remedy: comment changed (85629289).

## Original (Latin)
titulus: vexilla_fumus (et fumi 'git ls-files') plagulas NOVAS in commissione natali non vident - porta post commissionem rubet

corpus: Inventum phasis V T6b (2026-09-25): silva/materia_substratum.sh (T6a, ce8ac9c9) GCC_FLAGS nominabat sine vexilla.sh. Porta vexilla in commissione T6a VIRIDIS erat, quia regula III scripta per 'git ls-files *.sh' legit - plagula nondum indicata invisibilis. Commissio sequens (T6b, nullo modo cum ea coniuncta) rubuit. Ergo porta vitium plagulae NOVAE in commissione eius numquam capit, sed commissionem alienam postea frangit. Remedium probabile: fumi super 'git ls-files' etiam viae commissionis (silva.commissio eas scit) aut 'git ls-files --others --exclude-standard' legant; aut portae_debitae viam novam fumo explicite tradant. Quaere alios fumos eadem forma (grep 'git ls-files' in tools/*fumus*.sh).

## Audit (2026-12-15)
verdict: still valid
evidence: tools/vexilla_fumus.sh:55 and :59 (rule III, 'omne scriptum
  cum GCC_FLAGS vexilla.sh fontat') still read `git ls-files '*.sh'`
  (tracked files only); tools/diagnostica_fumus.sh:42 the same. Rule
  VI at :82 does go through tools/iudex_unitatum.sh, but still feeds
  it from `git ls-files '*.sh'`. The vexilla judge the 2026-10-16
  note calls for is not wired into rule III.
suggest: keep (refresh the line numbers)
