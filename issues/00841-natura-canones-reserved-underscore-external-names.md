<!-- issue 00841 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# natura_canones.h exports six functions whose names begin with an underscore

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/natura_canones.h, natura_canones.c, natura_canones_emissio.c
platforms: all compilers (formally undefined behaviour in C89)
found by: audits/2026-12-15/inventory/out/D16.md, section natura_canones (Notes)

## What is wrong

The natura_canones tool is split over two .c files, so its shared
functions are declared in natura_canones.h with external linkage. Six
of them keep the house's `_name` spelling for private helpers:
`_kebab_scribere`, `_elementum_inspicere`, `_canonem_emittere`,
`_elementum_aedificare`, `_nodus_individuum_est`,
`_censum_seminum_scribere`. C89 (7.1.3) reserves identifiers that
begin with an underscore at file scope, so external functions named
this way are formally undefined behaviour and can clash with a C
library's own names. It also breaks the house habit that an
underscore name is static (interior).

## Where

- `tools/natura_canones.h:102` `_kebab_scribere (`
- `tools/natura_canones.h:108` `_elementum_inspicere (`
- `tools/natura_canones.h:130` `_canonem_emittere (`
- `tools/natura_canones.h:159` `_elementum_aedificare (`
- `tools/natura_canones.h:170` `_nodus_individuum_est (`
- `tools/natura_canones.h:181` `_censum_seminum_scribere (`

## Why it matters

Low today (it compiles and links), but a linter enforcing "underscore
means interior" will flag it, and a reader assumes these are private.

## Suggested fix

Rename them with a tool prefix (`nc_kebab_scribere` and so on) in the
header and both .c files.

## How to verify

`grep -n '^_' tools/natura_canones.h` prints nothing; the tool and
probatio_natura_canones still build and pass.
