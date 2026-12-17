<!-- issue 00642 | source: audit of 2026-12-15 | written 2026-12-15 -->
# silva sizes and lays out C types for Apple arm64 only

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: silva/fontes (silva_c89_semantica.c, systema_c89.h, systema_posix.h)
platforms: wrong answers on Windows (MSVC, LLP64), Linux x86-64 and
  Linux arm64; right only on Apple arm64 macOS
found by: R01-silva.md F1 and F2; M03-typography-parsing.md F5;
  X3-floats.md section 4 (long double row)

This is a CLASS issue: one file for every place where silva's C89
judgment carries one machine's type sizes, layouts or system values.

## What is wrong

silva's C89 semantics (the part that answers `sizeof`, struct layout,
offsets, integer promotions, the usual arithmetic conversions and the
type of an integer literal) has one target built in: Apple's arm64
LP64 ABI. There is no target parameter. The same holds for the two
hand-written "system surface" headers silva parses (never compiles) to
know what libc and POSIX declare: their limits, typedefs, struct sizes
and macro values are Apple's.

The code builds and runs anywhere. It is the answers that are
Mac-only. Since 2026-12-12/14 silva runs on Ubuntu x86-64 (57/57
suites) and its examen links and runs on Windows (493/493) (M03 F4),
so this is no longer a theoretical concern: on those hosts silva's
verdicts on sizes and layouts disagree with the compiler beside it.

What differs, by target:

| fact | silva assumes (Apple arm64) | Windows x64 (MSVC) | Linux x86-64 | Linux arm64 (Pi) |
|---|---|---|---|---|
| sizeof(long) | 8 | 4 | 8 | 8 |
| sizeof(long double) | 8 | 8 | 16 | 16 |
| LONG_MAX | 2^63-1 | 2^31-1 | 2^63-1 | 2^63-1 |
| size_t, ptrdiff_t | unsigned long, long | unsigned long long, long long | as assumed | as assumed |
| wchar_t | int | unsigned short | int | unsigned int |
| plain char | signed | signed | signed | UNSIGNED |
| POSIX struct sizes (stat, timeval...) and macro values | Darwin | (no POSIX) | glibc values differ | glibc values differ |

## Where

Primitive sizes (instance 1):
- `silva/fontes/silva_c89_semantica.c:3695` `/* Formae primitivorum - arm64 LP64 Apple (long double = 8!) */`
- `silva/fontes/silva_c89_semantica.c:3714-3716` `casus PRIMITIVUM_LONGUS:` ... `m = VIII; frange;`
  (`long` and `unsigned long` are given 8 bytes: VIII is the Latin
  numeral macro for 8)
- `silva/fontes/silva_c89_semantica.c:3718-3719` `casus PRIMITIVUM_DUPLEX_LONGUS:          m = VIII; frange;`
  (`long double` given 8 bytes)

Pointer size (instance 2):
- `silva/fontes/silva_c89_semantica.c:10396-10398` `casus TYPUS_C89_MONSTRATOR:` /
  `typus->magnitudo_octetorum = VIII;` (every pointer is 8 bytes,
  8-aligned; true on all current 64-bit targets, but undeclared)

The layout routine's own header (instance 3):
- `silva/fontes/silva_c89_semantica.c:10358` ` * Forma (pigra; arm64 LP64 Apple)`
- `silva/fontes/silva_c89_semantica.h:13-14` ` * FORMA pigra (magnitudo/ordinatio/offsets) - arm64 LP64 Apple:` /
  ` * long double = 8 (duplex!), long long = 8 (EXTENSIO recepta`

Conversions and literal typing that reason from LP64 (instance 4):
- `silva/fontes/silva_c89_semantica.c:11442` ` * eadem logica pro subiecto suo). LP64: int 4, longus 8, ll 8.`
- `silva/fontes/silva_c89_semantica.c:11560` `     * maioris vincit SI omnes valores capit (LP64: magnitudo`
  (mixed-sign conversion: under LLP64, `long` vs `unsigned int`
  resolves to `unsigned long`, not `long`)
- `silva/fontes/silva_c89_semantica.c:18791` ` * decimale sine suffixo: int -> long (LP64 cetera capit);`
  (on Windows a decimal literal above 2^31-1 does not fit `long`)
