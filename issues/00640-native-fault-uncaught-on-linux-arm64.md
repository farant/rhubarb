<!-- issue 00640 | source: audit of 2026-12-15 | written 2026-12-15 -->
# On Linux arm64 a fault in native code kills the process instead of halting the program

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: likely
area: officina/fontes (native backend: officina_effugium, officina_machinula)
platforms: Linux on arm64 (aarch64); macOS arm64 and x86-64 hosts are not affected
found by: R02-officina.md F1

## What is wrong
officina's native backend (the "dorsum", which compiles the medulla
IR to arm64 machine code in memory) is switched on for every arm64
host, Linux included: the check `_hospes_arm64` ("host is arm64") is
true whenever `__aarch64__` or `__arm64__` is defined.

But the signal handler in officina_effugium.c ("effugium", the escape
from a fault in native code) reads the faulting pc, fp, lr and sp only
under `__APPLE__ && __aarch64__`. On any other host those stay zero,
so the test "is the pc inside the native code area" is always false
and the SIGSEGV / SIGBUS / SIGILL is handed to the previous signal
action. The interpreted program should halt cleanly with a VITIUM
("fault") report; instead the whole process dies.

The comment on the `#else` branch says the native backend does not
exist there "(Linux, x86-64)". That is true for x86-64 but not for
Linux arm64, where the backend does run.

## Where
- `officina/fontes/officina_machinula.c:5398-5408`
  `/* tergum nativum (officina_dorsum) arm64 solum emittit ... */`
  `#if defined(__aarch64__) || defined(__arm64__)` / `redde VERUM;`
- `officina/fontes/officina_effugium.c:271` `#if defined(__APPLE__) && defined(__aarch64__)`
- `officina/fontes/officina_effugium.c:280-284`
  `/* alibi (Linux, x86-64): tergum nativum ibi nondum exstat, ergo`
  ` * area codicis nulla - pc ZEPHYRUM manet et signum ad actionem`
  ` * priorem transit. ... */`
- `officina/fontes/officina_effugium.c:286` `si (_activum && pc >= _area_basis && pc < _area_finis)`

## Why it matters
A null pointer or out-of-bounds access in compiled code is an
ordinary bug in the program being run, and the design is that it
becomes a reported fault with a position, not a crash of the tool.
On a Linux arm64 machine (a Raspberry Pi, an arm64 cloud server, an
arm64 Linux container on a Mac) the tool would die with no report,
and any test that expects a VITIUM halt would fail or hang the runner.

## Suggested fix
Either
- refuse native compilation unless the host is Apple arm64 (make
  `_hospes_arm64` require `__APPLE__` too, or add a second check), so
  Linux arm64 runs everything interpreted; or
- add a Linux aarch64 branch reading `uc_mcontext.pc`,
  `uc_mcontext.regs[29]` (fp), `uc_mcontext.regs[30]` (lr) and
  `uc_mcontext.sp`.
Correct the comment either way. If the second route is taken, see
also `native-stack-arguments-assume-apple-abi`, which must be fixed
before native code is correct on Linux arm64.

## How to verify
On a Linux arm64 machine, build the interpreter with the native
backend and run a program whose compiled function dereferences a null
pointer. Today (expected): the process dies on SIGSEGV. After the fix:
either the function runs interpreted and halts with VITIUM, or the
native fault is caught and reported as VITIUM.
