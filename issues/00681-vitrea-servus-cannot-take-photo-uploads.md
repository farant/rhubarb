<!-- issue 00681 | source: audit of 2026-12-15 | written 2026-12-15 -->
# vitrea_servus fixes requests at 1 MB and gives no way to add a route, so it cannot take a phone photo

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: vitrea_servus (include/vitrea_servus.h, lib/vitrea_servus.c)
platforms: all
found by: X6-phone-lane.md F2 (and F3 for the 1 MB default)

## What is wrong

`vitrea_servus` (the house's server for an app page: it serves a
capsula, i.e. the page and its assets, and the `internuntius`
method registry, over a `hospitium`, the house HTTP server) creates
its own hospitium and copies only three settings into it: host,
port and access logging. Everything else is left at zero, which
means the defaults: `petitio_maxima` (largest request) is 1 MB,
and the temporary directory is `$TMPDIR` or `/tmp`.

Its configuration has no field for either, and the header gives no
accessor for the inner hospitium, so a caller cannot:

- raise the request limit;
- mount a route of its own, such as `POST /photo` taking
  `multipart/form-data` (hospitium already parses multipart and
  streams files to disk; vitrea_servus just does not let it be
  reached).

Its only write path is `POST /internuntius` with a JSON body. A
phone photo of 3-6 MB is refused with 413 before the body is read;
sent as base64 inside JSON it is larger still.

The phone page planned for the game (pairing by QR, then a page on
the phone that sends a sentence and a photo) is exactly what
vitrea_servus was built for on the pairing side (apps/forum uses it
that way), so this limit blocks the planned use, not a corner case.

## Where

- `include/vitrea_servus.h:66-88` the configuration: `capsula`,
  `via_initialis`, `praebitor`, `praebitor_datum`, `hospes`,
  `tessera`, `portus`, `acta_accessus`; no request limit, no
  temporary directory.
- `include/vitrea_servus.h:118-127` the only accessors:
  `vitrea_servus_portus`, `vitrea_servus_internuntius`.
- `lib/vitrea_servus.c:566-569`
  `memset(&cfg, ZEPHYRUM, magnitudo(cfg));`
  `cfg.hospes         = configuratio->hospes;   /* NIHIL = loopback */`
  `cfg.portus         = configuratio->portus;`
  `cfg.acta_accessus  = configuratio->acta_accessus;`
- `include/hospitium.h:75` `i32  petitio_maxima;              /* 0 = 1MB (413 super) */`;
  `include/http.h` `HTTP_PETITIO_MAXIMA_DEFALTA (M * M)` and
  "Content-Length > petitio_maxima tamen 413 ante corpus".
- `lib/vitrea_servus.c:586-587` the one POST route,
  `"/internuntius"`.

## Why it matters

Without a change, the phone page must skip vitrea_servus and copy
its token-to-cookie pairing step (about 40 lines,
vitrea_servus.c:420-445) into a bare hospitium, as apps/exemplar
does for its upload form. Two copies of the pairing code is the
thing the strata were meant to avoid. On Windows the inherited
`/tmp` default is a second problem (see the class issue
`home-and-tmp-assumed-posix`).

## Suggested fix

Either or both, a few lines each:

- add `petitio_maxima` and `directorium_temporarium` to
  `VitreaServusConfiguratio` and copy them into `cfg`;
- add `Hospitium* vitrea_servus_hospitium(VitreaServus*)` so an app can
  `hospitium_praebere` its own routes. The token-cookie check lives
  in vitrea_servus's own handlers (vitrea_servus.c:420-445), so a
  route added this way is not guarded by it; expose the check as a
  function (e.g. `vitrea_servus_admissus(servus, colloquium)`) and
  say in the header that added routes must call it.

## How to verify

A test in `probationes/probatio_vitrea_servus.c` that creates a
server with a 16 MB limit and an added `POST /mittere` route, posts
a 5 MB multipart body with the token cookie and gets 200 with the
file retained, and gets 401/403 without the cookie.
