<!-- issue 00807 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# figura exports a public function named plain "pingere", with no library prefix

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/figura.h, lib/figura.c (figure registry and painters)
platforms: all
found by: inventory/out/L07.md, section figura, Notes (first bullet)

## What is wrong

The figura library's entry point for painting is declared as
`pingere` ("to paint"), a bare common Latin verb in C's single global
namespace. Every other public function in the house carries its
library's prefix (figura_*, fons_*, ...).

## Where

- `include/figura.h:123` `pingere (`
- `lib/figura.c:257` `pingere (`
- `include/mandatum.h:3` refers to it: `Effusio PURA functionis pingere`

## Why it matters

Any other unit (or a vendored file) that defines a function or static
named `pingere` collides at link time or shadows it; "pingere" is the
natural name for a local painter in a dozen house modules. It also
breaks the prefix rule that briar, silva and the doc generator rely on
to map a symbol to its library.

## Suggested fix

Rename to `figura_pingere` (and update callers and mandatum.h's
comment). If the short name is wanted for reading, keep it as a macro
in figura.h only.

## How to verify

`grep -rn '\bpingere *(' include lib` finds only the prefixed name; the
figura tests and the programs that paint through it still build.
