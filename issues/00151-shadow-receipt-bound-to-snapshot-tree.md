<!-- issue 00151 | source: tabularium 01M1G54984VWHTX73WDCSYPKD1 | written 2026-12-15 -->
# pythonica: bind the shadow gate's receipt to an instant snapshot, so editing can go on while the suite runs and the commit commits exactly the tested tree

slug: shadow-receipt-bound-to-snapshot-tree
tabularium id: 01M1G54984VWHTX73WDCSYPKD1
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-02   last event: 2026-09-02
tags: pythonica, portae, umbra, ergonomia, desideratum
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

The hash version (2026-09-02) binds the receipt to the seal of the
PRESENT tree [umbra = the "shadow" clone in which pythonica runs the
test gates; receptum = the receipt a passing gate writes]: any change
made while the suite is running makes the receipt stale, so the editor
is serialized for 15 minutes (silva) or 5 (root).

The right version: porta_umbra does `git stash create` (makes a
snapshot commit without touching anything), checks out a temporary
worktree at that commit (build/portae/wt), runs the suite there (a
cold build, which adds minutes; build directories are per worktree),
and the receipt names the snapshot. The commit step that accepts the
receipt commits the snapshot's tree on top of HEAD (`git commit-tree`)
— "the commit contains exactly the bytes that were tested"; later edits
remain as an uncommitted diff. The pre-commit hook should still run
(examen [the house C checker] + file formatting). The scripts' surface
stays unchanged (porta_umbra / exspectare / commissio).

Also: step 4 of the formatting decision (an LSP formatting provider
for Fran's edits) is still open.

## Notes

(none)

## Original (Latin)

titulus: pythonica: umbra sigillo INSTANTANEO ligata (git stash create + arbor operis temporaria) - editio pergat dum suite currit; commissio arborem PROBATAM commitat

corpus: Versio hash (2026-09-02) receptum sigillo arboris PRAESENTIS ligat: mutatio ulla dum suite currit = receptum rancidum -> editor serializatur XV minuta (silva) / V (radix). Versio recta: porta_umbra 'git stash create' facit (commissum instantanei sine tactu), arborem operis temporariam ad id exponit (build/portae/wt), suite ibi currit (aedificatio frigida - minuta addita; directoria aedificationis per arborem), receptum instantaneum nominat; commissio receptum accipiens arborem instantanei super HEAD commitat (git commit-tree) = 'commissio octetos probatos continet exacte'; editiones posteriores ut diff non commissa manent. Uncus pre-commit adhuc currat (examen + forma plagularum). Facies scriptorum immutata (porta_umbra/exspectare/commissio). Etiam: gradus IV decreti formae (LSP formatting provider pro editionibus Frani) adhuc apertus.

## Audit (2026-12-15)
verdict: still valid
evidence: no `git stash create` or `git commit-tree` anywhere in
  pythonica/ or tools/ (grep). Shadow clones still live under
  ~/.rhubarb/umbrae (pythonica/silva.py:4596). Not run.
suggest: keep