- `silva/fontes/silva_c89_semantica.c:19390` `                         * (LP64: long - systema); profundatio`
  (pointer difference typed as `long`)
- `silva/fontes/silva_c89_semantica.c:19867` `             * size_t (systema: unsigned long, LP64). */`

The C89 system surface (instance 5):
- `silva/fontes/systema_c89.h:23-25` `typedef unsigned long size_t;` /
  `typedef long          ptrdiff_t;` / `typedef int           wchar_t;`
- `silva/fontes/systema_c89.h:74-75` `#define CHAR_MIN   SCHAR_MIN` /
  `#define CHAR_MAX   SCHAR_MAX` (plain char signed; wrong on Linux
  arm64, the Pi target)
- `silva/fontes/systema_c89.h:82-85` `/* LP64 (arm64 Apple): longus = 64 bit - valores ILP32 falsi erant` ...
  `#define LONG_MAX   9223372036854775807L`

The POSIX system surface is Darwin's (instance 6, R01 F2):
- `silva/fontes/systema_posix.h:1` `/* systema_posix.h - Supplementum POSIX/Darwin superficiei systematis`
- `silva/fontes/systema_posix.h:15-16` ` * - PORTA auspex_posix (officina/auspex_posix.sh). Mensurae Darwin` /
  ` * arm64, inodus 64-bit: stat 144, timeval 16, timespec 16 octeti.`
- `silva/fontes/systema_posix.h:86-87` ` * quae horologio muri mutato non fallitur). Darwin clockid_t enum est` /
  ` * (magnitudo int); valores Darwin, auspex_posix.sh eos certificat. */`
- 48 lines of the file name Darwin. No Linux or Windows sibling
  exists. examen, percursus and officina's interpreter read it, so
  verdicts on POSIX-using code are Darwin's. The certifier that
  guards it is Darwin-only too: see
  `posix-certifier-asserts-darwin-layouts` (I-R02).

Possible downstream consumer (instance 7, guess, not traced):
- `officina/fontes/officina_machinula.c:5117-5118` `memoriae_index mag = (memoriae_index)` /
  `typi[k].magnitudo_octetorum;` - officina's interpreter lays out
  arguments by a type's byte size; if those sizes come from silva's
  semantics (not checked), interpreted code on Linux/Windows would
  inherit Apple sizes. Its stated aim of identical runs may make
  that deliberate; worth deciding explicitly.

## Why it matters

silva is the judge of C89 code for the house (examen, the oracle, the
lint layer, the planned "runtime C compiler / REPL"). A judge that
reports `sizeof(long) == 8` on a Windows build, or `long double` as 8
bytes on Linux, will pass code that overflows or misaligns there and
can flag code that is fine. The overflow and conversion verdicts are
the ones that matter most for portability, and they are exactly the
ones that change between LP64 and LLP64. Plain char being unsigned on
Linux arm64 changes which comparisons and ctype calls silva should
warn about on the Pi target. Today nothing tells the user which
machine the answer is for.

## Suggested fix

1. Make the target a field of the semantic context: a small table
   (sizes and alignments of the primitives, pointer size, plain-char
   signedness, size_t/ptrdiff_t/wchar_t types, limits) with one entry
   per target: apple-arm64, linux-x86_64, linux-arm64, windows-x64.
   Default to the host, and let examen take `-scopus <target>`.
2. Drive `_formam_primitivi_ponere`, the pointer case, the
   conversion rank checks and literal typing from that table instead
   of the LP64 comments.
3. Split `systema_c89.h` limits and typedefs per target (or generate
   them from the table), and give `systema_posix.h` a Linux sibling
   certified by a Linux certifier. Until then, say in
   silva/CLAUDE.md that the POSIX surface is Darwin's.
4. Print the target in examen's verdict header.

## How to verify

On Windows (MSVC) and on Linux x86-64, run examen on a file holding
`char a[sizeof(long)]; char b[sizeof(long double)];` and
`int c = (-1L < 1U);`, and compare silva's sizes and the truth of the
comparison with what the host compiler gives (`cl /Zs` with a
static-assert trick, or `gcc -fsyntax-only`). On Linux arm64 check
`CHAR_MIN`. Today silva should give 8, 8 and the LP64 answer
everywhere.
