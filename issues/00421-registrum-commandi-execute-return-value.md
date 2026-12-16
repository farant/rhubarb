<!-- issue 00421 | source: tabularium 01M5AJR1X7EX8GH91ACSZMX3EC | written 2026-12-15 -->
# registrum_commandi: one medium-severity finding (library audit of 2026-10-18)

slug: registrum-commandi-execute-return-value
tabularium id: 01M5AJR1X7EX8GH91ACSZMX3EC
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, registrum_commandi, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- registrum_commandi_executare [execute a registered command] returns
  the handler's own result rather than "VERUM [true] if the command
  was found and executed". So a command that was found but whose
  handler returns FALSUM [false] cannot be told apart from an
  unregistered command. (include/registrum_commandi.h:125 /
  lib/registrum_commandi.c:111)

Probes [sondae]: build/sonda/registrum_commandi_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: registrum_commandi: 1 media (audit 2026-10-18)

corpus:
MEDIA (1):
- registrum_commandi_executare returns the handler's own result rather than 'VERUM if command found and executed', so a found command whose handler returns FALSUM is indistinguishable from an unregister (include/registrum_commandi.h:125 / lib/registrum_commandi.c:111)

Sondae: build/sonda/registrum_commandi_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/registrum_commandi.c:111 is still `redde
  command->executare(ctx);`; include/registrum_commandi.h (about line
  125) still promises "VERUM if command found and executed, FALSUM
  otherwise". Probe not re-run.
suggest: keep
