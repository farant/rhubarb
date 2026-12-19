<!-- issue 00871 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# tls doc page describes SecureTransport in a deleted tls_macos.m; tls.h comments sit above the wrong functions

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/tls.html, include/tls.h
platforms: documentation
found by: inventory/out/L20.md, sections tls (Notes), tls13 and tls_securetransport (Notes); unit summary finding 1

## What is wrong
1. The doc page says "today the implementation is macOS's
   Security.framework (lib/tls_macos.m), with BearSSL named as the
   candidate for other platforms", links lib/tls_macos.m, and ends "TLS
   1.3 is out of reach of SecureTransport". lib/tls_macos.m does not
   exist. The code (tls.h's own head) dispatches per connection to the
   house TLS 1.3 client (tls_tls13.c, the default since 2026-10-16),
   BearSSL TLS 1.2 (fallback and RHUBARB_TLS=bearssl), or SecureTransport
   (tls_securetransport_macos.m, "delenda postea", to be deleted
   later). None of the TLS sub-libraries (tls13, tls13_clavis,
   tls13_nuntii, tls13_recordum, tls_tls13, tls_bearssl,
   tls_securetransport) is mentioned on the page.
2. In tls.h the comment for `tls_vecturam_eligere` ("vectura quam
   optiones ... eligunt - numquam ORDINARIA") and the comment for
   `tls_protocollum` ("ALPN a servo electum") stand one after the
   other above `tls_protocollum`, and `tls_vecturam_eligere` follows
   with no comment. Each comment therefore sits above the wrong
   function, or none.

## Where
- `docs/bibliothecae/tls.html:16` "...today the implementation is
  macOS's Security.framework (lib/tls_macos.m)... TLS 1.3 is out of
  reach of SecureTransport."
- `docs/bibliothecae/tls.html:21` link to `../../lib/tls_macos.m`
  (`ls lib/tls_macos.m`: no such file)
- `include/tls.h:3-10` (the actual dispatch design)
- `include/tls.h:138-148`:
  `/* vectura quam optiones (NIHIL licet) et ambitus RHUBARB_TLS eligunt -`
  `/* ALPN a servo electum ("h2"); ...` `chorda tls_protocollum (...);`
  `TlsVectura tls_vecturam_eligere (...);`

## Why it matters
The page describes a different, older TLS stack and a security
posture (no TLS 1.3) that is no longer true; anyone choosing or
auditing the network stack from the docs is misled. The dead link
fails any link check.

## Suggested fix
Rewrite the page around the dispatcher and its three transports, link
the existing files, and give the TLS 1.3 engine and its three layers
at least a paragraph (or their own pages; they are on
libraries-without-doc-pages). In tls.h move the
`tls_vecturam_eligere` comment down to sit above its declaration.

## How to verify
Every file linked from the page exists; each comment in tls.h
describes the declaration directly under it.
