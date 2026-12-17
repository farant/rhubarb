<!-- issue 00666 | source: audit of 2026-12-15 | written 2026-12-15 -->
# auspex_posix.sh asserts Darwin structure layouts and cannot pass on Linux

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: officina/auspex_posix.sh (certifier for silva/fontes/systema_posix.h)
platforms: Linux and Windows (gate cannot pass); macOS arm64 passes
found by: R02-officina.md F4 (related: R01-silva.md F2)

## What is wrong
`officina/auspex_posix.sh` ("auspex", the certifier) checks with clang
that silva's hand-written POSIX surface `systema_posix.h` matches the
host's real headers. officina/CLAUDE.md makes it the "Gate for any
systema_posix edit". But the assertions it generates are Darwin's:
offsets inside `__darwin_sigaltstack`, `__darwin_ucontext`,
`__darwin_mcontext64` and `__darwin_arm_thread_state64`, and Darwin
constant values (`MAP_ANON == 0x1000`, `MAP_JIT == 0x0800`,
`sizeof(siginfo_t) == 104`, `sizeof(sigjmp_buf) == 196`). The script
has no host test (no `uname`, `Darwin` or `__APPLE__` anywhere in it),
so on Linux the `__darwin_*` names do not exist and the values differ:
the gate cannot pass, and nobody on Linux can certify a
systema_posix.h edit.

## Where
- `officina/auspex_posix.sh:127` `echo "IUNGO_ASSERTA(MAP_PRIVATE == 0x0002 && MAP_ANON == 0x1000);"`
- `officina/auspex_posix.sh:130` `echo "IUNGO_ASSERTA(PROT_EXEC == 0x04 && MAP_JIT == 0x0800);"`
- `officina/auspex_posix.sh:135` `echo "IUNGO_ASSERTA(sizeof(siginfo_t) == 104);"`
- `officina/auspex_posix.sh:144-154` the `__darwin_*` offset assertions,
  e.g. `echo "IUNGO_ASSERTA(OFF(__darwin_mcontext64, __ss) == 16);"`
- `officina/CLAUDE.md:143-144` "./officina/auspex_posix.sh — clang-certifies systema_posix.h layouts ≡ host ... Gate for any systema_posix edit."

## Why it matters
systema_posix.h is what the interpreter's built-ins and silva's
checkers are declared against (R01-silva.md F2: it is a Darwin
surface). A Linux port needs a Linux sibling of that header, and the
certifier is how its layouts would be checked; as written it can only
ever certify Darwin. It also misleads: a contributor on Linux who runs
the gate sees failures that say nothing about their edit.

## Suggested fix
Emit the Darwin block only when the host is Darwin, and add a Linux
block (glibc/musl layouts) when a Linux systema_posix surface exists.
Until then, say in officina/CLAUDE.md and in the script's header that
the gate is macOS-only, and have the script refuse with that message
on other hosts.

## How to verify
Run `officina/auspex_posix.sh` on Ubuntu. Today (expected): compile
errors on the `__darwin_*` names or failed assertions. After the fix:
either a clear "macOS only" refusal or a pass against Linux layouts.
