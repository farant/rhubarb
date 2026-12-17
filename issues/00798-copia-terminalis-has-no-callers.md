<!-- issue 00798 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# copia_terminalis (OSC 52) is called by nothing but its own test

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/copia_terminalis.c, include/copia_terminalis.h
platforms: all
found by: inventory/out/L05.md, section copia_terminalis, Notes; unit finding 2

## What is wrong

copia_terminalis builds the OSC 52 escape that asks a terminal to put
text on the clipboard. Its header ties it to eventus B3b-ii, but no
library, app or tool calls `copia_terminalis_componere`; the only
files naming it are its header, body, test and the generated test
list.

## Where

- `include/copia_terminalis.h:1-2` `/* copia_terminalis.h - Scriptura copiae (clipboard) terminalis: OSC 52` / `* (eventus B3b-ii; spec Q25)`
- whole-tree grep for `copia_terminalis`: include/copia_terminalis.h, lib/copia_terminalis.c, probationes/probatio_copia_terminalis.c, compile_tests_fontes_generata.sh only

## Why it matters

Either the terminal app's "copy" was meant to use it and the wiring
was never done (a missing feature presented as finished), or it is
dead code carried in the build and the docs.

## Suggested fix

Fran to decide: wire it into the terminal (terminale / vicus_terminalis
copy path), or retire the library, its test and its doc page.

## How to verify

After the decision, grep finds a caller, or finds nothing at all.
