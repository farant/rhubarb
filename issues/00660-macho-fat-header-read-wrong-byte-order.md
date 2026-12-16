<!-- issue 00660 | source: audit of 2026-12-15 | written 2026-12-15 -->
# macho refuses real fat (universal) binaries because it reads the big-endian fat header in host order

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: lib/macho.c (Mach-O file parser)
platforms: all little-endian hosts (x86-64, arm64: every machine the house runs on)
found by: R09-lib-m-o.md F1

## What is wrong
A fat (universal) Mach-O file begins with a header that is stored
big-endian on disk (Apple's fat.h; this is from the format, not from a
test here). macho.c reads the magic word with a plain host-order load.
On a little-endian host a real fat file's magic 0xcafebabe therefore
reads as 0xbebafeca, which the code names MACHO_MAGICA_FAT_BYTESWAP and
treats as "big-endian Mach-O, not supported": it prints an error and
exits the process. The MACHO_MAGICA_FAT branch is reached only by a
file whose fat header was itself byte-swapped, which real tools do not
write. The architecture count (numerus_architecturae) is also read
without a swap. Beyond that, a fat file with more than one
architecture is refused outright (a "temporary limitation" with no
reason or date), and that refusal also exits.

## Where
- `lib/macho.c:334` `magica = *(constans i32*)datum;`
- `lib/macho.c:154-164` the BYTESWAP check, ending in
  `imprimere("ERROR: Big-endian Mach-O non sustentum\n"); ... exire(I);`
- `lib/macho.c:340` `si (magica == MACHO_MAGICA_FAT || magica == MACHO_MAGICA_FAT_64)`
- `lib/macho.c:351` `filum->numerus_imago  = header_crassus->numerus_architecturae;`
- `lib/macho.c:353` `/* LIMITATIO TEMPORARIA: solum una architectura */`
- `include/macho.h:74-80` the magic constants

## Why it matters
Every universal binary Apple's toolchain produces (and most system
binaries on macOS) would be refused, and the caller's process would
end instead of receiving an error. No test covers the fat path (grep of
probationes/probatio_macho*.c for crass|fat|cafe|bebafe finds nothing),
so the fault is invisible.

## Suggested fix
Read the fat header (magic, count, and each fat_arch entry) as
big-endian, swapping on little-endian hosts; treat 0xbebafeca read in
host order as a fat file, not as an unsupported one. Return an error
instead of exiting for more than one architecture (see
macho-library-calls-exit-on-error), or support several. Add a test
with a small two-architecture fixture.

## How to verify
Build a universal binary (`clang -arch arm64 -arch x86_64`) and open it
with macho_filum_aperire: today the process prints the big-endian error
and exits 1; after the fix it should return a MachoFilum with
est_crassus true and the right count.
