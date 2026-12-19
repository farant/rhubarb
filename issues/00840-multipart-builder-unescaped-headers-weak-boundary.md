<!-- issue 00840 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# multipart builder pastes names unescaped into headers, uses a time-seeded boundary and drops fields silently

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low (no caller today; would be medium the day one appears)
confidence: sure
area: lib/multipart.c (multipart/form-data request-body builder)
platforms: all
found by: inventory/out/L12.md, multipart, "state:" line, "### Missing" (first three bullets, which describe defects of the existing code) and "### Notes"; probes in probationes/fixa/sondae_auditus/multipart_*.c

## What is wrong
Three hazards in the builder for multipart/form-data bodies:

1. Header injection. Field names, file names and content types are
   written into the part headers verbatim between quotes or after
   `Content-Type: `. A `"` in a name ends the quoted string early; a CR
   or LF in a file name or content type starts a new header, or with
   CRLF CRLF starts the body. Nothing escapes or refuses them. The
   audit probe `multipart_iniectio.c` builds exactly these cases
   (`x"; filename="evil.exe`, `a\r\nContent-Type: text/html`,
   `image/png\r\nX-Injected: 1`).
2. A predictable boundary. The 32-character boundary comes from a
   linear congruential generator seeded with `time(NIHIL)`, so two
   builders made in the same second share a boundary, and nothing
   checks that the boundary does not occur inside the data (probe
   `multipart_boundary_collisio.c`). A file that happens to contain
   the boundary line splits the body.
3. Silent loss. After 32 fields (`MULTIPART_MAX_CAMPI`, private to the
   body) further adds return without effect, and NIHIL arguments are
   ignored the same way (probes `multipart_campi_max.c`,
   `multipart_nihil_silens.c`); the caller cannot tell.

## Where
- `lib/multipart.c:69` `seed = (i32)time(NIHIL);` and `:71-74` the LCG loop
- `lib/multipart.c:19` `#define MULTIPART_MAX_CAMPI XXXII`
- `lib/multipart.c:166-169` `si (aed->numerus_campi >= MULTIPART_MAX_CAMPI) { redde; }` (and again at :199)
- `lib/multipart.c:282-284` `addere_cstr(builder, "Content-Disposition: form-data; name=\"");` `addere_chorda(builder, campus->nomen_campi);`
- `lib/multipart.c:295-299` the same for `filename=\"` with `campus->nomen_fasciculi`
- `lib/multipart.c:303-305` `addere_cstr(builder, "Content-Type: ");` `addere_chorda(builder, campus->content_type);`

No file outside its test and the audit probes includes multipart.h.
Its parser twin, lib/multipartita.c, is sound and shares no code.

## Why it matters
The library has no user now, so nothing is exploitable today. But it
is listed and documented as the way to build uploads; the first caller
that passes a user-chosen file name gets header injection, and two
uploads in one second get identical boundaries.

## Suggested fix
Refuse (return an error) names and types containing `"`, CR, LF or NUL,
or percent-encode file names per RFC 7578 section 4.2. Draw the
boundary from moneta (`moneta_octeti_fortuiti` or a nanoid) and check
it against every part's bytes, redrawing on a hit. Make the add
functions return b32 and report overflow and NIHIL arguments. Or, as
the inventory asks Fran, drop the library since nothing uses it.

## How to verify
Rerun the ten probes in probationes/fixa/sondae_auditus/multipart_*.c:
the injection cases should be refused, two builders in one second
should differ in boundary, and the 33rd field should report failure.
Add these as cases in probatio_multipart.c.
