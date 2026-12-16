<!-- issue 00619 | source: tabularium 01M9PD5N91F07GSG7GQFEA04DJ | written 2026-12-15 -->
# officina M6: an x86-64 back end - an app with the interpreter/compiler built in should run across platforms (Windows, WSL2)

slug: officina-m6-x86-64-backend
tabularium id: 01M9PD5N91F07GSG7GQFEA04DJ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-13   last event: 2026-12-14
tags: officina, m6, x86-64, windows
within: none
blocked by / blocks / follows / relates to:
  contains: officina M6 step 1: the interpreter on Linux x86-64 (plan
  officina-m6-plan-1) - tractum (in hand)

## Description
Fran 2026-12-12: 'i was thinking about an x86-64 backend'; the goal:
'i think run on windows or wsl2 would be good. basically if we have an
app that has the interpreter/compiler built in it would be good for
it to work cross platform'. It already stands on the officina's road
as M6 (officina-brainstorm.md DECIDED 2026-07-07, spec-v2: 'M6 -
x86-64, Rosetta-testable'). Machine: Alienware i7-9700, WSL2 Ubuntu
24.04 installed, ssh alien. Not yet: survey of foundations,
interview, spec.

My interpretation (not Fran's): the probable order = a portable
interpreter first (the oracle), then an x86-64 SysV back end
(WSL2/Rosetta), then the Microsoft x64 convention (native Windows:
32-bit long, no fork). After M5b II.11 and the merge into main.

Signature: Fable 5.2.

## Notes
- 2026-12-14: Survey of the foundations 2026-12-14 (read only, in
  quinta [the fifth worktree] at c49480399; nothing changed). THE
  INTERPRETER ON LINUX x86-64 - what stands in the way:
  (1) BIGGEST: the system lexicon silva/fontes/systema_posix.h carries
  DARWIN arm64 shapes and values (struct stat 144 bytes, AT_FDCWD -2,
  AF_INET6 30, Darwin addrinfo order, errno, fcntl, sockets; 159
  definitions), certified against the host by officina/auspex_posix.sh.
  Interpreted code hands these shapes to the host libc: on Linux a
  wrong shape = silent memory corruption. Needed: a lexicon per host
  and the auspex [certifier] green on Linux.
  (2) officina_effugium.c reads the Darwin signal context
  (uc_mcontext->__ss.__pc/__fp/__lr/__sp) and includes
  codificator_a64: it does not compile on Linux. Native preparation is
  LAZY (machinula.c: officina_effugium_parare only when a native
  function is asked for) - the pure interpreter does not need an
  executable area at run time.
  (3) memoria_exsecutabilis: a macOS variant only (MAP_JIT,
  pthread_jit_write_protect_np, sys_icache_invalidate); Fran: a POSIX
  variant perhaps came from another branch on the Windows machine -
  not yet seen on the remotes (branches there: main, porta-windows,
  gitattributes-sine-conversione).
  (4) officina/compile_probationes.sh has RADIX_FONTES hand-written:
  memoria_processus_macos, codificator_a64, memoria_exsecutabilis_macos
  (porta_windows.worklog 12-12).
  (5) the amalgam's stamp commit = the Mac build (same worklog).
  (6) 5 of the 20 officina suites test the native back end: on x86-64
  to be skipped or kept for step 2.
  NOT in the way (seen): libc builtins through one C channel
  (_aedificatum_vocare), its own printf formatter, no Darwin-only calls
  in the machinula. NOT seen: byte order and sizes in the lowering
  (LP64 on both; long double differs), the cursor/census gates on
  Linux.

## Original (Latin)
titulus: officina M6: dorsum x86-64 - app cum interprete/compilatore incluso trans suggestus currat (Windows, WSL2)

corpus: Franus 2026-12-12: 'i was thinking about an x86-64 backend'; finis: 'i think run on windows or wsl2 would be good. basically if we have an app that has the interpreter/compiler built in it would be good for it to work cross platform'. In via officinae iam stat ut M6 (officina-brainstorm.md DECISUS 2026-07-07, spec-v2: 'M6 - x86-64, Rosetta-testable'). Machina: Alienware i7-9700, WSL2 Ubuntu 24.04 institutum, ssh alien. Nondum: fundamenta, interrogatio, spec. Interpretatio mea (non Frani): ordo probabilis = interpres portabilis primum (oraculum), deinde dorsum x86-64 SysV (WSL2/Rosetta), deinde conventio Microsoft x64 (Windows nativum: long XXXII bitorum, fork deest). Post M5b II.11 et fusionem cum main.

## Audit (2026-12-15)
verdict: partly done (step 1 under way)
evidence: "Not yet: survey of foundations, interview, spec" is now
  out of date - the foundation survey is the 2026-12-14 note,
  project-specs/officina-m6-plan-1.md exists (approved by Fran
  2026-12-14 per the child park 01M9VDNM), and officina/phase-log.md
  has M6 entries "INTENTIO + I.1 (the region on Linux)" (2026-12-14)
  and "I.2: one amalgam for both hosts" (2026-12-15), merged into
  this checkout (commits 5c36b4cb8, d5218dbc9). Steps 2-3 (x86-64
  SysV back end, Microsoft x64) are not started. Survey item (1)
  still holds here: silva/fontes/ has systema_posix.h and no
  systema_linux.h.
suggest: keep, as the parent of the M6 step parks; update the body's
  "not yet" line
