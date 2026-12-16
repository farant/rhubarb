<!-- issue 00514 | source: tabularium 01M5X9GZ6T5YX3620H2R8YJVE1 | written 2026-12-15 -->
# filum: several file functions fail to record what they read, so fabrica cannot see actions depend on it

slug: filum-functions-miss-read-records
tabularium id: 01M5X9GZ6T5YX3620H2R8YJVE1
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-27
tags: (none)
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Original title in English: "filum: filum_directorium_creare_si_necesse
does NOT record its existence stat - an already existing directory
leaves nothing in the read log (an action depending on it is invisible
to fabrica)".

Found 2026-10-26 (in the quinta worktree) while the <tolera> markers
[declared, tolerated gaps] for the pipeline itself were being written
(decision 01M5X98HV7A86SRCVMDPG24P17). In lib/filum.c,
filum_directorium_creare_si_necesse calls stat(via); if the directory
exists it returns VERUM (true) without calling lectiones_notare
[record a read in the trace]; only creation (through
filum_directorium_creare) records SCRIPSIT (wrote). The other filum
functions do record EXSTAT/ABSENS (exists/absent): filum_existit,
filum_status, filum_directorium_existit. Probable fix:
lectiones_notare(LECTIO_EXSTAT, via) when the directory exists (and
after an EEXIST race). This changes the traces [vestigia] of every
user (lib/filum.c -> almost every gate), so it should be its own
commit, not bundled with the toleris. A <tolera> names the gap today.

## Notes
- 2026-10-27: There are THREE read-recording gaps in filum (found the
  same way, 2026-10-26): (1) filum_directorium_creare_si_necesse stat,
  twice (above); (2) filum_directorium_creare_cum_modo does an
  existence stat (an existing directory -> the chmod is recorded as
  SCRIPSIT, but the existence itself is not); (3) MORE SERIOUS:
  filum_copiare does fopen(via_fons, "rb") and the copy's source is
  NEVER recorded (only the destination, SCRIPSIT) -> fabrica does not
  know the copy action depends on the source, so when the source
  changes the action is not stale. Fix: lectiones_notare(LECTIO_LEGIT,
  via_fons) after opening (ABSENS if it fails), and EXSTAT in (1) and
  (2). All the <tolera> markers name 'LACUNA ... …JVE1'. Its own commit
  (it changes the traces of every user).

## Original (Latin)
titulus: filum: filum_directorium_creare_si_necesse stat existentiae NON notat - directorium iam exstans = nihil in libro lectionum (actio ab eo pendens fabricae invisibilis)

corpus: Inventum 2026-10-26 (quinta) dum <tolera> canalis ipsius scribuntur (decretum 01M5X98HV7A86SRCVMDPG24P17). lib/filum.c filum_directorium_creare_si_necesse: stat(via) - si directorium exstat, VERUM redditur sine lectiones_notare; tantum creatio (per filum_directorium_creare) SCRIPSIT notat. Ceterae functiones filum EXSTAT/ABSENS notant (filum_existit, filum_status, filum_directorium_existit). Emendatio probabilis: lectiones_notare(LECTIO_EXSTAT, via) cum exstat (et post concursum EEXIST). Mutat vestigia omnium usorum (lib/filum.c -> portae fere omnes) - commissio sua, non cum toleris. <tolera> hodie lacunam nominat.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/filum.c still carries the three named gaps: filum_copiare
  opens the source with no read recorded (tolera 'LACUNA: fons copiae
  non notatur (parcum ...2R8YJVE1)' at line 1358, fopen at 1360, only
  the destination SCRIPSIT at 1372); filum_directorium_creare_si_necesse
  (lines 1482, 1502) and filum_directorium_creare_cum_modo (line 1527)
  carry 'LACUNA: exstans non notatur (parcum ...2R8YJVE1)'.
suggest: keep
