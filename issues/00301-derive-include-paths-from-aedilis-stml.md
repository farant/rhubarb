<!-- issue 00301 | source: tabularium 01M4RNDGCDCXQMK08YVQWN5W01 | written 2026-12-15 -->
# Derive the hand-kept -I include lists in compile_tests.sh and silva/haruspex.sh from aedilis.stml

slug: derive-include-paths-from-aedilis-stml
tabularium id: 01M4RNDGCDCXQMK08YVQWN5W01
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-12   last event: 2026-10-12
tags: aedilis, cursores, portae-declaratae
within: (none)
born from: "Gate inventory (which paths it covers, which binaries it
  runs) moved from the tabularium into the repository: commit policy
  under version control" (quaestio [question], clausum = closed)

## Description
From portae-declaratae [declared gates] steps T1 and T4 (2026-10-12):
lib/portae.c includes headers of crusta [the shell subsystem]. Because
of that, compile_tests.sh (in T1) and the TU_FLAGS of
silva/haruspex.sh (in T4) had to have `-Icrusta/fontes` added by hand.
In T4 this showed up as the silva-m3 gate going red, which stayed
hidden for three commits because that gate was not owed (not required
to run).

These lists are hand-kept copies of the source roots that aedilis.stml
already declares (`<via>` materia/fontes, silva/fontes, crusta/fontes
...). Any library that starts including a subsystem's header breaks
ALL of the copies.

Remedy: the runners (cursores) should read the roots from aedilis.stml
(perhaps `bin/aedilis --radices`, or via fabrica [the build system]),
so there is only one copy. Worklog: lib/portae.worklog.md, T1 and T4.

## Notes
(none)

## Original (Latin)
titulus: indices -I manu servati (compile_tests.sh, silva/haruspex.sh) ex aedilis.stml derivandi

corpus: portae-declaratae T1 + T4 (2026-10-12): lib/portae.c capita crustae includit; compile_tests.sh (T1) et silva/haruspex.sh TU_FLAGS (T4 - porta silva-m3 rubra, latuit per tres commissiones quia non debebatur) -Icrusta/fontes manu addere debuerunt. Sunt copiae manu servatae radicum quas aedilis.stml iam declarat (<via> materia/fontes, silva/fontes, crusta/fontes ...). Bibliotheca quae caput subsystematis includit OMNES copias frangit. Remedium: cursores radices ex aedilis.stml legant (bin/aedilis --radices? aut fabrica), copia una. Worklog lib/portae.worklog.md T1 et T4.

## Audit (2026-12-15)
verdict: already done
evidence: compile_tests.sh:25-30 and silva/haruspex.sh:26-29 now take
  their -I flags from `vexilla_radices` (tools/vexilla.sh:110), which
  runs `bin/aedilis --radices` (tools/vexilla.sh:116) - "aedilis.stml
  <inclusa> per vexilla_radices (cursores ad gradus T6)"; the comments
  record the old hand-kept lists as history. Read at dd41b2c2e, not run.
suggest: close
