<!-- issue 00690 | source: audit of 2026-12-15 | written 2026-12-15 -->
# biblia_dr.c is one 4.6 MB string literal, perhaps beyond MSVC's limit

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: guess
area: lib/biblia_dr.c (Douay-Rheims Bible text tables)
platforms: Windows (MSVC); others accept it
found by: R07-lib-a-c.md F9

## What is wrong

The whole Douay-Rheims text is one array initialised from 35,812
adjacent string literals, which the compiler joins into one literal of
about 4.6 MB. Microsoft documents a maximum length for a string literal
after concatenation (about 64 KB, per R07; not re-checked here). The
house build passes -Wno-overlength-strings (aedilis.stml:53) to silence
C89's 509-character limit on gcc and clang, but MSVC's limit is a hard
one if it applies.

## Where

- `lib/biblia_dr.c:11` `hic_manens constans character textus_dr[] =`
  (a static constant char array)
- `lib/biblia_dr.c:12` onward: 35,812 lines that begin with a literal
  (file is 73,097 lines; last changed in c5ffc64e9, 2026-10-21)
- not in tools/windows/exspectata_msvc.txt

## Why it matters

The Windows gate runs `cl /Zs` (syntax only, see
`windows-gate-checks-syntax-only`) and the file is not pinned, so it
apparently passes /Zs; but whether a full compile accepts it is not
known. If it does not, everything that needs the Bible text fails to
build on Windows.

## Suggested fix

None until a real `cl /c lib/biblia_dr.c` is tried. If it fails, emit
the text as a char array initialiser ({ 'I','n',... } or numeric
bytes), or split it into one literal per book with a table of
pointers.

## How to verify

On Windows, `cl /nologo /c /Ilib /Iinclude lib/biblia_dr.c` and note
whether it reports C2026 ("string too big") or similar.
