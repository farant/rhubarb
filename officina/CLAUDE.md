# officina — orientation

*You are reading this because you touched a file in officina/. This is the
canonical orientation for officina work: vision pins, culture, and the
re-orientation protocol. Silva's CLAUDE.md is this file's parent in spirit —
the same discipline, one project over.*

## Quid sit

Officina is the rhubarb toolchain: a C89 compiler with its own IR
(**medulla**, register-linear, basic blocks), an interpreter/VM
(**machinula**), a debugger (**vindex**), and a flat RAD-style debug format
(name floated: indicium). Silva is the front-end; semantica (M0, silva-side)
is the single home of C89 semantics; officina consumes both THROUGH THE
AMALGAM ONLY (silva/amalgama/silva.h — house rule, no fontes includes).
Explicitly NOT an LLVM competitor: targets REPLs, scripting, live tooling.

## PROTOCOLLUM — re-orientation (session start / post-compaction)

Do these IN ORDER before writing code:

1. **This file** (auto-loaded — done).
2. **officina/phase-log.md** — TAIL first: current INTENTIO/RELATIO.
3. **The spec for what you're touching** — the CURRENT milestone is
   whatever the phase-log tail says, never this file. Specs by layer:
   officina-brainstorm.md (architecture DECISUS + the why),
   officina-spec-v2.md (corpus bar, builtin surface, waves),
   officina-m1-spec.md (medulla core + demissio),
   officina-m2-spec.md + officina-m2-diagnostica.md (VM, conexio,
   cursor, builtins, ansae),
   **officina/vocabularium-medullae.md (the SEALED IR vocabulary — op
   names, suffixes, sigils are ceremony; do not coin new ones
   casually)**. Never implement a chunk from a compaction summary alone.
4. **Any .worklog.md** next to files you're editing. The measured
   interpreter performance decomposition lives in
   officina_machinula.worklog.md (2026-07-10) — read it before ANY
   speed work; optimize only from measurement.
5. Simulation artifacts carry the discovered complications:
   officina-simulatio-3.md (C1-C9) for M1, officina-simulatio-4.md
   (C1-C12) for M2; instrumenta-simulatio-1/2.md for the tool bench.
6. **Warm the bench (~2 min).** Run each instrument once — seeing real
   output builds the reach that reading a list doesn't. Ideally aim
   them at something from your actual task; known-good fallbacks:
   `./silva/nexus.sh machinula_currere` (who calls it, where) ·
   `./silva/emitte.sh officina/fontes/officina_machinula.c machinula_currere` ·
   `./silva/origo.sh lib/piscina.c 239:5` ('if' <- si) ·
   `./officina/interpretare.sh fasti_est_bissextilis 2024` (→ 1).
   The symptom table (dolor → mandatum) is in MEMORY.md; censor runs
   itself (amalgamare gates + post-edit hook).

At every MILESTONE boundary: full phase-log re-read + audit (silva rule).
Before compaction: append a phase-log addendum with anything in-flight.
When narrowing scope: name the deferred use case and the path back.

## VISIO — what officina is FOR

- **The corpus bar is the acceptance bar.** Machinula passes the existing
  credo suites UNMODIFIED (Waves 0+1 ≈ 80/106 = v1). The monorepo is the
  test corpus, as byte-exactness was for silva.
  STATE 2026-11-30 (M5b slice 1): the bar is alive again after credo
  v2 killed it - 215 of 476 root suites pass interpreted, 199 are
  held by the gate `cursor` (fixa/cursor_transitus.txt). What is red
  and why: phase-log "M5b sectio I ... RELATIO".
- **Real pointers in one owned region.** Interpreted pointers ARE host
  pointers; every allocation provably lives in the VM-owned mmap region.
  Preserves determinism, snapshots, and the time-travel v2 flagship.
- **Provenance is a product feature.** Every medulla instruction carries
  origo in memory, always — silva kept expansion provenance so vindex can
  do macro-aware stepping nearly free (M3). Never optional, never debug-only.
- **The textual medulla form is a thousand-year surface.** The dump defines
  canonical form; round-trip is byte-identical; the vocabulary is sealed in
  vocabularium-medullae.md. Changing an op name after goldens pin is a
  ceremony, not a refactor.
