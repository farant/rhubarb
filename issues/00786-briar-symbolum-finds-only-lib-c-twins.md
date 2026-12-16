<!-- issue 00786 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# briar's symbol lookup finds definitions only in lib/x.c, so client-root and platform symbols answer not-found

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: briar/fontes/briar_symbolum.c (used by tools/briar_spectator.c)
platforms: all
found by: inventory/out/D11.md, section briar_symbolum (Missing, first
  item, and Notes) and "Five most notable things" item 2

## What is wrong

`briar_symbolum_quaerere` (answers "where is this house symbol
defined" for the briar viewer, briar-spectator) finds the source file
that defines a header's symbols by one fixed rule in `_geminum`
("twin"): header `x.h` -> `lib/x.c`. Anything else answers not-found.

But briar treats other places as first-class parts of the corpus
everywhere else: the client roots `materia/fontes/`, `toml/fontes/`
and `xml/fontes/` (listed in `SILEX_RADICES_CLIENTIUM`), where the .c
sits beside its .h, and the platform bodies such as `lib/x_macos.m` or
`lib/x_posix.c`. briar derives these headers for scripts, lists and
amalgamates them, but when a reader clicks one of their symbols in the
viewer the page says it is not defined.

## Where

- `briar/fontes/briar_symbolum.c:75-92` `_geminum`:
  `chorda_aedificator_appendere_literis(a, "lib/");` ... the header
  name minus `h` ... `chorda_aedificator_appendere_literis(a, "c");`
- `briar/fontes/briar_symbolum.c:180-184`
  `si (!silex_fons_existit(...)) { redde r;   /* caput sine gemello - non vitium */ }`
- `lib/silex.c:35-39` `SILEX_RADICES_CLIENTIUM[] = { "materia/fontes/", "toml/fontes/", "xml/fontes/", NIHIL }`

## Why it matters

A thistle using `toml.h` or `xml_documentum.h` (both derived for it by
briar) gets a literate page in which those symbols cannot be followed
to their definitions, with no sign that this is a gap rather than a
missing definition. The same holds for any function whose body lives
only in a platform file.

## Suggested fix

Resolve the twin through the corpus: for a header under a client root,
try the .c beside it; for `include/x.h`, try `lib/x.c` and then the
platform variants the closure would pick (`lib/x_<platform>.c` / `.m`).
`silex` already knows which source belongs to which header for the
closure; reuse that rather than a second rule.

## How to verify

Add a case to `briar/probationes/probatio_briar_spectator.c` asking
for a symbol from `toml.h` (for example `toml_legere`) and one from a
platform body; both should be found with the right path and line.
