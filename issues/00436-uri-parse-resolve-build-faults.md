<!-- issue 00436 | source: tabularium 01M5AJXXZMB65017W6YBDHHAN9 | written 2026-12-15 -->
# uri: thirteen medium and seven low-severity findings, nine proposed tests (library audit of 2026-10-18)

slug: uri-parse-resolve-build-faults
tabularium id: 01M5AJXXZMB65017W6YBDHHAN9
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, uri, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Several lines in the original are cut short; "[breaks off]" marks each
place. Some findings give only the probe's output, without the input
that produced it; that is as in the original.

Medium-severity findings (13):

- uri_parse: reproduced: '://h' -> ok=1 abs=1 with a schema [scheme]
  of mensura [length] 0, so est_absoluta [is absolute], documented as
  'VERUM si habet schema' [true if it has a scheme], is VERUM with no
  scheme. '1http', 'ht tp' and '+x' are accepted as schemes.
  (lib/uri.c:199)
- uri_parse: reproduced: ok=1 abs=0 sch=<nil> via [path]='mailto:a@b.com'.
  A scheme is recognised only when "://" follows it. (lib/uri.c:198)
- uri_parse: reproduced: 4294967376 -> 80, 4294967296 -> 0 (reads as
  absent), 20 nines -> 1661992959, 65536 -> 65536. All return ok=1.
  _parse_numerum [parse number] accumulates in an unsigned i32 with no
  bound, so it wra[ps; breaks off] (lib/uri.c:102)
- uri_parse: reproduced: ok=1 port=0 for all five. 'http://::1/' is
  also accepted with an empty host and port 0. _parse_numerum returns 0
  for garbage, the same value as the URI_PORTUS_NULLUS [no port]
  sentinel, a[breaks off] (lib/uri.c:106)
- uri_parse: reproduced: ok=1 h='[::1]' port=0. The trailing 'x' is
  silently dropped, because the bracket branch only looks for ':' after
  ']' and ignores anything else. (lib/uri.c:270)
- uri_parse: reproduced: ui [userinfo]='a' h='b@c'. The hospes [host]
  contains '@', which an RFC reg-name never allows. (lib/uri.c:247)
- uri_resolvere [resolve a reference]: reproduced: NIHIL [null]. Line
  381 rejects mensura == 0 explicitly. (lib/uri.c:381)
- uri_resolvere: reproduced: http://a/b/c/g:h ; http://a/b/c/http:g
  (lib/uri.c:198)
- uri_via_normalizare [normalize the path]: reproduced: /a/b ; /a ;
  /... ; /a. ; /%2E (lib/uri.c:363)
- uri_construere [build a URI string]: reproduced: 'host/p' ; 'host/'.
  '//' is emitted only after a schema, so a network-path reference
  turns into a relative path naming a different resource
  (reparse_aequalis [equal after re-parse]=0). (lib/uri.c:493)
- uri_construere: reproduced: http://a@b/c@h/a?b#c?x#y. Re-parsed,
  hospes is 'b' and the fragment is spurious. lib/uri.c includes only
  uri.h, via.h, chorda.h and chorda_aedificator.h: url.h [the
  percent-encoding library] is never used. (lib/uri.c:500)
- uri_aequalis [are equal]: reproduced: VERUM (both directions).
  userinfo is never compared, and neither is est_absoluta.
  (lib/uri.c:653)
- uri_portus_default [default port]: reproduced: HTTPS=0, Http=0;
  ws=80, wss=443, ssh=22 are not in the header table (the existing
  probatio_uri.c already asserts ssh=22, so the header is the stale
  side). (lib/uri.c:590)

Low-severity findings (7):

- uri_parse: reproduced: ok=0 but abs=1 and sch='http' are already
  written. _uri_initializare runs first, then fields are filled in as
  parsing proceeds, and the error path never clears them.
  (lib/uri.c:279)
- uri_resolvere: reproduced: http://a/b/c/g/h ; http://a/a/b
  (lib/uri.c:460)
- uri_resolvere: reproduced: http://a/b/c/a. The bytes are copied into
  a NUL-terminated temporary, uri_parse calls strlen on it, and the
  'b' is silently dropped. (lib/uri.c:396)
