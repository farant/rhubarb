<!-- issue 00534 | source: tabularium 01M5ZB5VSQN1KS6RJ8GZ3HGZJR | written 2026-12-15 -->
# http_vocare redirects: an https -> http downgrade is not refused

slug: refuse-https-to-http-redirect-downgrade
tabularium id: 01M5ZB5VSQN1KS6RJ8GZ3HGZJR
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: http, securitas, redirectio, navigator
anchored to: symbol http_vocare
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
navigator N2.3 (Fran 2026-10-27): a redirect from https to http is
followed without refusal - the reader's content then travels as plain
text (MITM). Left out deliberately: the test needs a scripted TLS
server that sends 3xx (servus_scriptus is http only). Wikipedia never
downgrades. Remedy: HTTP_ERROR_REDIRECTIO when the scheme goes https ->
http, with a test over a TLS server (tls_servus in
probatio_tls_servus).

## Notes
(none)

## Original (Latin)
titulus: http_vocatio redirectiones: https -> http (descensus) non recusatur

corpus: navigator N2.3 (Franus 2026-10-27): redirectio ex https ad http sequitur sine recusatione - contentum lectoris per textum planum (MITM). Omissum consulto: probatio servum TLS scriptum qui 3xx mittit postulat (servus_scriptus solum http). Vicipaedia numquam descendit. Remedium: HTTP_ERROR_REDIRECTIO cum schema https -> http, cum probatione super servum TLS (tls_servus in probatio_tls_servus).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/http_vocatio.c redirect handling (lines ~500-545) checks
  the count, Location validity, 303/301/302 method change and same
  origin, but has no https -> http scheme check;
  lib/http_vocatio.worklog.md:105 "Not done (ledger …HGZJR): refusing
  https -> http needs a TLS test server".
suggest: keep