- **Demissio makes C89 semantics visible** (conversions, scaling,
  short-circuit control flow) and contains ZERO judgment: type CHECKING is
  the future enforcement layer's; demissio assumes well-typed input. The
  sistere op is that layer's named future runtime seat.
- **Format-first debugger.** Vindex drives the VM only through the debug
  format — the format is battle-tested before native codegen exists.
- **No dead ends for execution or native.** Medulla serves interpreter AND
  the M5 linear-scan aarch64 backend (built 2026-11: see THE NATIVE PATH
  below); the interpreter stays the oracle.

## CULTURA

- Bars close milestones; nothing ships without its bar (M1a: byte-identical
  round-trip; M1b: corpus lowers, 0 ruinae, sistere classified; M2: Waves
  0+1 green interpreted + the STANDING second bar — stdout byte-diff vs
  pinned native captures, named exclusions with recorded causes).
- One unit-tested module at a time; interface first; walking skeleton before
  polish. Instruments precedent: haruspex/auspex (clang-certified semantics)
  → M1's analog is golden dumps + fusor + round-trip.
- Standing rule: every new public officina.h row = a hospes call, same change.
- Amalgam discipline: shared mechanism (silva/instrumenta/silva_amalgama);
  run ./officina/amalgamare.sh after ANY fontes edit; VERIFICATUM gates.
- Simulate before building (simulatio-3 preceded M1; both prior sims paid).
- **INSTRUMENTA DEBRIEF (Fran, 2026-07-10):** every chunk/milestone RELATIO
  carries a short instrument debrief: *adhibita* (tools reached for, rough
  counts), *fructus* (reaches that changed the outcome), *asperitates*
  (rough edges — note these in the TOOL'S worklog AT THE MOMENT of the
  reach; the debrief compiles, never recalls), *desiderata* (reaches for
  tools that don't exist = the demand signal; next tool's spec). Sim-2 §5's
  usage prediction is audited from these at M3 close.
- Latin in the code; English fine in meta-documents. Corpus caveat: knotapel
  is plain English C — grep-audits must be bilingual.
- Fran understands all the code; teaching is part of the job.
- Conventions: root CLAUDE.md + silva landmines apply UNCHANGED — i32 is
  UNSIGNED (s32/s64 for signed); every latina.h #define is a reserved word
  (nomen/registrum/magnitudo/exire/structura/casus...); chorda is NOT
  null-terminated.

## Build/test

- ./officina/compile_probationes.sh [filter] — glob-discovery suite runner
  (saltuarius pattern; probatio_officina_*.c in probationes/).
- ./officina/amalgamare.sh — regenerates COMMITTED amalgama/officina.c and
  runs gates (standalone strict compile, hospes, nm-intersection 0).
- ./officina/cursor.sh — THE corpus sweep (Waves 0+1, world-link from
  cache, fork-per-suite, classification TABULA + stdout-diff column).
  Flags: -sola <substr> (solo suites, stdout visible), -plagula <via>
  (exactly that one suite file by repo-root path, also outside
  probationes/; stdout visible; exit 0 only for PRAETERIIT), -mora <n>
  (per-suite ceiling, default 30s), -custodia (wild-deref diagnosis,
  NOT standing), -enumerare (print wave paths; captare.sh consumes),
  -celer (FIRST arg: -O2+LTO build ~3.6x, objects in build/celer/ —
  for lapifex-class blessing runs; daily driver stays -O0).
  -porta (the gate: only the suites in
  probationes/fixa/cursor_transitus.txt, each must be PRAETERIIT with
  stdout equal to a native run captured from the present tree;
  anything else is REGRESSA and exit 1; -transitus <via> = another
  list, -nativa <dir> = native outputs already captured). An unknown
  option is refused. Gate `cursor` = ./officina/cursor_porta.sh
  (merge tier; needs a fresh build/probationes/libradix.a).
  A full sweep marks a passing suite outside the list NOVA.
- ./officina/captare.sh — captures native stdout into
  officina/build/nativa/ (NOT committed since M5b I.8: committed
  goldens went stale whenever a suite gained a section) via double-run
  w/ 1s sleep; nondeterministic suites become named exclusions in
  cursor.c. `-transitus <via>`: listed suites only, single run (the
  gate calls it). `-fixa`: pins only the
  cursor fixtures (fixa/cursor/probatio_fixa_*.c), golden beside the
  source; a non-zero native exit is allowed there.
