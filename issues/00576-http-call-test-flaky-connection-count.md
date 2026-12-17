<!-- issue 00576 | source: tabularium 01M6KJ58DD9MS2JNH7DBS6KQFK | written 2026-12-15 -->
# probatio_http_vocatio steps 'limes III' and 'ordinarium (0)' are flaky under the load of the root suite (count of accepted connections)

slug: http-call-test-flaky-connection-count
tabularium id: 01M6KJ58DD9MS2JNH7DBS6KQFK
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-04   last event: 2026-11-15
tags: probatio-instabilis, http
within: -
blocked by / blocks / follows / relates to: -
other fields: anchored to probationes/probatio_http_vocatio.c;
  signed Opus 5.5

## Description

2026-11-04, secunda [second worktree] (M5 T5, full root run 464,
parallel): probatio_http_vocatio BROKEN - l.1003 res.error !=
HTTP_ERROR_REDIRECTIO, l.1004 a->acceptae != IV (step 'limes III
[limit 3]: HTTP_ERROR_REDIRECTIO, 4 connections'), l.1021
a->acceptae != V (step 'ordinarium (0) [ordinary (0)]: 302 returned
as is'). Run alone three times: green three times. The commit's
change (officina analyses) does not touch the http library.
Suspicion: the number of connections the local server has accepted
depends on timing under load (a connection not yet accepted when the
assertion reads, or a retry). The assertion 'acceptae == N' should
wait until the server has accepted N or a deadline passes.

## Notes
- 2026-11-05: HIT: 2026-11-05 fusio_probare [merge test] of quarta
  [fourth worktree] (f50d5c15, back of T7, cold root): 'redirectio
  circulus [redirect loop]' limit 3 - res.error 5 (HTTP_ERROR_IO)
  instead of 6 (REDIRECTIO), l.1003. Locally 3/3 green; http not
  touched by e0821a6d. In the earlier run (39608d7d) the same suite
  was green and vicus_admonitiones red - two different flaky tests in
  two runs.
- 2026-11-10: HIT: 2026-11-10 quinta [fifth worktree]: root -vis
  under FABRICA_VESTIGIUM=photographia (free-mode measurement) red in
  section 'redirectio circulus', probatio_http_vocatio.c:1003
  (a->acceptae 4 under step 'limes III'); repeated 3/3 green. mensor
  statistics: broken 10 out of 135.
- 2026-11-15: HIT: 2026-11-14, sexta [sixth worktree] fusio_probare
  (psalterium into main), cold commit 9f3e4266: root RED only in
  probatio_http_vocatio - limit 3 res.error 5 (HTTP_ERROR_IO) instead
  of 6 after 2 connections, same origin, ordinarium (0) accepted 3
  instead of 5; 4 BROKEN, 420/424. Alone in sexta 5/5 green. All
  gates green; fusio_probare is repeated.

## Original (Latin)
titulus: probatio_http_vocatio 'limes III' et 'ordinarium (0)' instabiles sub onere suitae radicis (numerus connexionum acceptarum)

corpus:
2026-11-04 secunda (M5 T5, cursus radicis plenus 464, parallelus): probatio_http_vocatio FRACTA - l.1003 res.error != HTTP_ERROR_REDIRECTIO, l.1004 a->acceptae != IV (gradus 'limes III: HTTP_ERROR_REDIRECTIO, IV connexiones'), l.1021 a->acceptae != V (gradus 'ordinarium (0): 302 redditur ut est'). Sola ter currens: ter VIRIDIS. Mutatio commissionis (officina analyses) bibliothecam http non tangit. Suspicio: numerus connexionum servi localis acceptarum sub onere pendet a tempore (connexio nondum accepta cum assertio legit, aut retentio). Assertio 'acceptae == N' exspectare debet donec servus N acceperit aut finis.

## Audit (2026-12-15)
verdict: still valid
evidence: probationes/probatio_http_vocatio.c:1004 and :1021 still
  assert `CREDO_AEQUALIS_I32(a->acceptae, IV)` / `(..., V)` straight
  after `_currere`, with no wait for the server's count; the file's
  last commit is e2f961695 (2026-10-27), before every hit recorded in
  the notes (latest 2026-11-14).
suggest: keep (fix as the ticket says: wait until the server has
  accepted N, or a deadline).
