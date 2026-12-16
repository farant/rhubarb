<!-- issue 00639 | source: audit of 2026-12-15 | written 2026-12-15 -->
# materia's silva oracle parses nm output in macOS form and cannot pass on Linux

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: materia (oracle gate `oraculum-silvae`)
platforms: Linux (certain), Windows (no nm/clang setup at all); macOS works
found by: R03-materia-parsers.md F1

## What is wrong

`materia/oraculum_silvae_struere.sh` builds the pinned silva oracle
(silva taken from an old commit, used as the judge for materia) and
then runs an isolation check ("ISOLATIO"): every undefined symbol in
the oracle's object file must be either defined by the amalgamated
silva object or be on a fixed list of libc names. Both the parsing of
`nm` output and the list are written for macOS only:

- `nm -u ... | sed 's/^_//'` assumes Mach-O output, where each line is
  just `_name`. GNU nm prints `                 U name`, with leading
  spaces and a `U` column, so no line matches the list.
- The list holds Darwin-only names (`__stderrp`, `__chkstk_darwin`);
  glibc's names for the same things (`stderr`, `__fprintf_chk`, ...)
  are absent.
- `nm -gU` is a macOS flag spelling (on GNU nm `-U` means something
  else in recent versions).
- `clang` is hard-coded here and in `materia/coquere.sh`.

On Linux the script therefore stops with "ISOLATIO VIOLATA" and
exit 1, so the gate `oraculum-silvae` (run by
`materia/oraculum_probare.sh`) cannot pass. No reason for the
macOS-only form is written down.

## Where

- `materia/oraculum_silvae_struere.sh:128-131`
  `LIBC="fclose fopen fprintf ... strlen __stderrp`
  `      __chkstk_darwin __sprintf_chk __stack_chk_fail __stack_chk_guard"`
- `materia/oraculum_silvae_struere.sh:133`
  `nm -u "$SEDES/oraculum.o" | sed 's/^_//' | sort -u > "$SEDES/poscenda.txt"`
- `materia/oraculum_silvae_struere.sh:134`
  `nm -gU "$SEDES/amalgama.o" | awk '{print $3}' | sed 's/^_//' | sort -u \`
- `materia/oraculum_silvae_struere.sh:117, 122, 145` (`clang ...`)
- `materia/coquere.sh:47, 55, 62` (`clang ...`)
- `materia/oraculum_probare.sh:31` (gate tag `oraculum-silvae`)

## Why it matters

materia is the syntax-tree substrate under every parser; this is its
outside judge. On any non-Mac machine the judge cannot be built, so
the gate is red for a reason that has nothing to do with materia, and
a Linux port cannot run it at all.

## Suggested fix

Take the symbol name as the last field (`awk '{print $NF}'`, or
`nm -u -j` where supported), strip a leading `_` only on Darwin, use
`nm -g --defined-only` on GNU, and keep one libc list per platform
(pin the Linux list beside the macOS one). Let the compiler come from
`$CC` with clang as the default.

## How to verify

Run `materia/oraculum_silvae_struere.sh` in the Linux container
(`porta_linux.sh` image); it should build the oracle without
"ISOLATIO VIOLATA", and still fail if a non-libc symbol is added on
purpose.
