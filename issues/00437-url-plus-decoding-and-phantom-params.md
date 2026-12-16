<!-- issue 00437 | source: tabularium 01M5AJY01TM0JK7C9VCDKVJK0D | written 2026-12-15 -->
# url: two medium-severity findings and ten proposed tests (library audit of 2026-10-18)

slug: url-plus-decoding-and-phantom-params
tabularium id: 01M5AJY01TM0JK7C9VCDKVJK0D
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, url, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (2):

- url_decodificare [percent-decode]: reproduced: a+b -> 612062, + ->
  20, ++ -> 2020 (form semantics, the same as Python's unquote_plus).
  'SONDA: exitus 0 · ASan: nulla' [probe exit 0, ASan: nothing].
  (lib/url.c:165)
- url_params_parse [parse query parameters]: reproduced: "a=1&" ->
  numerus [count] 2 [a]=[1] [N:]=[N:]; "&a=1" -> numerus 2; "&&" ->
  numerus 3; "&" -> numerus 2. Phantom pairs have empty keys and values
  and cannot be told apart from a [the text breaks off here in the
  original] (lib/url.c:308)

Proposed tests [probationes propositae] (10; cases that behave
correctly but are not tested):

- url_decodificare: truncated escapes ("%", "%4", "abc%", "x%2",
  "100%") and invalid hex ("%zz", "%G0", "%-1", "% 1", "%%", "%4g"),
  each in [breaks off]
- url_codificare [percent-encode]: all 256 single bytes plus the
  0..255 string (mensura 636), compared byte for byte with quote(b,
  safe='')
- url_decodificare: round trip decodificare(codificare(x)) == x on
  random byte strings weighted toward '%', '+' and NUL
- url_params_parse: no '=' ("a", "a&b"), an empty key ("=v"), several
  '=' ("a=b=c" -> [a]=[b=c]), and the result's datum NIHIL for empty
  keys a[breaks off]
- url_params_parse: percent-decoding and '+' in keys and values
  ("a=%3D&b=%26", "q=a+b"), duplicates kept in order, ';' not a
  separator, the[breaks off]
- url_params_construere [build a query string]: '=', '&', ' ', '+',
  '%', '#', NUL and 0xFF in keys and values; empty key and value
  ("=x", "k=", "=&="); round trip parse [breaks off]
- url_params_construere: numerus 0 with non-NIHIL arrays; claves
  [keys] NIHIL with numerus > 0; valores [values] NIHIL alone
- url_codificare: embedded NUL ("a\0b\0" -> "a%00b%00"), an empty
  input with a non-NIHIL datum, an all-unreserved input returned as a
  fres[h copy; breaks off]
- url_params_construere: an encoded total length >= 2^32 with a small
  numerus (the longitudo_totalis [total length] wrap at
  lib/url.c:221-233)
- url_decodificare (via hospitium [the house web server]): a static
  file request with '+' in the path, e.g. GET /static/c++.html for an
  existing file

Probes [sondae]: build/sonda/url_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: url: 2 media, 10 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (2):
- url_decodificare: Reproduced: a+b -> 612062, + -> 20, ++ -> 2020 (form semantics, equal to unquote_plus). 'SONDA: exitus 0 · ASan: nulla'. (lib/url.c:165)
- url_params_parse: Reproduced: "a=1&" -> numerus 2 [a]=[1] [N:]=[N:]; "&a=1" -> numerus 2; "&&" -> numerus 3; "&" -> numerus 2. Phantom pairs have empty keys and values and cannot be told apart from a  (lib/url.c:308)

PROBATIONES PROPOSITAE (10; casus recte se gerentes sed non probati):
- url_decodificare - truncated escapes ("%", "%4", "abc%", "x%2", "100%") and invalid hex ("%zz", "%G0", "%-1", "% 1", "%%", "%4g"), each in 
- url_codificare - all 256 single bytes plus the 0..255 string (mensura 636), compared byte for byte with quote(b, safe='')
- url_decodificare - round trip decodificare(codificare(x)) == x on random byte strings weighted toward '%', '+' and NUL
- url_params_parse - no '=' ("a", "a&b"), empty key ("=v"), several '=' ("a=b=c" -> [a]=[b=c]), and the result's datum NIHIL for empty keys a
- url_params_parse - percent-decoding and '+' in keys and values ("a=%3D&b=%26", "q=a+b"), duplicates kept in order, ';' not a separator, the
- url_params_construere - '=', '&', ' ', '+', '%', '#', NUL and 0xFF in keys and values; empty key and value ("=x", "k=", "=&="); round trip parse
- url_params_construere - numerus 0 with non-NIHIL arrays; claves NIHIL with numerus > 0; valores NIHIL alone
- url_codificare - embedded NUL ("a\0b\0" -> "a%00b%00"), an empty input with a non-NIHIL datum, an all-unreserved input returned as a fres
- url_params_construere - encoded total length >= 2^32 with small numerus (longitudo_totalis wrap at lib/url.c:221-233)
- url_decodificare (via hospitium) - static file request with '+' in the path, e.g. GET /static/c++.html for an existing file

Sondae: build/sonda/url_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: commit b2ba501e3 added url_viam_decodificare
  (include/url.h:68-73: path decoding where '+' stays '+'), with
  lib/url.c decodificare(..., plus_spatium) at line 122; so callers
  that decode paths have a correct choice, while url_decodificare
  keeps form semantics (now documented). Whether hospitium's static
  file path uses the new function was not checked. url_params_parse
  (lib/url.c about 314-320) still counts pairs as number of '&' + 1,
  so the phantom empty pairs remain.
suggest: rewrite (drop the '+' finding, keep the phantom-pairs
  finding)
