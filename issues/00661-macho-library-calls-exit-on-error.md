<!-- issue 00661 | source: audit of 2026-12-15 | written 2026-12-15 -->
# macho library prints and calls exit(1) instead of returning an error

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/macho.c (Mach-O file parser)
platforms: all
found by: R09-lib-m-o.md F1

## What is wrong
Four paths in the library print to standard output with imprimere (the
house name for printf) and then call exire(I) (the house name for
exit(1)), ending the caller's whole process. The rest of the file
reports errors properly through _macho_error_ponere and returns NIHIL
(NULL).

## Where
- `lib/macho.c:161-164` big-endian magic: `imprimere("ERROR: Big-endian Mach-O non sustentum\n"); ... exire(I);`
- `lib/macho.c:355-359` fat file with more than one architecture:
  `imprimere("ERROR: Fat binary cum %d architecturis non sustentum nunc\n", ...); ... exire(I);`
- `lib/macho.c:536-540` in macho_ex_memoria, file not single:
  `imprimere("ERROR: Speratus filum singulum, invenit %d imagines\n", ...); exire(I);`
- `lib/macho.c:558-562` the same in macho_aperire

## Why it matters
A library that exits cannot be used safely by a long-running program
(an editor, a server, a test runner): one odd input file kills it, and
the message goes to stdout, not stderr. Together with
macho-fat-header-read-wrong-byte-order, every real universal binary
triggers one of these exits.

## Suggested fix
Replace each imprimere + exire pair with
`_macho_error_ponere("..."); redde NIHIL;` (or FALSUM for the b32
check), as the rest of the file does.

## How to verify
grep -n 'exire' lib/macho.c should find nothing. A test that passes a
fat or byte-swapped header to macho_ex_memoria should get NIHIL and a
readable error, and the test runner should keep running.