- ./officina/auspex_posix.sh — clang-certifies systema_posix.h layouts
  ≡ host (sizeof + offsets + macros). Gate for any systema_posix edit.
- ./officina/census_nativus.sh — native backend census (M5b II.4):
  compiles every function of the cursor's world, one line per ROOT
  cause of refusal, then `=== CENSUS NATIVUS: N compilatae | M
  recusatae / K (P%) ===`; `-tsv <via>`, `-minimum <P>` (exit 1),
  `-fons <via>` (one-file world). ~12 s. Worklog beside its source.
- ./officina/census_porta.sh — gate `census-nativus` (merge tier,
  M5b II.10): the native share may not fall below the one number in
  probationes/fixa/census_minimum.txt (88; raised by hand, lowered
  only with a dated `#` line). Prints `PORTA CENSUS: P% nativae,
  minimum M% - sana|INFRA`; exit 0 / 1 / 2 (bad minimum file or no
  census summary). `-minimum-via <via>` and `-fons <via>` are for
  tests.
- ./officina/fusor.sh — corpus lowering sweep (sistere census,
  byte-idem circuli). Probes: -causa <str> (origin lines),
  -textus <file-substr> (dump one TU's medulla).
- ./officina/interpretare.sh [-plagulae a,b,c] [-textus] <functio>
  [args...] — run a corpus function in machinula (the
  quick-hypothesis loop; scalars + string literals; aggregates
  refused by name). No -plagulae = the function's home from
  build/nexus.tsv + its aedilis closure (sub-second); ambiguous or
  mac-only -> exit 2 naming why; not in the index -> the whole
  world via bibliothecae_mundum_totum (posix closure of every
  include/*.h, ~8 s; -index <via> overrides build/nexus.tsv). Silva-side read bench (censor/emitte/origo/
  nexus): see silva/CLAUDE.md + the symptom table in MEMORY.md.
- ./officina/vindex.sh <suita.c> [-plagulae a,b,c]
  [-imago via:linea | -imago functio] — THE DEBUGGER (M3): TUI
  stepper driven through the .indicium file only. Keys g/s/i/f/p,
  ':' Latin commands (punctum, dele, memoria, curre). -imago =
  headless one-frame render to stdout (smoke/CI). App on three
  amalgams; loader = instrumenta/vindex_onerator.{c,h}.
- THE NATIVE PATH (M5, 2026-11): `interpretare.sh -nativum <functio>`
  compiles the target and what it calls to arm64 in memory
  (machinula_nativum_compilare -> fontes/officina_dorsum.c, behind
  NATIVUM descriptors; faults come back as VITIUM halts through
  officina_effugium). What the backend refuses runs interpreted and
  says why on stderr ("nativum recusatum: <causa>"). `-tempus` adds
  `[tempus  cursus N us  compilatio M us]`; `-fons <via>` = a world
  from one file (with `-plagulae a,b` also those lib files).
  `./officina/mensura_nativa.sh [-cursus N]` = the measured pair
  (workloads in probationes/fixa/nativum/; 25x-55x on an M2). Tests:
  probatio_officina_nativum.c (differential: interpreted, compile,
  again; classes AEQUALE / MACHINULA_STRICTIOR / DIFFERT). Limits and
  M5b: phase-log "M5 RELATIO".
- THREE HOSTS (M6 stages 1 and 2, 2026-12): the interpreter runs on
  macOS arm64, Linux x86-64 (Ubuntu 24.04 in WSL2) and native
  Windows 11 x64 (built with `cl`). The native backend is arm64
  only. On Windows scripts and house suites are interpreted (M6
  2b); the POSIX `cursor` does not run there, its sweep has a
  Windows form (below, M6 2b.5) and there is no gate. Code is
  written and committed on the Mac and only RUN on the other two
  (a commit made on Windows skips the house gates).
  What is per host, and where:
  - link words and host name: tools/hospes.sh (`HOSPES`,
    `HOSPES_NEXUS`, `HOSPES_MATHEMATICA`, ...); every launcher here
    sources it.
  - the system lexicon: systema_posix.h is the common (Darwin) text;
    silva/fontes/systema_linux.h answers EVERY section of it (own
    text, `eadem`, or `abest`); silva_lexicon_hospitis composes the
    two. A new section in systema_posix.h needs an answer in the
    Linux file or the load fails there. Certify on Ubuntu with
    `./officina/auspex_posix.sh` under clang AND gcc.
  - the C89 header (M6 II.2): systema_c89.h is the common (Darwin)
    text with section marks around what depends on the host;
    silva/fontes/systema_c89_linux.h and systema_c89_windows.h answer
    EVERY section. Lookup `silva_lexicon_hospitis_via_c89`, same
    composer; `./officina/lexicon.sh -c89 [-hospes H]` prints the
    result. Certify with `./officina/auspex_c89.sh` on each host
    (clang, gcc, cl); a new host-dependent line needs a row in that
    script's table for all three hosts. silva's own tools (examen,
    percursus) read the common text raw.
  - the region (M6 II.4): memory is writable only once the region
    has handed it out. Each part is committed in 1 MB steps as it
    grows (Windows needs it; the marks run on every host). Host work
    is in officina_regio_hospes_posix.c / _windows.c. A test that
    writes region memory should turn on strict mode
    (`regio_severitatem_ponere`) so the Mac faults where Windows
    would. On Windows only the region test runs so far:
    `./tools/windows/probationes.sh
    officina/probationes/probatio_officina_regio.c`.
  - Windows (M6 II.5): the amalgam compiles under `cl` and the host
    check runs there. The built-in table differs by host: 21 POSIX
    names are absent on Windows (list `NOMINA_POSIX_SOLA` in
    officina_machinula.c; glue and rows under `#ifndef _WIN32`). A
    program that calls one halts with `decipula vocata: <name>`.
    `machinula_tabulam_hospitis_ponere("windows")` gives the same
    table on the Mac. Windows system headers come only through
    officina_systema_windows.h, included first; the amalgam tool
    keeps a `_WIN32` condition around an include it lifts.
  - Windows headers (M6 II.6): silva/fontes/systema_posix_windows.h
    answers every section. On Windows only scripts are interpreted
    (programs against the Microsoft C runtime): `io.h`, `direct.h`,
    `process.h`, `sys/stat.h`, `fcntl.h`, `errno.h` are offered;
    POSIX-only headers and `windows.h` are absent, and a file that
    includes one stops with `caput <x.h> in hospite windows abest`
    (officina_demissio.h, "CAPITA IN HOSPITE ABSENTIA"). Certify on
    the Alienware: compose on the Mac with `./officina/lexicon.sh
    -c89 -hospes windows` then `-hospes windows` into one file, and
    run `./officina/auspex_posix.sh -textus <file>` there.
  - Windows tools (M6 II.7a): `interpretare -cursus <via>...` runs each
    program as a child of itself with the time limit in the parent
    (officina/instrumenta/proles_custodita.h); same code on every
    host. On Windows that is the cursor: `officina/cursor.sh` hands
    over to cursor_windows.sh (`-plagula <via>` = named programs; the
    gate `-porta` is refused by name). Build there:
    `officina/windows_struere.sh`.
    Suite there: `officina/probationes_windows.sh` (omitted suites
    printed with their cause and counted). Test:
    probatio_officina_proles (all hosts).
  - Program arguments (M6 III.1): `interpretare -cursus <via>... --
    a b c` gives argv = {via, a, b, c}; without `--` argc is 1. Same
    `--` in vindex.sh; a line `via -- a b` in scripta_paria.txt runs
    both sides with them. From C:
    `machinula_argumenta_programmatis_ponere`, then `main` gets them.
    `machinula_currere_cum(m, titulus, argumenta, numerus)` runs any
    function with given values, as often as wanted on one world.
  - Embedding in a game (M6 III.2): `machinula_portam_ponere` binds a
    function the program declares and calls but nobody defines to a
    host function. The host touches program memory only through
    `machinula_memoriam_legere` / `_scribere` / `_textum_legere`
    (a bad pointer halts the program). `machinula_modum_ponere` = a
    limit of instructions per run. `machinula_locum_inspicere` =
    file and line of a frame after a halt. User: lib/scriptum_ludi.c
    (game scripts, scripta/), linked by bin/harena.
  - Programs end to end (M6 II.8): `./officina/scripta_paria.sh`
    (every host, run by hand, not a gate) builds each program in
    officina/probationes/fixa/scripta_paria.txt natively, runs it
    natively and interpreted, and wants stdout byte-equal and the
    same exit code. `!via | causa` in the list = excluded by name
    (counted, not run). A new libc-only program that should run on
    Windows goes in that list; a DECIPULA line there names the
    built-in to add.
  - Windows golden files (M6 II.7b): fixa/*.windows.medulla are the
    lowering under the Windows form (4-byte `long`), checked on every
    host by probatio_officina_demissio's "(forma Windows)" sections.
    A section that cannot exist on Windows is guarded out of the
    section table with `#ifndef _WIN32` and named in an OMISSA line
    the suite prints there.
  - absent headers on the praeparator path (M6 II.7b): sessio and
    vindex_onerator set the absent-header index themselves after
    `praeparator_praeparare` (`Praeparatio.hospes`, `fons_posix`).
    praeparator.c must stay free of officina_demissio.h (launchers
    build it by hand against the amalgam). A function an instrumenta
    unit calls must be declared in the hand-written
    officina/amalgama/officina.h too. Test a foreign host from any
    machine with `cfg.hospes = "windows"`.
  - the cursor gate list: fixa/cursor_transitus_linux.txt on Linux
    (234), fixa/cursor_transitus.txt on the Mac. The Linux list is
    NOT a house gate; run `./officina/cursor_porta.sh` on a Linux
    checkout by hand.
  - fixtures: `FIXURA_HOSPITIS` picks `*.linux.medulla` on Linux.
  - credo tag `nativum` on a section = needs a native backend on
    this host; off arm64 the runner omits it and COUNTS it
    (`N praeteritae, M fractae, K omissae`).
  - house libraries under `-cursus` (M6 2b.1): the child loads the
    closure of the program's own quoted includes (bibliothecae, the
    host's variant: `_windows.c` on Windows, `_posix.c` elsewhere;
    `bibliothecae_variantem_ponere` pins one for a test). A closure
    that cannot load = `ONUS RECUSATUM (<causa>)`. `-plagulae a,b`
    still names lib/ files by hand and skips the resolver. On
    Windows the libraries with no system call run (piscina, chorda)
    and, since M6 2b.3, filum, via, iter_directoria and lectiones
    from their own Windows bodies; any other Win32 call is a trap by
    name until its built-in exists (plan
    project-specs/officina-m6-plan-2b.md). House TESTS run there
    since M6 2b.4: `-cursus` sets `CREDO_ISOLATIO=intra` on Windows
    (credo without its guardian; the guarded child is the isolation).
    A stop at `CreateFileMappingA` means that variable is missing,
    not that a built-in is (`CreateProcessA` is a built-in since M6
    2b.6). Two tests need the
    guardian and fail by name without it (probatio_credo_processus,
    probatio_memoria_custodita).
  - THE SWEEP ON WINDOWS (M6 2b.5), a measurement, not a gate:
    1. `./tools/windows/probationes.sh` (native exes, ~28 min; every
       run wipes the last, officina's suite runner too),
    2. `bash officina/cursor.sh -captare` (native stdout, twice each,
       120 s limit; into officina/build/nativa_windows/),
    3. `bash officina/cursor.sh` (all root suites interpreted, 8 at a
       time, 60 s limit; `-mora n`, `-index <file>` for a part).
    officina/tabula_cursus.sh writes officina/build/cursus_windows/
    tabula.txt (class, comparison, native status, cause per suite)
    and causae.txt (first causes, most frequent first). Steps 1 and 2
    again after the tree changes.
    THE LIST: `bash officina/cursor.sh -transitus` runs the 233 suites
    of fixa/cursor_transitus_windows.txt (~5 min), names each one that
    no longer passes equal to native (`REGRESSA`) and exits 1. Run it
    after a change that can touch Windows; by hand, not a house gate.
    For a full sweep keep the machine quiet: load turns
    slow suites into TEMPUS. Test: probatio_officina_tabula_cursus.
  - `windows.h` on Windows (M6 2b.2): the lexicon declares the PART
    of `windows.h`, `psapi.h` and `sys/locking.h` that the core
    libraries' Windows bodies use (sections in
    silva/fontes/systema_posix_windows.h; every row certified by
    `./officina/auspex_posix.sh -textus <file>` on the Alienware;
    values come from a `cl`-built program, never from documentation).
    A new Windows name: add it there, add its row or its name to the
    script's table, certify, and add the word parts to the glossary.
    `winsock2.h`, `ws2tcpip.h` have no section; `bcrypt.h` declares
    `BCryptGenRandom` only. A nameless
    struct member (`x.LowPart`) is not parsed: write `x.u.LowPart`.
  - A WINDOWS-ONLY BUILT-IN (M6 2b.3): the row stands on every host,
    the name goes into `NOMINA_WINDOWS_SOLA` (machinula) and into
    PROPRIA_WINDOWS (probatio_officina_forma_hospitis) and into
    PROBATA_WINDOWS or SINE_WINDOWS (probatio_officina_monstratores).
    Glue order: session refusal, pointer checks, then the host call
    under `#ifdef _WIN32` with `_error_retro(m)` straight after it;
    off Windows `_hospes_alienus`. `GetLastError` answers the saved
    value. Declaration first in systema_posix_windows.h, certified
    with `cl`. Windows-only tests of the real call go in the section
    "aedificata windows" under `#ifdef _WIN32`.
  - WINDOWS HANDLES (M6 2b.6): the VM accepts only handles it gave
    out itself (chain `ansae_windows`) and halts with `<name>: ansa
    insana` on any other; the same for prepared attribute lists
    (`indices_windows`). A new built-in that returns a handle must
    enter it in the chain. What is left open is closed at the end.
  - IS A LIBRARY BODY READY ON A HOST? `interpretare -sistentia
    <via>` lowers the program and its closure, runs nothing, and
    lists every baked-in halt by file, function and cause. Lowering
    does NOT refuse an undeclared name or an absent header: it plants
    a halt that fires when reached, so "it loads" proves nothing.
  - headers by bare name (M6 II.9): `interpretare` supplies headers
    by bare file name, first seen wins; it walks include/ first, then
    the tree in the host's directory order. cursor.c still walks the
    tree only. A mass parse failure on one host = check which
    same-named header was picked.
  State 2026-12-25 (909ef72fc). Officina suite: Mac 23/23; Ubuntu 22
  pass / 0 red / 1 omitted; Windows 18 / 0 / 5 omitted by name.
  Comparison list: 20 equal to native on each host. House suites:
  Ubuntu sweep 292 of 547 pass (Mac 293), Linux gate list 234;
  Windows (2026-12-29, M6 2b.6) 265 of 625 at 60 s, 260 of them equal
  to native (about 6 suites sit at the limit and change sides).
  Run on Ubuntu: `./officina/compile_probationes.sh`,
  `./officina/scripta_paria.sh`, `./officina/cursor_porta.sh`. Run on
  Windows (Git Bash): `bash officina/probationes_windows.sh`,
  `bash officina/scripta_paria.sh`. None of these is a house gate.
  Gaps and what comes next: phase-log "M6 gradus I — interpres in
  Linux: RELATIO", "M6 gradus II — interpres in Windows nativo:
  RELATIO" and "M6 gradus II b - bibliothecae domus in Windows:
  RELATIO".
- ADDING A BUILT-IN (what M5b slice 1 did some twenty times):
  1. declaration in silva/fontes/systema_posix.h (or systema_c89.h)
     if missing (and its answer in systema_linux.h when the section
     is new); certify with ./officina/auspex_posix.sh; log in
     silva/fontes/systema_posix.worklog.md;
  2. `_aed_<nomen>` in fontes/officina_machinula.c plus a row in the
     built-in table (third field: the host function for a PURE one
     the native backend may call directly, NIHIL for a stateful one,
     which goes through the bridge); if the Microsoft C runtime has
     no such function, put glue and row under `#ifndef _WIN32` and
     add the name to `NOMINA_POSIX_SOLA` and to the list in
     probatio_officina_forma_hospitis.c;
  3. a stateful one sets errno back (`_errno_retro`), notes reads and
     writes (`lectiones_notare`), and states its session behaviour:
     refused by a flag with the text "<nomen> in sessione recusatum",
     or allowed;
  4. test in probatio_officina_machinula.c or the cursor fixtures
     (probationes/fixa/cursor/), then formator, amalgamare, a full
     sweep. Which built-in to add next: the RELATIO table's "first
     stop" column.
- Dev-time mains in instrumenta/principalia/.
- Goldens: probationes/fixa/ — .medulla hand-written fixtures +
  .c/.medulla golden pairs (re-pin = delete + suite run + BLESS by
  reading) + cursor_transitus.txt (the cursor gate's list; a line is
  removed only with a `#` comment naming the cause).
