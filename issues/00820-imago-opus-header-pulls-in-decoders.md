<!-- issue 00820 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# imago_opus.h includes imago.h, so code that only scales drags in the image decoders

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: include/imago_opus.h (image scale, crop and fill operations)
platforms: all
found by: inventory/out/L09.md, section imago_opus, Notes (first
  bullet, "Hazard") and Unit summary finding 3

## What is wrong

`imago_opus.h` includes `imago.h`, the decoder dispatch header (JPEG,
PNG loading). The only thing imago_opus's declarations need from it is
the `Imago` type, which lives alone in `imago_typus.h`. imago_typus was
split out precisely so that code which only handles pixels does not
pull in the decoders, and imago_orientatio's header says it was placed
outside imago_opus for exactly this reason. imago_opus itself still
carries the old coupling.

## Where

- `include/imago_opus.h:11` `#include "imago.h"`
- `include/imago_opus.h:48, 71, 97, 125, 141` the declarations: they
  use only `Imago` (grep of the header finds no other imago.h name)
- `include/imago_orientatio.h:16-18` `SEDES: non in imago_opus, cuius
  caput imago.h includit (decodificatores trahit); hic solum
  imago_typus.h` ("not in imago_opus, whose header includes imago.h
  (drags in the decoders); here only imago_typus.h")

## Why it matters

Any unit that only scales or crops (icones, thumbnails, screenshot
tests) inherits the decoder headers and, through aedilis's include
closure, likely the decoder bodies in its build. Builds are larger and
slower and dependency lists say more than is true.

## Suggested fix

Replace `#include "imago.h"` with `#include "imago_typus.h"` in
imago_opus.h, then fix any .c file that was getting imago.h only
through imago_opus.h by including imago.h itself.

## How to verify

After the change, the whole tree still compiles; the include closure
that aedilis reports for a scale-only user (for example icones) no
longer lists imago.h or the decoder bodies.
