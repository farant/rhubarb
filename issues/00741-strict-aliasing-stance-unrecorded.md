<!-- issue 00741 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Strict aliasing is live at -O2 on gcc/clang and the choice not to disable it is recorded nowhere in the flag table

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: tools/vexilla.sh; callers that reinterpret memory
platforms: Linux and macOS (gcc, clang at -O2); not MSVC
found by: X4-libc-crt-assumptions-arena.md F7

## What is wrong

The house's one compiler flag table compiles at `-O2` without
`-fno-strict-aliasing`. At -O2 gcc and clang assume the strict
aliasing rule: memory written as one type is not read as an unrelated
type. That is a defensible choice, and the house has already been
bitten by it once: a real miscompile of the vendored BearSSL amalgam on
x86 gcc, fixed by turning off BearSSL's unaligned union path rather
than adding the flag. But the choice and its reason are written only
in porta_windows.worklog.md, not beside the flags, so the next person
to touch vexilla.sh does not see that it is deliberate, or what code
patterns it forbids.

Most code is fine: the arena hands out malloc'd memory, which has no
declared type, so callers casting the void* to their own type are
within the rule, and float reinterpretation in nuntium.c and
statua_glb.c uses memcpy, which is correct. The remaining exposure is
struct overlays on byte buffers, e.g. `lib/macho.c:247`, which is
allowed if the buffer was filled by fread or char stores and a
violation if filled through wider stores. (The arena-caller reading is
inference from a pattern scan, not a reading of all ~1948 call sites.)

## Where

- `tools/vexilla.sh:35-53` the flag table `VEXILLA_C89`, with
  `tools/vexilla.sh:51` `"-O2"` and no `-fno-strict-aliasing`
- `porta_windows.worklog.md:536-538` "its strict-aliasing pass moves
  the store after the load ... -O2 -fno-strict-aliasing right"
  (the BearSSL miscompile, 2026-12-11)
- `lib/macho.c:247` `header64 = (constans MachoHeader64*)datum;`
  and `lib/macho.c:212` `magica = *(constans i32*)datum;`

## Why it matters

A strict-aliasing miscompile shows up only at -O2, only on some
compilers, and often only when inlining brings both sides together
(as in the one-file amalgams the house builds). It is very hard to
find from the symptom: the BearSSL case gave a different MD5 every run.
Recording the stance beside the flags, with the patterns to avoid,
is cheap prevention.

## Suggested fix

Add a comment to the VEXILLA_C89 table in tools/vexilla.sh: strict
aliasing is on at -O2 by choice; reinterpret bytes only with memcpy;
read structs from byte buffers only when those buffers were filled by
fread/read or char stores; and the reason `-fno-strict-aliasing` is not
passed (the BearSSL note). Optionally add `-Wstrict-aliasing=2` to the
table to get gcc's warnings on the riskier patterns.

## How to verify

`grep -n strict-aliasing tools/vexilla.sh` finds the comment. If
`-Wstrict-aliasing=2` is added, a full build under gcc -O2 on Linux
stays warning-free (or the warnings it raises are each fixed).
