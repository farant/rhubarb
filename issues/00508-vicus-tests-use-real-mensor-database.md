<!-- issue 00508 | source: tabularium 01M5WB0WSJ75GB6ZM20654W8R0 | written 2026-12-15 -->
# vicus/colloquia tests use the real ~/.bin/mensor and the real ~/.rhubarb/mensurae.volumen

slug: vicus-tests-use-real-mensor-database
tabularium id: 01M5WB0WSJ75GB6ZM20654W8R0
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: probationes, hermetica, vicus, colloquia, mensor
within: none
blocked by / blocks / follows / relates to: none

## Description
probatio_vicus_admonitiones (and colloquia [conversations], via
vicus_applicatio) call cursum_pulsare [ping the run], which runs
`~/.bin/mensor quaestio currentes -machina` [mensor = the house
measurement/usage tool; a query for current runs on this machine]
asynchronously: the test depends on the installed binary and on the
real house database (not hermetic; it reads/writes the real
mensurae.volumen, ps x21). It should use a fake mensor (like
probatio_colloquia_visus `_probare_finire`: an sh script in the test
area) or take the mensor path through an option/env.

Root cause of defects …3MQ / …SPN5 / …35FD (remedies A+B in worktree
quinta 2026-10-26: grex_proprius [own process group] +
colloquia_visus_fontem_finire) - this is C, the residue.

## Notes
(none)

## Original (Latin)
titulus: vicus/colloquia probationes ~/.bin/mensor verum et ~/.rhubarb/mensurae.volumen verum adhibent

corpus: probatio_vicus_admonitiones (et colloquia via vicus_applicatio) cursum_pulsare vocant, qui ~/.bin/mensor quaestio currentes -machina asynchrone currit: probatio a binario instituto et a database verae domus pendet (non hermetica; legit/scribit mensurae.volumen verum, ps x21). Debet mensorem fictum (sicut probatio_colloquia_visus _probare_finire: scriptum sh in area) aut viam mensoris per optionem/env accipere. Causa radicalis vitii …3MQ/…SPN5/…35FD (remedia A+B in quinta 2026-10-26: grex_proprius + colloquia_visus_fontem_finire) - hoc est C, residuum.

## Audit (2026-12-15)
verdict: still valid (likely)
evidence: lib/vicus_applicatio.c:4895-4919 takes the mensor from
  RHUBARB_MENSOR, else `~/.bin/mensor` if it exists. The env seam
  already existed (424bfd627, 2026-10-16), but
  probationes/probatio_vicus_admonitiones.c sets RHUBARB_MENSOR only in
  `_probare_cursus` (lines 483-485); other sections leave it unset and
  lib/credo.c does not redirect HOME, so on a machine with
  ~/.bin/mensor the real binary and database are used. Not run.
suggest: rewrite (the seam exists; the fix is to set RHUBARB_MENSOR
  to a fake, or HOME to the test area, for the whole suite)
