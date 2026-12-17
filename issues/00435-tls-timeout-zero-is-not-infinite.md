<!-- issue 00435 | source: tabularium 01M5AJVA7N0YB0NBY9PZHS30BG | written 2026-12-15 -->
# tls: one medium-severity finding (library audit of 2026-10-18)

slug: tls-timeout-zero-is-not-infinite
tabularium id: 01M5AJVA7N0YB0NBY9PZHS30BG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, tls, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- TlsOptiones.timeout_ms [TLS options] says '0 = infinitus' [0 means
  no timeout], but 0 actually gives the TCP default of 30 seconds.
  (include/tls.h:69)

Probes [sondae]: build/sonda/tls_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: tls: 1 media (audit 2026-10-18)

corpus:
MEDIA (1):
- TlsOptiones.timeout_ms says '0 = infinitus', but 0 actually gives the TCP default of 30 seconds. (include/tls.h:69)

Sondae: build/sonda/tls_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: include/tls.h:69 still says "(0 = infinitus)"; lib/tls.c
  310-312 and 365-367 and lib/tls_bearssl.c:684-686 pass timeout_ms on
  only when > 0, otherwise the TCP default stays. lib/tls.c:47 sets
  the default option to XXX * M (30,000 ms).
suggest: keep (fix the header comment or treat 0 as no timeout)
