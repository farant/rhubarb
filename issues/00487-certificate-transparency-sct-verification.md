<!-- issue 00487 | source: tabularium 01M5JYX6PPXDY5ZPZ20W115RFD | written 2026-12-15 -->
# fiducia: Certificate Transparency - verify SCTs against a pinned log list (follow-on to fiducia-linux, spec IV)

slug: certificate-transparency-sct-verification
tabularium id: 01M5JYX6PPXDY5ZPZ20W115RFD
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-22   last event: 2026-10-22
tags: fiducia, tls, ct, sequela
anchors: project-specs/fiducia-linux-spec.md
within: none
blocked by / blocks / follows / relates to: none

## Description
The house blocklist (fiducia-linux T2) [fiducia = the house TLS trust
store] only protects AFTER a bad key is known (the eMudhra keys were
weak for ~17 months before disclosure). What protected browsers in
that window is Certificate Transparency enforcement: refuse a leaf
certificate without valid SCTs from known logs.

Follow-on, with its own spec: a pinned CT log list (Chrome/Apple
policy JSON, generated like OneCRL), SCT extraction (embedded X.509
extension, TLS extension, OCSP stapling), SCT signature verification
(ECDSA P-256 / RSA), a policy (N SCTs from distinct operators), and
named refusals. Not started; decide when a consumer needs it.
Related: fiducia-linux-spec.md section IV (CRL/OCSP declined there,
with reasons).

## Notes
(none)

## Original (Latin)
titulus: fiducia: Certificate Transparency - SCT verificatio contra indicem logorum fixum (sequela fiducia-linux, spec IV)

corpus: The house blocklist (fiducia-linux T2) only protects AFTER a bad key is known (the eMudhra keys were weak for ~17 months before disclosure). What protected browsers in that window is Certificate Transparency enforcement: refuse a leaf without valid SCTs from known logs. Follow-on, its own spec: pinned CT log list (Chrome/Apple policy JSON, generated like OneCRL), SCT extraction (embedded X.509 extension, TLS extension, OCSP stapling), SCT signature verification (ECDSA P-256 / RSA), policy (N SCTs from distinct operators), named refusals. Not started; decide when a consumer needs it. Related: fiducia-linux-spec.md section IV (CRL/OCSP declined there with reasons).

## Audit (2026-12-15)
verdict: still valid
evidence: no Certificate Transparency / SCT code found in lib,
  include or tools (searched for "certificate transparency", sct_,
  signed_certificate_timestamp). project-specs/fiducia-linux-spec.md
  exists.
suggest: keep
