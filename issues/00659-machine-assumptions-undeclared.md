<!-- issue 00659 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Type sizes, byte order and float format are assumed and nowhere declared or checked

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: include/latina.h, include/postulata_*.h, and readers across lib/
platforms: all today in principle; no machine in use breaks it (x86-64
  and arm64, both little-endian, IEEE-754, 8-bit bytes, 32-bit int)
found by: X4-libc-crt-assumptions-arena.md F1, F2, F3; further
  instances from X5-first-milestone.md F4

This is a CLASS issue: one file for every place where the code relies
on a property of the machine that C89 does not promise and the house
does not write down. Related class issues owned elsewhere:
`long-is-32-bit-on-windows` (the LLP64 'long' instances) and
`silva-type-sizes-fixed-to-apple-arm64` (silva's model of target type
sizes). Those are not repeated here.

## What is wrong

The house has a set of "postulata" headers (include/postulata_*.h,
six files: posix, atomica, neon, macos, ios, android) whose job is to
declare what a file requires. All six declare toolchain or
platform-header requirements (for example `_DEFAULT_SOURCE` for glibc,
or `inline` for the Apple SDK). None declares anything about the
machine itself.

Yet the code assumes, without saying so and without any check:

1. A byte is 8 bits.
2. `short` is exactly 16 bits and `int` exactly 32: the fixed-width
   names in latina.h are plain typedefs (`i16` = unsigned short,
   `i32` = unsigned int, `s32` = signed int).
3. A 64-bit integer type exists: `i64`/`s64` are `long long`, which is
   not C89. The flag table quietly admits it with `-Wno-long-long`.
4. `float` and `double` are IEEE-754 binary32 and binary64, 4 and 8
   bytes: float bits are copied into i32/i64 with literal sizes.
5. The machine is little-endian: file and wire readers copy multi-byte
   values out of byte buffers without swapping, and the pixel table's
   colour channels are packed so that their memory order depends on it.
6. A null pointer and 0.0 are all bits zero: about 1125 `memset(...,
   0, ...)` calls, about 510 of them over whole structs, and the arena's
   `piscina_vacare` zeroes whole blocks, then the code reads pointers
   and floats out of that memory as NULL and 0.0.

