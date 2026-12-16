<!-- issue 00819 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# hpack.h and html_lexema.h opening comments describe finished work as future

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/hpack.h (HTTP/2 header compression), include/html_lexema.h
  (HTML lexer)
platforms: documentation only
found by: inventory/out/L09.md, sections hpack and html_lexema, Notes;
  Unit summary finding 5

## What is wrong

hpack.h: the file's opening comment describes "Gradus I" (stage I,
http2-plan T1: integers, Huffman strings, static table) and says
"Tabula dynamica, decodator et codificator: T2" as if still to come.
The dynamic table, decoder and encoder are in the same header further
down (a "T2" section) and are implemented and tested against RFC 7541
Appendix C and the hpack-test-case corpus.

html_lexema.h: the contract says decoded values are the tree stage's
job "(html_arbor, futurus)" ("html_arbor, future"). html/fontes/
html_arbor.c exists and uses this lexer.

## Where

- `include/hpack.h:6-8` `Gradus I (http2-plan T1): primitiva ...
  Tabula dynamica, decodator et codificator: T2. */`
- `include/hpack.h:74` ` * T2: tabula dynamica, decodator, codificator`
  and `:111` `hpack_tabulam_creare (`
- `include/html_lexema.h:28-29` `valores cocti = cura gradus arboris` /
  `(html_arbor, futurus).`
- `html/fontes/html_arbor.c` (present)

## Why it matters

Both are the first lines a reader (or doc generator) sees; each
undersells what the library provides.

## Suggested fix

hpack.h: describe the whole library in the opening comment (primitives
and the dynamic-table codec) and drop the stage wording. html_lexema.h:
replace "futurus" with a pointer to html/fontes/html_arbor.c.

## How to verify

Read both opening comments against the declarations below them and
`ls html/fontes/html_arbor.c`.
