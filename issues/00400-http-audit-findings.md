<!-- issue 00400 | source: tabularium 01M5AJK3DCAYQRCW3X7BV09ECK | written 2026-12-15 -->
# http: six medium findings (library audit of 2026-10-18)

slug: http-audit-findings
tabularium id: 01M5AJK3DCAYQRCW3X7BV09ECK
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, http, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (6):
- The redirect follower copies every original header except Host to
  the redirect target (Authorization, Cookie, the caller's
  Content-Length), even across hosts. (lib/http.c:2004-2014: the copy
  loop excludes only Host)
- Requests created for redirects lose the caller's timeout
  (tempus_ms). (lib/http.c:637 sets `pet->tempus_ms = 0` in
  http_petitio_creare [create request]; the redirect loop at 1996-2020
  never copies petitio->tempus_ms)
- The server parser ignores Content-Length / Transfer-Encoding /
  Connection after the 64th header; the body becomes pipelined
  leftovers, and the guard against duplicate Content-Length (request
  smuggling) is bypassed. (lib/http.c _parser_parse_caput: `si
  (capita_numerus >= HTTP_CAPITA_MAXIMA) redde VERUM;` comes before
  the CL/TE/Connection checks)
- http_exsequi's [execute] chunked decoder mis-decodes chunk extensions
  and returns success with a wrong body. (lib/http.c
  _decodificare_chunked: the hex loop stops at ';', then skips only an
  optional CR/LF)
- The automatic Host header omits a non-default port. (lib/http.c
  _construere_petitio: appends only pet->hospes [host] after "Host: ")
- http_petitio_tempus_ponere [set request timeout] is documented as a
  receive/connect timeout, but on the plain-HTTP path it does not bound
  connect(). (lib/tcp_posix.c:236-295: getaddrinfo and a blocking
  connect, then _applicare_optiones(fd, optiones) (SO_RCVTIMEO /
  SO_SNDTIMEO) only after connect)

Probes [sondae]: build/sonda/http_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: http: 6 media (audit 2026-10-18)

corpus: MEDIA (6):
- Redirect follower copies every original header except Host to the redirect target (Authorization, Cookie, caller Content-Length), even across hosts (lib/http.c:2004-2014 copy loop excludes only Host)
- Requests created for redirects lose the caller's timeout (tempus_ms) (lib/http.c:637 pet->tempus_ms = 0 in http_petitio_creare; redirect loop at 1996-2020 never copies petitio->tempus_ms)
- Server parser ignores Content-Length/Transfer-Encoding/Connection after the 64th header; body becomes pipelined leftovers and the duplicate-CL smuggling guard is bypassed (lib/http.c _parser_parse_caput: 'si (capita_numerus >= HTTP_CAPITA_MAXIMA) redde VERUM;' before the CL/TE/Connection checks)
- http_exsequi's chunked decoder mis-decodes chunk extensions and returns success with a wrong body (lib/http.c _decodificare_chunked: hex loop stops at ';', then skips only an optional CR/LF)
- The automatic Host header omits a non-default port (lib/http.c _construere_petitio: appends only pet->hospes after "Host: ")
- http_petitio_tempus_ponere is documented as a receive/connect timeout, but on the plain-HTTP path it does not bound connect() (lib/tcp_posix.c:236-295 getaddrinfo + blocking connect, then _applicare_optiones(fd, optiones) (SO_RCVTIMEO/SO_SNDTIMEO) only after connect)

Sondae: build/sonda/http_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/http.c changed once since (3b4ce367f, 2026-10-22). The
  redirect loop (now :2047-2057) still copies every header except Host;
  http_petitio_creare still sets `pet->tempus_ms = 0` (:639) and the
  redirect never copies it; _parser_parse_caput still `redde VERUM;
  /* Ignorare extra headers */` at :2385 before the later checks; the
  Host header (:432) still appends only pet->hospes. The chunked
  decoder and the connect timeout in lib/tcp_posix.c were not
  re-checked. Line numbers have shifted. Not run.
suggest: keep
