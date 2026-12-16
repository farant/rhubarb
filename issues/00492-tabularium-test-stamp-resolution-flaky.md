<!-- issue 00492 | source: tabularium 01M5KS872NNP15TF2MJZ21E392 | written 2026-12-15 -->
# gesta: probatio_tabularium step XXII (fragment capture) is intermittent - a res is not resolved by its stamp under the gate (once, 2026-10-23)

slug: tabularium-test-stamp-resolution-flaky
tabularium id: 01M5KS872NNP15TF2MJZ21E392
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-23   last event: 2026-10-23
tags: gesta, intermittens, probationes
within: none
blocked by / blocks / follows / relates to: none

## Description
The commit gate "gesta" failed once (6/7) on 2026-10-23 during the
credo leak-detector commit: probatio_tabularium.c:3118ff - resolving
the captured res [ticket] by its stamp ("eat a cake") and every
dependent check after it (renewed titles, orphans). Gate log:
build/portae/gesta.fracta.acta (worktree quarta).

Not reproducible: the full gesta set was 7/7 twice, plus tabularium
alone, with the same tree. Stamps are 12-char prefixes of
moneta_ulid_fortuita [a random ULID], extended on collision
(tabularium.c:6038-6050), so a plain prefix collision should be
handled - cause unknown. The run was under heavy parallel gate load.
If it recurs: capture the server response r at line 3117 (the "res"
call by stampa) and the stampa value.

## Notes
(none)

## Original (Latin)
titulus: gesta probatio_tabularium gradus XXII (captura fragmentorum) intermittit: res per stampam non resolvitur sub porta (semel 2026-10-23)

corpus: Commit gate 'gesta' failed once (6/7) on 2026-10-23 during the credo leak-detector commit: probatio_tabularium.c:3118ff - resolving the captured res by its stamp ('eat a cake') and every dependent check after it (tituli renovati, orphanae). Gate log: build/portae/gesta.fracta.acta (quarta). Not reproducible: full gesta set 7/7 twice + tabularium alone, with the same tree. Stamps are 12-char prefixes of moneta_ulid_fortuita, extended on collision (tabularium.c:6038-6050), so a plain prefix collision should be handled - cause unknown. The run was under heavy parallel gate load. If it recurs: capture the server response r at line 3117 (the 'res' call by stampa) and the stampa value.

## Audit (2026-12-15)
verdict: cannot tell
evidence: an intermittent failure; nothing run. The test lives at
  gesta/probationes/probatio_tabularium.c (the ticket gives only the
  file name) and still contains the "eat a cake" case. No later
  ticket in the other chunks and no decision in decreta.json was
  found referring to this one.
suggest: keep (or close if it has not recurred in seven weeks; that
  is Fran's call)
