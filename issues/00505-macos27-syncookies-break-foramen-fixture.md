<!-- issue 00505 | source: tabularium 01M5PGT50PT7BFDP9JAX9FMBN2 | written 2026-12-15 -->
# macOS 27: probatio_http_vocatio "foramen" fixture is dead - SYN cookies complete every handshake, so a backlog-0 listener never makes a connect hang; radix gate red in every tree

slug: macos27-syncookies-break-foramen-fixture
tabularium id: 01M5PGT50PT7BFDP9JAX9FMBN2
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: (none)
within: none
blocked by / blocks / follows / relates to: none

## Description
After the upgrade to macOS 27.0.1 (2026-10-24),
probationes/probatio_http_vocatio.c sections "foramen" [hole - the
black-hole fixture] and "omnes mortui" [all dead] ABORT at
`_foramen_parare` (line ~695/781): it listens on 127.0.0.1 with
backlog 0 and connects up to FORAMEN_OCCUPATAE (CCCXX = 320) times
until one connect stays pending (poll POLLOUT timeout).

Probe ($TMPDIR/foramen/f.c): 5000 connections, NONE pending; sysctl
net.inet.tcp.syncookie: 1, kern.ipc.somaxconn: 128. The kernel answers
every SYN with a cookie, so the full-backlog black hole cannot be
built on this OS at any limit. Main (no quinta changes) fails
identically - an OS regression, not code. Every tree's radix [root]
gate is red until fixed.

The fix needs a different "never-completing connect" technique
(options to weigh: a peer that accepts at TCP level but never speaks
HTTP, if the test only needs a silent server; or a timeout seam in the
reactor/tcp layer instead of a real stalled SYN). Pending Fran's call
on the approach.

## Notes
(none)

## Original (Latin)
titulus: macOS 27: probatio_http_vocatio 'foramen' fixture dead - SYN cookies (net.inet.tcp.syncookie=1) complete every handshake, a backlog-0 listener never makes a connect hang; radix red in EVERY tree

corpus: After the upgrade to macOS 27.0.1 (2026-10-24) probationes/probatio_http_vocatio.c sections 'foramen' and 'omnes mortui' ABORT at _foramen_parare (line ~695/781): it listens on 127.0.0.1 with backlog 0 and connects up to FORAMEN_OCCUPATAE (CCCXX) times until one connect stays pending (poll POLLOUT timeout). Probe ($TMPDIR/foramen/f.c): 5000 connections, NONE pending; sysctl net.inet.tcp.syncookie: 1, kern.ipc.somaxconn: 128. The kernel answers every SYN with a cookie, so the full-backlog black hole cannot be built on this OS at any limit. Main (no quinta changes) fails identically - OS regression, not code. Every tree's radix gate is red until fixed. Fix needs a different 'never-completing connect' technique (options to weigh: a peer that accepts at TCP level but never speaks HTTP, if the test only needs a silent server; or a timeout seam in the reactor/tcp layer instead of a real stalled SYN). Pending Fran's call on approach.

## Audit (2026-12-15)
verdict: already done
evidence: fixed about an hour after the ticket, in commit ce894a978
  (2026-10-24 09:44): `_foramen_parare`
  (probationes/probatio_http_vocatio.c:615ff) now tries 127.0.0.2
  first ("via prima": on macOS only 127.0.0.1 is configured on lo0,
  so the SYN dies silently) and keeps the full-backlog listener only
  as the Linux path. The commit's own diagnosis differs from the
  ticket's: macOS 27 answers a full backlog with RST (167 connected,
  153 RST), not SYN cookies. Not run here.
suggest: close
