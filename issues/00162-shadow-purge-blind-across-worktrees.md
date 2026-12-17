<!-- issue 00162 | source: tabularium 01M1QEX3P8K87GA3RJHH9K0CN5 | written 2026-12-15 -->
# pythonica umbrae_orphanae/umbrae_purgare are blind across worktrees: a purge from one worktree deletes another worktree's kept clone

slug: shadow-purge-blind-across-worktrees
tabularium id: 01M1QEX3P8K87GA3RJHH9K0CN5
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-05   last event: 2026-09-05
tags: pythonica, umbra, worktree, briar, concurrentia
within: (none)
blocked by / blocks / follows / relates to: answered by (respondet-ad)
  the note "pythonica 'commissio_umbra: its receipts deleted' failed
  once, then healthy (flaky)" (a note, no status)

## Description

(~/.rhubarb/umbrae is shared, but receipts are kept per worktree in
build/portae [umbrae = the shadow clones the test gates run in].)

Measured 2026-09-04: from ../rhubarb-briar, silva.umbrae_orphanae()
returned ['~/.rhubarb/umbrae/build',
'~/.rhubarb/umbrae/radix.1788488315203']; from rhubarb (the main
worktree) the same function returned only ['.../umbrae/build'] — the
clone radix.1788488315203 is held by the main worktree's receipt
build/portae/radix.1788488315.json (stale, kept for inspection), its
PID dead.

_clones_vivi() reads only the receipts and pending signals in its OWN
worktree's PORTAE_DIR; only a live PID (.umbra.pid) counts across
worktrees. So umbrae_purgare() run from one worktree would delete
another worktree's clone after its gate finished (before consumption,
or kept after a failure). Harmless for committing (receptum_validum
compares blobs through git in RADIX and does not read the clone) —
HARMFUL for inspection ('receipt and clone kept for inspection').

Candidate fix: the clone carries its ROOT in its name (a file
.umbra.radix in the clone, or the name <root-seal>.<gate>.<ms>) and
umbrae_orphanae skips clones of other roots; or UMBRAE_DIR per root
(~/.rhubarb/umbrae/<seal of the RADIX path>/). Secondary note:
'~/.rhubarb/umbrae/build' is an empty orphan directory of unknown
origin — to be purged.

## Notes

(none)

## Original (Latin)

titulus: pythonica umbrae_orphanae/umbrae_purgare caeca trans arbores: ~/.rhubarb/umbrae communis, recepta per arborem (build/portae) - purgatio ex arbore altera clonem servatum alterius delet

corpus: Mensuratum 2026-09-04: ex ../rhubarb-briar silva.umbrae_orphanae() reddidit ['~/.rhubarb/umbrae/build', '~/.rhubarb/umbrae/radix.1788488315203']; ex rhubarb (principali) eadem functio solum ['.../umbrae/build'] - clone radix.1788488315203 a recepto principalis build/portae/radix.1788488315.json (rancidum, servatum ad inspectionem) tenetur, PID mortuus. _clones_vivi() recepta et signa pendentia in PORTAE_DIR ARBORIS PROPRIAE sola legit; PID vivus (.umbra.pid) solus trans arbores valet. Ergo umbrae_purgare() ex arbore operis clonem alterius arboris post finem portae (ante consumptionem aut servatum post fracturam) deleret. Innocuum pro commissione (receptum_validum blobs per git in RADIX confert, clonem non legit) - NOCIVUM pro inspectione ('receptum et clone servata ad inspectionem'). Emendatio candidata: clone nomen suum RADICEM ferat (plagula .umbra.radix in clone, aut nomen <sigillum-radicis>.<porta>.<ms>) et umbrae_orphanae clones alienarum radicum praetereat; aut UMBRAE_DIR per radicem (~/.rhubarb/umbrae/<sigillum viae RADIX>/). Nota secundaria: '~/.rhubarb/umbrae/build' directorium vacuum orphanum ex ignoto - purgandum.

## Audit (2026-12-15)
verdict: already done
evidence: pythonica/silva.py:4826 `UMBRA_DOMINUS = '.umbra.radix'`;
  _clones_vivi (5198-5253) reads each clone's owner file and also reads
  the receipts in the OWNER's build/portae, with the docstring citing
  this case ("UMBRAE_DIR communis est, build/portae non"). That is the
  first candidate fix the ticket proposed. Whether the empty orphan
  '~/.rhubarb/umbrae/build' was purged was not checked.
suggest: close
