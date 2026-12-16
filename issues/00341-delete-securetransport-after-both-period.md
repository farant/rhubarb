<!-- issue 00341 | source: tabularium 01M5118WSE0HFQH0DH6775GP4S | written 2026-12-15 -->
# Delete SecureTransport (tls_securetransport_macos.m) after a period of both transports with no difference

slug: delete-securetransport-after-both-period
tabularium id: 01M5118WSE0HFQH0DH6775GP4S
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: tls, securetransport
within: (none)
blocked by / blocks / follows / relates to:
  - responds to: "Home-grown TLS: step 0 BearSSL TLS 1.2 in place of
    SecureTransport, then our own TLS 1.3 client (BearSSL + Monocypher
    as white vendors)" (wanted; impletum, fulfilled)

## Description
tls-bearssl-spec IV ('Deleting SecureTransport (separate step, after a
period of both)').

Condition: a period of use with BearSSL as the default (since
98ac4871, 2026-10-15) with no difference between the transports - the
matrix (tls_servus, tls_gradus) green on both sides, rete_fumus [the
network smoke test] tables the same, no BearSSL-only defect.

Work:
- delete lib/tls_securetransport_macos.m and
  include/tls_securetransport.h;
- in tls.c, the SecureTransport branches and TLS_VECTURA_SECURETRANSPORT
  (or keep it for a while as an alias of BEARSSL);
- the matrix in the suites down to one transport;
- the aedilis.stml link rule for tls_securetransport_macos;
- the probatio_silex [silex test] closure;
- the glossary entry 'securetransport' if used nowhere else.

fiducia_macos.m [platform trust] STAYS (platform trust, decision A).

## Notes
(none)

## Original (Latin)
titulus: SecureTransport delenda: tls_securetransport_macos.m post
tempus utriusque vecturae sine differentia

corpus: tls-bearssl-spec IV ('Deleting SecureTransport (separate step,
after a period of both)'). Condicio: tempus usus cum BearSSL ordinaria
(ex 98ac4871, 2026-10-15) sine differentia inter vecturas - matrix
(tls_servus, tls_gradus) viridis utrimque, rete_fumus tabulae eaedem,
nullum vitium BearSSL tantum. Opus: lib/tls_securetransport_macos.m +
include/tls_securetransport.h delere; tls.c ramos SecureTransport et
TLS_VECTURA_SECURETRANSPORT (aut ut alias ad BEARSSL servare per
tempus); matrix in suitis ad vecturam unam; aedilis.stml regula nexus
tls_securetransport_macos; probatio_silex clausura; glossarium
'securetransport' si nusquam. fiducia_macos.m MANET (fiducia
platformae, decisio A).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tls_securetransport_macos.m and
  include/tls_securetransport.h still exist; lib/tls.c:72, 118, 348,
  401 still use TLS_VECTURA_SECURETRANSPORT; aedilis.stml:88 still has
  the link rule for tls_securetransport_macos. Whether the condition
  (a period of both transports with no difference) is now met cannot
  be told from the code.
suggest: keep (the deletion waits on someone judging the period over)