There is no `CHAR_BIT`, `INT_MAX`/`UINT_MAX` or `sizeof` test anywhere
in lib/, include/ or probationes/ that checks these (the INT_MAX uses
in lib/entitas.c:46 are range checks on parsed numbers, not machine
checks), no compile-time assertion of the `typedef char x[cond ? 1 :
-1]` kind, and no test comparing `magnitudo(i32)` ("magnitudo" is the
house's sizeof) to a number.

## Where

Typedefs that carry the assumptions:
- `include/latina.h:4072` `nomen insignatus brevis         i16;`
- `include/latina.h:4073` `nomen insignatus integer       i32;`
- `include/latina.h:4074` `nomen insignatus longus longus    i64;`
- `include/latina.h:4079` `nomen signatus longus longus    s64;`
- `include/latina.h:4081-4082` `nomen fluitans f32;` / `nomen duplex f64;`
- `tools/vexilla.sh:47` `"-Wno-long-long"` (silences -pedantic's
  warning that `long long` is not C89)

IEEE-754 and size of float assumed (memcpy of float bits; the memcpy
form is correct for aliasing, the literal sizes IV = 4 and VIII = 8
are the assumption):
- `lib/nuntium.c:336` `memcpy(&bits, &valor, IV);` (f32 to i32)
- `lib/nuntium.c:347` `memcpy(&bits, &valor, VIII);` (f64 to i64)
- `lib/nuntium.c:669` `memcpy(&valor, &bits, IV);`
- `lib/nuntium.c:682` `memcpy(&valor, &bits, VIII);`

Little-endian assumed:
- `lib/statua_glb.c:387` `memcpy(&f, p + pars * IV, IV);` (a glTF
  float read straight from the file buffer; glTF is little-endian, so
  this is right only on a little-endian host)
- `lib/macho.c:212` and `:331` `magica = *(constans i32*)datum;` and
  `lib/macho.c:247` `header64 = (constans MachoHeader64*)datum;` (a
  byte buffer read in host order by cast; also an unaligned read if
  the buffer is not aligned). macho.c alone states that big-endian is
  unsupported (`lib/macho.c:155-162`); see also the separate issue
  `macho-fat-header-read-wrong-byte-order`.
- `lib/fenestra_textus.c:11` `/* pixelum RGBA8888 (a<<24 | b<<16 |
  g<<8 | r) ...` with `include/tabula_pixelorum.h:32` `i32* pixela;
  /* Forma RGBA8888 */`: the pixel is built as a 32-bit integer, so its
  bytes lie R,G,B,A in memory only on a little-endian machine. (From
  X5 F4, whose own point, that a Windows GDI body must swap red and
  blue, is a separate matter for the Windows window lane.)
- No byte-order macro is tested anywhere in lib/ or include/.

Null pointer and 0.0 as all-bits-zero assumed:
- `lib/piscina.c:159` `memset(alveus->buffer, ZEPHYRUM,
  alveus->capacitas);` (piscina_vacare, "piscina" is the arena,
  ZEPHYRUM is 0)
- about 1125 `memset(x, 0/ZEPHYRUM, n)` sites in lib/*.c, about 510
  over a whole struct (`magnitudo(*x)` or `magnitudo(Type)`); counts by
  X4's script, not re-run here; that the zeroed structs hold pointers
  is likely for many but was not checked one by one.

Missing (where a declaration would go):
- `include/postulata_posix.h`, `postulata_atomica.h`,
  `postulata_neon.h`, `postulata_macos.h`, `postulata_ios.h`,
  `postulata_android.h`: none of them says anything about the machine.

Tests whose pinned figures depend on type sizes and alignment (folded
in from an instance appended below by I-R03, R03 F10):
- `toml/probationes/probatio_toml_computus.c:312` and the md, css,
  html and xml twins compare the arena's byte counts exactly against
  `fixa/computus/basis.tsv`; a different struct size or alignment
  moves them. See "From R03-materia-parsers.md F10" at the end.

## Why it matters

Every machine the house builds for today (x86-64 and arm64 on macOS,
Linux and Windows) satisfies all six assumptions, so nothing is broken
now. The fault is that the assumptions are silent. If a target ever
differs (a big-endian or 16-bit-int embedded board, a DSP with 16-bit
char, a compiler where `long long` is absent), the code will build
without complaint and then misread files, wire messages and pixels at
run time. A compile-time check turns that into an immediate build
failure naming the assumption. It also gives one place to read what
the house relies on, instead of inferring it from typedefs and casts
in many files.

## Suggested fix

Add one header, for example `include/postulata_machinae.h`, included by
latina.h, holding C89-legal compile-time checks, for example:

    typedef char postulatum_octetus[(CHAR_BIT == 8) ? 1 : -1];
    typedef char postulatum_i16[(sizeof(i16) == 2) ? 1 : -1];
    typedef char postulatum_i32[(sizeof(i32) == 4) ? 1 : -1];
    typedef char postulatum_i64[(sizeof(i64) == 8) ? 1 : -1];
    typedef char postulatum_f32[(sizeof(f32) == 4) ? 1 : -1];
    typedef char postulatum_f64[(sizeof(f64) == 8) ? 1 : -1];
    typedef char postulatum_ptr[(sizeof(void*) ==
        sizeof(void(*)(void))) ? 1 : -1];

plus a comment stating, as decisions: little-endian; IEEE-754 floats;
null pointer and 0.0 are all bits zero (so whole-struct memset is the
house's way, consciously against the usual C89 advice); `long long` is
accepted as the one non-C89 type. Byte order and float format cannot be
fully checked at compile time in C89; a small run-time test in
probationes/ can check them (store 1 in an i32 and read its first byte;
memcpy 1.0f and compare to 0x3F800000).

Swapping code is not needed: every target in use is little-endian.

## How to verify

- Build on every host with the new header: it must compile silently.
- Temporarily change one check (say `sizeof(i32) == 8`) and confirm the
  build fails with the array-size error.
- Run the new probationes/ test on macOS arm64, Linux x86-64 and
  Windows x86-64.
- `grep -rn postulata_machinae include/latina.h` shows it is included.

### From R03-materia-parsers.md F10 (I-R03): exact memory figures in computus gates

- `toml/probationes/probatio_toml_computus.c:312`
  `si (f->facta[idx][k] != exspectata[k])` (with
  `fixa/computus/basis.tsv`), and the md, css, html and xml twins:
  arena figures `usus`, `commissa`, `apex`, `allocationes` are compared
  exactly. They depend on struct sizes and alignment; LP64 and Win64
  may agree (the structs looked at hold no `long`), but 32-bit or a
  different arena (piscina) alignment would move them. Expect to
  re-pin per platform, or declare the assumed sizes. Confidence:
  guess. Timings are printed, not pinned; note `clock()` measures CPU
  time on POSIX and wall time on MSVC.
