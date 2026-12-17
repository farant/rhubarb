<!-- issue 00372 | source: tabularium 01M56KRVG2PRHYFQQ1Y7EXNX7R | written 2026-12-15 -->
# url + base64 + http: i32 sizes wrap (encoding, params) and writes go past the buffer; http Location '/' over-reads and a '://' in the query is taken as absolute

slug: url-base64-http-size-wrap-redirect
tabularium id: 01M56KRVG2PRHYFQQ1Y7EXNX7R
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, url, base64, http, alta
anchored to: lib/url.c, lib/base64.c, lib/http.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[high] url_codificare [percent-encode]: 3*n wraps to 2, an allocation
of 2, a write of 3n (lib/url.c:87/105). url_params_parse /
url_params_construere: magnitudo(chorda)*numerus [size of a string
struct times count] wraps to 16 (url.c:300/343, 211/217).
build/sonda/url_cod_involutio.c, url_params_parse_involutio.c,
url_construere_involutio.c.

[high] base64_codificare [encode]: longitudo_codificata [encoded
length] wraps to 0 -> piscina_allocare(0) [pool allocate] gives NIHIL,
a write to NIHIL (base64.c:47/105/120); or to 4 -> a write past the end
(buffer 65536).

[high] http _resolvere_url_relativum [resolve a relative URL]: a
one-character Location ('/') - 'i < location.mensura - 2' wraps, reads
past the end (lib/http.c:1821). build/sonda/http_r1.c.

[high] http: a relative Location with '://' anywhere (e.g. in the
query) is treated as absolute and sent to the host named in the query
(http.c:1820-1838; the same disease as uri_parse).
build/sonda/http_r6.c.

## Notes
(none)

## Original (Latin)
titulus: url + base64 + http: mensurae i32 involvuntur (codificare, params) -> scriptura ultra alveum; http Location '/' supra legit, '://' in quaestione ut absoluta (redirectio ad hospitem alienum)

corpus: [high] url_codificare: 3*n involvitur ad II, allocatio II, scriptura 3n (lib/url.c:87/105). url_params_parse / url_params_construere: magnitudo(chorda)*numerus involvitur ad XVI (url.c:300/343, 211/217). build/sonda/url_cod_involutio.c, url_params_parse_involutio.c, url_construere_involutio.c.
[high] base64_codificare: longitudo_codificata involvitur ad 0 -> piscina_allocare(0) NIHIL, scriptura ad NIHIL (base64.c:47/105/120); aut ad IV -> scriptura ultra (alveus 65536). 
[high] http _resolvere_url_relativum: Location unius characteris ('/') - 'i < location.mensura - II' involvitur, legit ultra (lib/http.c:1821). build/sonda/http_r1.c.
[high] http: Location relativa cum '://' ubicumque (e.g. in quaestione) ut absoluta tractatur et ad hospitem in quaestione nominatum mittitur (http.c:1820-1838; idem morbus ac uri_parse). build/sonda/http_r6.c.

## Audit (2026-12-15)
verdict: partly done (cannot tell for url)
evidence: lib/base64.c:47 still `redde ((mensura_originalis + II) /
  III) * IV;` with no overflow guard. lib/http.c:1866-1867 still treats
  any Location containing "://" anywhere as absolute (`per (i = 0; i <
  location.mensura - II; i++)`, which also still wraps for a
  one-character Location). url_codificare now counts the output
  length byte by byte (lib/url.c:80-92) instead of 3*n; whether a sum
  can still wrap, and the url_params items, were not checked. Not run.
suggest: keep (rewrite the url part after a re-run of its probes)
