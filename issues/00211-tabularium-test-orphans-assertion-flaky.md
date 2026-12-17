<!-- issue 00211 | source: tabularium 01M35B82EYB5XQPNWMPJJVP46V | written 2026-12-15 -->
# probatio_tabularium: the 'orphanae 1' assertion (stamp capture, section XXIV) is flaky

slug: tabularium-test-orphans-assertion-flaky
tabularium id: 01M35B82EYB5XQPNWMPJJVP46V
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-22   last event: 2026-09-22
tags: gesta, tabularium, probationes, fluctuans, stampae, regio-tabularii
within: Tabularii project management (region)
blocked by / blocks / follows / relates to: none

## Description
2026-09-22, during runs of the map III suite: one run failed with
'FRACTA: strstr(r, "orphanae 1")' [FRACTA = broken; the assertion looks
for the text "orphanae 1", i.e. "orphans 1"] after a change to the title
of a stamped line (id 804); the next two runs from the same source were
green. Nothing in that section had been changed (my changes were in
sections XL/XLI, after it). Class: flaky test (sister of
'probatio_tcp_servus fluctuans' [the flaky TCP-server test]). Suspicion:
time ordering (changed within the same second?) or state left over
between requests; to be investigated with a reproduction (repeated runs
under load, PROBATIONES_FILA [the test-threads setting]). A flaky gate
is a gate nobody trusts.

The test is probatio_tabularium [the tabularium test program], the
assertion is the stamp capture in an item, section XXIV, around line
2878.

## Notes
(none)

## Original (Latin)
titulus: probatio_tabularium: assertio 'orphanae 1' (captura stamparum in articulo, sectio XXIV, l. ~2878) FLUCTUAT - rubra semel, viridis bis eodem fonte

corpus: 2026-09-22 inter cursus suitae mappae III: cursus unus 'FRACTA: strstr(r, "orphanae 1")' post mutationem tituli lineae stampatae (id 804), cursus duo sequentes eodem fonte virides. Nihil in sectione mutatum erat (mutationes meae in XL/XLI, post eam). Classis: probatio fluctuans (soror 'probatio_tcp_servus fluctuans'). Suspicio: ordo temporis (mutatum eodem secundo?) aut status residui inter petitiones; investigandum cum reproductione (cursus repetiti sub onere, PROBATIONES_FILA). Porta fluctuans = porta cui nemo credit.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the assertion still exists at
  gesta/probationes/probatio_tabularium.c:3139 (request id 804) and
  again at :3154 (id 806); the line number has moved from ~2878. Not
  run, so whether it still flakes is unknown. No later note or
  decision on this ticket was found.
suggest: keep (update the line reference to ~3139; close if a
  repeated-run reproduction under load stays green)
