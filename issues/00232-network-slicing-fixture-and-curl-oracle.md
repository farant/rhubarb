<!-- issue 00232 | source: tabularium 01M3G71YQMDP62N0PKG2JKHFWF | written 2026-12-15 -->
# http/tls/tcp: a slicing fixture (bytes delivered in fragments) and a curl differential oracle

slug: network-slicing-fixture-and-curl-oracle
tabularium id: 01M3G71YQMDP62N0PKG2JKHFWF
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-27   last event: 2026-09-27
tags: http, tls, tcp, probationes, oraculum
within: Rhubarb libraries (region)
blocked by / blocks / follows / relates to: none

## Description
Born of lapide bugs/015-016 (2026-09-26): tls_recipere [TLS receive]
returned a partial read as EOF - a defect that showed ONLY when a TLS
record crossed TCP reads, so it varied with timing (0/1371/5484 of
7351). Our tests cover WHAT goes over the wire, never HOW the bytes
arrive fragmented. Two things:

(1) A SLICING FIXTURE (Toxiproxy's 'slicer' idea): a local server that
sends the response one byte at a time or in random fragments (sors
[random], fixed seed) with small delays - it makes read-boundary
defects DETERMINISTIC. The plain TCP path at once (probatio_http's bad
fixtures already have a raw server); the TLS path needs a local TLS
server (SecureTransport server side, a self-signed certificate,
verificare_certificatum FALSUM [verify certificate = false]) - more
work. Plant: the old tls_recipere (WouldBlock 0 -> 0) must be red
under the slicer, without network.

(2) A CURL ORACLE (-reticularis [network tests]): fetch the same URLs
through our client and through curl, compare sha256 and size (lapide's
tester already uses curl as a fallback). curl itself gives the same
verdict as ours for a truncated body (error 18, 'transfer closed with
N bytes remaining').

External test sources, if ever: the curl suite (tests/data - a scripted
server response + expected client behaviour; analogous to html5lib for
the client), llhttp (parse tests as markdown data - for
probatio_http_parser, the server side), HTTP Garden (differential
fuzzing of servers/proxies), badssl.com (deliberately bad certificates
- at once in -reticularis for mapping tls_connectere errors).
packetdrill/BoGo/tlsfuzzer are not for us (kernel stack / Apple's
protocol).

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: http/tls/tcp: fixtura secans (octeti fragmentatim) + oraculum differentiale curl

corpus: Natum ex lapide bugs/015-016 (2026-09-26): tls_recipere lectionem partialem ut EOF reddebat - vitium quod SOLUM apparebat cum recordum TLS lectiones TCP transibat, ergo pro tempore varium (0/1371/5484 ex 7351). Probationes nostrae QUID per filum it tegunt, numquam QUOMODO octeti fragmentantur advenientes. Duo:

(1) FIXTURA SECANS (idea Toxiproxy 'slicer'): servus localis qui responsum octeto uno aut fragmentis fortuitis (sors, semen fixum) cum moris parvis mittit - vitia limitum lectionis DETERMINISTICE reddit. Via TCP simplex statim (probatio_http fixturae pravae iam servum crudum habent); via TLS servum TLS localem poscit (SecureTransport latus servi, certificatum ipse-signatum, verificare_certificatum FALSUM) - labor maior. Planta: tls_recipere vetus (WouldBlock 0 -> 0) sub secante rubra esse debet sine rete.

(2) ORACULUM CURL (-reticularis): easdem URL per cliens nostrum et curl petere, sha256 et mensuram comparare (testis lapidis curl iam ut refugium utitur). Curl ipse iudicium idem ac nostrum dat pro corpore truncato (error 18, 'transfer closed with N bytes remaining').

Fontes probationum externi, si quando: suita curl (tests/data - responsum servi scriptum + mores clientis exspectati; analogon html5lib pro cliente), llhttp (probationes parsurae ut data markdown - pro probatio_http_parser, latus servi), HTTP Garden (fuzzing differentialis servorum/procuratorum), badssl.com (certificata consulto prava - statim in -reticularis pro mappatione errorum tls_connectere). packetdrill/BoGo/tlsfuzzer non nobis (acervus nuclei / protocollum Apple).

## Audit (2026-12-15)
verdict: still valid
evidence: no slicing fixture found (grep for 'secans', 'slicer',
  'fragmentatim' in probationes/ and tools/ finds nothing); the
  streaming fixture in probationes/probatio_http.c:917-945 sends one
  first chunk before a pause, not byte-by-byte or random fragments.
  No curl comparison found in probationes/probatio_http*.c.
suggest: keep
