<!-- issue 00815 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# generare joins directive arguments and file path unquoted into a system() line

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/generare.c (runs `/* generare: */` directives found in C files)
platforms: all; Windows cannot run the line at all
found by: audits/2026-12-15/inventory/out/D15.md, section generare (Features), Unit summary item 5

## What is wrong

For each directive, generare builds one string
`GENERARE_FILUM=<path> GENERARE_VERSUS=<n> <instrumenta>/<tool> <arg> <arg>...`
by plain concatenation and passes it to system(). Nothing is quoted or
escaped: a path or argument with a space, quote, `;` or `$` is split
or interpreted by the shell. The `VAR=value cmd` prefix form is POSIX
shell syntax that cmd.exe does not understand.

## Where

- `tools/generare.c:289` `chorda_aedificator_appendere_literis(aed, "GENERARE_FILUM=");`
- `tools/generare.c:298`-`:307` (arguments appended with a single space)
- `tools/generare.c:316` `codex = system(mandatum_cstr);`

## Why it matters

Today directives come from the house's own sources, so this is a
correctness hazard (paths with spaces) more than a security one; it
becomes injection if directives are ever read from other people's
files. It also keeps generare off native Windows.

## Suggested fix

Run the generator through the house process library
(processus_exsequi or similar) with an argument vector and an
environment block, not through system().

## How to verify

A directive whose argument contains a space reaches the generator as
one argument; a test with `;` in an argument runs no second command.
