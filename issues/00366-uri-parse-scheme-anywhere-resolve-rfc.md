<!-- issue 00366 | source: tabularium 01M56KQWFEQF5W35HWYCJ58F0V | written 2026-12-15 -->
# uri: uri_parse finds the scheme by '://' anywhere, and uri_resolvere fails 16 of 47 RFC 3986 5.4 cases

slug: uri-parse-scheme-anywhere-resolve-rfc
tabularium id: 01M56KQWFEQF5W35HWYCJ58F0V
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-27
tags: audit, uri, rfc3986, securitas, critica
anchored to: lib/uri.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[critical] uri_parse: _invenire_schema_separator scans the whole string
for the first '://' and does not check that what precedes it is a
scheme: '/proxy/http://evil.com/x' -> sch='/proxy/http' h='evil.com';
'a/b://c' -> sch='a/b' (lib/uri.c:47). Security: a relative path
treated as absolute, to a foreign host. build/sonda/uri_parse_tabula.c.

[critical] uri_resolvere: a network-path reference ('//h/x') is
treated as a path - the base's host overrides it (lib/uri.c:411); an
empty path does not inherit the base's query (418/464); a trailing
slash is always lost (460). In sum: 16 of the 47 rows of the RFC 3986
5.4.1/5.4.2 table fail. build/sonda/uri_resolvere_rfc.c (the whole RFC
table as oracle).

To re-run: ./tools/sonda.sh VIA.

## Notes
- 2026-10-27: Most of the fixes are in secunda [apparently a
  worktree]: b195fb71 (N1, the
  network path '//h/x') + ec2f8b7c (N2.3a: remove_dot_segments per RFC
  5.2.4, an empty path inherits the base's path and query, an empty
  reference = the base, uri_parse takes a scheme only as a prefix -
  '/proxy/http://evil.com' is now relative). Probe: 12 -> 3 bad out of
  42. REMAINING: 'g:h' and 'http:g' (a scheme without '//' - Uri has no
  authority field, and uri_construere always writes '://') and '//g' ->
  'http://g/' (same page). The uri test 'RFC 3986 5.4' repeats the rest
  of the table.

## Original (Latin)
titulus: uri: uri_parse schema per '://' ubicumque (/proxy/http://evil.com -> hospes evil.com); uri_resolvere XVI ex XLVII casibus RFC 3986 5.4 fallit

corpus: [critical] uri_parse: _invenire_schema_separator totam chordam pro primo '://' perscrutatur, praefixum schema esse non probat: '/proxy/http://evil.com/x' -> sch='/proxy/http' h='evil.com'; 'a/b://c' -> sch='a/b' (lib/uri.c:47). Securitas: via relativa ut absoluta ad hospitem alienum. build/sonda/uri_parse_tabula.c.
[critical] uri_resolvere: relatio network-path ('//h/x') ut via tractatur - hospes basis eam obruit (lib/uri.c:411); via vacua non hereditat quaestionem basis (418/464); solidus finalis semper amittitur (460). Summa: XVI ex XLVII ordinibus tabulae RFC 3986 5.4.1/5.4.2 fallunt. build/sonda/uri_resolvere_rfc.c (tabula RFC tota ut oraculum).
Iterum currere: ./tools/sonda.sh VIA.

## Audit (2026-12-15)
verdict: partly done
evidence: lib/uri.c:44-70 _invenire_schema_separator now accepts '://'
  only after a valid scheme prefix (comment cites RFC 3986 3.1 and
  "/proxy/http://x"), so the critical uri_parse finding is fixed. The
  remaining cases named in the 2026-10-27 note ('g:h', 'http:g',
  '//g') were not checked.
suggest: rewrite (narrow to the three remaining RFC 5.4 cases)
