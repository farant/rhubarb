<!-- issue 00874 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# uri doc page says only its tests use it; url doc page omits url_viam_decodificare and most users

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/uri.html, docs/bibliothecae/url.html
platforms: documentation
found by: inventory/out/L21.md, sections uri (Notes) and url (Notes); unit summary finding 4

## What is wrong
- uri.html says "Only its tests call it today." Three libraries include
  uri.h: http_vocatio, navigator_petitio and vicipaedia. The page also
  does not mention that the resolver (`uri_resolvere`) was rewritten in
  2026-10 to do RFC 3986 remove_dot_segments itself, while
  `uri_via_normalizare` still goes through the file-path normalizer
  (that defect itself is tabularium ticket 01M5AJXXZMB65017W6YBDHHAN9,
  "uri: thirteen medium and seven low-severity findings").
- url.html does not mention `url_viam_decodificare` (decode a path,
  where `+` stays `+`), added 2026-10-27 after vicipaedia's "C++"
  became "C  ", and names only hospitium as a user; admissio,
  navigator_paginae and vicipaedia also use url.h.

## Where
- `docs/bibliothecae/uri.html:16` "... Only its tests call it today."
- `grep -rln '"uri.h"' lib tools apps`: lib/http_vocatio.c,
  lib/navigator_petitio.c, lib/vicipaedia.c
- `include/url.h:71` `url_viam_decodificare (`; absent from
  `docs/bibliothecae/url.html` (0 matches)
- `grep -rln '"url.h"' lib tools apps`: lib/hospitium.c, lib/admissio.c,
  lib/navigator_paginae.c, lib/vicipaedia.c

## Why it matters
The distinction between form decoding (`+` is a space) and path
decoding (`+` is a plus) is the one thing a caller of url.h must get
right, and it is the function the page leaves out. The uri page
understates how much depends on the library.

## Suggested fix
Regenerate both pages from the headers; on url.html say plainly which
decoder to use for paths and which for query strings.

## How to verify
Both pages name every public function of their header and list the
current users.
