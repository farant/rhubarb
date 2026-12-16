<!-- issue 00675 | source: audit of 2026-12-15 | written 2026-12-15 -->
# chorda passes possibly negative char values to the ctype functions

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/chorda.c (the string-slice library)
platforms: all where plain char is signed (x86 and x86-64 with gcc, clang and MSVC; Apple arm64); behaviour differs on Linux aarch64, where char is unsigned
found by: R07-lib-a-c.md F3

## What is wrong

A chorda (the house string slice: length plus data) holds its bytes as
`i8`, which include/latina.h:4071 defines as `unsigned char`. Many
lines of lib/chorda.c cast each byte to `character` (plain `char`)
before passing it to isspace, tolower, toupper, isalpha, isdigit,
isupper or islower. For any byte at or above 0x80, which is every byte
of a non-ASCII UTF-8 character, that cast gives a negative number where
char is signed. Passing a negative value other than EOF to a ctype
function is undefined behaviour in C89. Two lines of the same file
already do it correctly by casting to `(i8)`.

## Where

- `include/latina.h:4071` `nomen insignatus character    i8;` (i8 is unsigned char)
- `lib/chorda.c:371-372` `si (tolower((character)a.datum[i])` / `!= tolower((character)b.datum[i]))`
- `lib/chorda.c:677` `dum (initium < s.mensura && isspace((character)s.datum[initium]))`
- `lib/chorda.c:683` `dum (finis > initium && isspace((character)s.datum[finis - I]))`
- `lib/chorda.c:1201-1204` `c_currens = (character)s.datum[i];` then
  `isalpha((integer)c_currens)`, `isdigit(...)`, `isupper(...)`
- the same pattern, all confirmed at dd41b2c2e: 719 (tolower), 757
  (toupper), 779 and 800 (isspace), 1209-1212 (c_praecedans), 1234-1235
  (c_proximus), 1350-1360, 1415-1430 and 1646-1656 (a local
  `character c = (character)verbum.datum[j];` then toupper/tolower),
  and 1503, 1575 (`tolower((integer)(character)verbum.datum[j])`)
- the correct form, for comparison: `lib/chorda.c:197`
  `si (!isspace((i8)s.datum[i]))` and `:207`

## Why it matters

The MSVC debug C runtime asserts on a negative argument to the ctype
functions, so a debug build on Windows stops on the first non-ASCII
text passed to case-insensitive compare, trim, or the word-shape
scanner. Elsewhere the result is undefined: glibc happens to index a
table that tolerates -128..-1, but the answers for those bytes are not
the ones intended. And because Linux aarch64 has unsigned char, the
same code takes a different path there than on x86 or macOS arm64, so
results can differ between machines on the same input. chorda is a
base library used throughout the house, and the house text is largely
Latin and other languages with non-ASCII letters.

## Suggested fix

Cast through `(i8)` (unsigned char), as lines 197 and 207 already do,
at every ctype call in lib/chorda.c; change `c_currens` at :1201 to an
i8. R07 found no other lib a-c file that calls ctype.

## How to verify

- `grep -n '(character)' lib/chorda.c` next to the ctype names should
  find nothing after the fix.
- Add a test to probationes/probatio_chorda*.c that trims, compares
  case-insensitively and scans a string with UTF-8 letters (for example
  "  \xc3\xa6ternus  ") and checks the results; build it with MSVC /MTd
  (debug CRT) and with gcc -fsanitize=undefined on x86-64.

## Further instances

- From M01-foundations.md F4 (I-M): confirms the same lines (the
  `(character)` casts at 371-372, 677, 683, 719, 757, 779, 800; the
  `(i8)` casts at 197 and 207 are safe). Separately, the 32-bit-long
  overflow in chorda_ut_s32/chorda_ut_i32 was fixed by commit
  01029a69f (errno ERANGE check); no action.