- uri_via_normalizare: reproduced: /a/b ; / (lib/uri.c:363)
- uri_construere: reproduced: mailto://a@b.com, which re-parses as
  userinfo 'a', hospes 'b.com'. (lib/uri.c:496)
- uri_construere: reproduced: http://ha (the path merges into the
  host). (lib/uri.c:547)
- uri_construere: reproduced: 'http://h' rebuilds as 'http://h/' and
  re-parses with via '/' instead of <nil>, so uri_aequalis=0.
  'http://h/?' and 'http://h/#' both rebuild as 'http://h/' (aequalis
  1, bec[ause; breaks off] (lib/uri.c:551)

Proposed tests [probationes propositae] (9; cases that behave
correctly but are not tested):

- uri_resolvere: the RFC 3986 5.4.2 abnormal-table rows that pass
  today: '../../../g', '../../../../g', '/./g', '/../g', 'g.', '.g',
  'g..', '[breaks off]
- uri_parse: delimiter ordering: 'http://h/p#a?b', 'http://h/p?a#b#c',
  'http://h/p?a?b', '/p#f?q'
- uri_parse: network-path and empty-authority references: '//host/p',
  '///p', 'file:///etc/passwd', 'http:///p', 'http://', 'http://user@/'
- uri_resolvere: relativum [the relative reference] as a
  non-NUL-terminated slice in an exact-size malloc buffer (visible to
  ASan), e.g. 'g?y#s' with mensura 5
- uri_portus_default: chorda [string] slices and NULs: 'httpsXYZ' with
  mensura 5, 'http\0s' mensura 6, {NIHIL,0}, {NIHIL,5}, prefixes
  'httpsx', 'htt', [breaks off]
- uri_via_normalizare: a NIHIL uri, an empty via, '/a/..b' (not a dot
  segment), and uri->via unchanged after the call
- uri_resolvere: aliasing: the result's hospes/schema/userinfo point
  into the base's storage (base->hospes.datum == r->hospes.datum)
- uri_construere: portus [port] edge values: 65535, 70000, 2^32-1, and
  https with an explicit 443
- uri_aequalis / uri_est_absoluta: NIHIL,NIHIL / NIHIL,a / a,a /
  symmetry over a table of pairs / a difference only in the fragment

Probes [sondae]: build/sonda/uri_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: uri: 13 media, 7 humilia, 9 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (13):
- uri_parse: Reproduced: '://h' -> ok=1 abs=1 with schema mensura 0, so est_absoluta ('VERUM si habet schema') is VERUM with no scheme. '1http', 'ht tp' and '+x' are accepted as schemes. (lib/uri.c:199)
- uri_parse: Reproduced: ok=1 abs=0 sch=<nil> via='mailto:a@b.com'. A scheme is recognised only when "://" follows it. (lib/uri.c:198)
- uri_parse: Reproduced: 4294967376 -> 80, 4294967296 -> 0 (reads as absent), 20 nines -> 1661992959, 65536 -> 65536. All return ok=1. _parse_numerum accumulates in unsigned i32 with no bound, so it wra (lib/uri.c:102)
- uri_parse: Reproduced: ok=1 port=0 for all five. 'http://::1/' is also accepted with an empty host and port 0. _parse_numerum returns 0 for garbage, the same value as the URI_PORTUS_NULLUS sentinel, a (lib/uri.c:106)
- uri_parse: Reproduced: ok=1 h='[::1]' port=0. The trailing 'x' is silently dropped, because the bracket branch only looks for ':' after ']' and ignores anything else. (lib/uri.c:270)
- uri_parse: Reproduced: ui='a' h='b@c'. The hospes contains '@', which RFC reg-name never allows. (lib/uri.c:247)
- uri_resolvere: Reproduced: NIHIL. Line 381 rejects mensura == 0 explicitly. (lib/uri.c:381)
- uri_resolvere: Reproduced: http://a/b/c/g:h ; http://a/b/c/http:g (lib/uri.c:198)
- uri_via_normalizare: Reproduced: /a/b ; /a ; /... ; /a. ; /%2E (lib/uri.c:363)
- uri_construere: Reproduced: 'host/p' ; 'host/'. '//' is emitted only after a schema, so a network-path reference turns into a relative path naming a different resource (reparse_aequalis=0). (lib/uri.c:493)
- uri_construere: Reproduced: http://a@b/c@h/a?b#c?x#y. Reparsed, hospes is 'b' and the fragment is spurious. lib/uri.c includes only uri.h, via.h, chorda.h and chorda_aedificator.h: url.h is never used (lib/uri.c:500)
- uri_aequalis: Reproduced: VERUM (both directions). userinfo is never compared, and neither is est_absoluta. (lib/uri.c:653)
- uri_portus_default: Reproduced: HTTPS=0, Http=0; ws=80, wss=443, ssh=22 are not in the header table (the existing probatio_uri.c already asserts ssh=22, so the header is the stale side) (lib/uri.c:590)

HUMILIA (7):
- uri_parse: Reproduced: ok=0 but abs=1 and sch='http' are already written. _uri_initializare runs first, then fields are filled in as parsing proceeds, and the error path never clears them. (lib/uri.c:279)
- uri_resolvere: Reproduced: http://a/b/c/g/h ; http://a/a/b (lib/uri.c:460)
- uri_resolvere: Reproduced: http://a/b/c/a. The bytes are copied into a NUL-terminated temp, uri_parse strlen's it, and the 'b' is silently dropped. (lib/uri.c:396)
- uri_via_normalizare: Reproduced: /a/b ; / (lib/uri.c:363)
- uri_construere: Reproduced: mailto://a@b.com, which reparses as userinfo 'a', hospes 'b.com' (lib/uri.c:496)
- uri_construere: Reproduced: http://ha (the path merges into the host) (lib/uri.c:547)
- uri_construere: Reproduced: 'http://h' rebuilds as 'http://h/' and reparses with via '/' instead of <nil>, so uri_aequalis=0. 'http://h/?' and 'http://h/#' both rebuild as 'http://h/' (aequalis 1, bec (lib/uri.c:551)

PROBATIONES PROPOSITAE (9; casus recte se gerentes sed non probati):
- uri_resolvere - RFC 3986 5.4.2 abnormal table rows that pass today: '../../../g', '../../../../g', '/./g', '/../g', 'g.', '.g', 'g..', '
- uri_parse - delimiter ordering: 'http://h/p#a?b', 'http://h/p?a#b#c', 'http://h/p?a?b', '/p#f?q'
- uri_parse - network-path and empty-authority refs: '//host/p', '///p', 'file:///etc/passwd', 'http:///p', 'http://', 'http://user@/'
- uri_resolvere - relativum as a non-NUL-terminated slice in an exact-size malloc buffer (ASan-visible), e.g. 'g?y#s' with mensura 5
- uri_portus_default - chorda slices and NULs: 'httpsXYZ' with mensura 5, 'http\0s' mensura 6, {NIHIL,0}, {NIHIL,5}, prefixes 'httpsx', 'htt', 
- uri_via_normalizare - NIHIL uri, empty via, '/a/..b' (not a dot segment), and uri->via unchanged after the call
- uri_resolvere - aliasing: the result's hospes/schema/userinfo point into base's storage (base->hospes.datum == r->hospes.datum)
- uri_construere - portus edge values: 65535, 70000, 2^32-1, and https with explicit 443
- uri_aequalis / uri_est_absoluta - NIHIL,NIHIL / NIHIL,a / a,a / symmetry over a table of pairs / fragment-only difference

Sondae: build/sonda/uri_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: commit ec2f8b7cc ("navigator N2.3a: uri_resolvere to the
  RFC 3986 5.4 table (remove_dot_segments, empty path, empty
  reference); uri_parse scheme only as a prefix") and b195fb713
  (network-path references resolved). lib/uri.c
  _invenire_schema_separator (lines 44-70) now requires
  ALPHA *(ALPHA/DIGIT/+/-/.) before "://", so '://h', '1http', 'ht tp'
  and '+x' are no longer schemes; uri_resolvere (line 513) now returns
  the base without fragment for an empty reference instead of NIHIL.
  Still present: _parse_numerum (line 101) accumulates in an i32 with
  no bound and returns 0 for garbage; uri_aequalis compares schema,
  hospes, portus, via but I saw no userinfo comparison; lib/uri.c
  still does not include url.h. Other findings not re-checked.
suggest: rewrite (re-run build/sonda/uri_*.c and keep only what
  still fails: port overflow and garbage, userinfo in aequalis,
  construere escaping, mailto)
