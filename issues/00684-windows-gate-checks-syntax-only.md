<!-- issue 00684 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The Windows gate checks only syntax, and the variant rule never falls back to a _posix file, so missing Windows bodies go unseen

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: porta_windows.sh, tools/windows/, aedilis (aedilis.stml variant rule), platform-variant units in lib/
platforms: Windows (MSVC); in part Linux (units with only a macOS body)
found by: R07-lib-a-c.md F4 and F5 (owner); instances from R08 F3, F4, F8; R10 F3, F4; R11 F3; R09 F4; R03 F2; R05 F7, F10; R04 F1; X4 F4

This is a CLASS issue: one file for the whole family of faults. Other
issue drafts cover single parts of it in more depth; they are listed
under "Related issues" at the end.

## What is wrong

Three things together mean that the Windows port can look green while
many units have no working Windows implementation at all.

1. The Windows gate (porta_windows.sh) compiles with `cl /Zs`, which
   checks syntax and types only. It never links and never runs. So a
   unit whose Windows body is missing, or is an empty file, passes;
   and code that compiles but behaves in a Unix-only way at run time
   (a /bin/sh command line, `long` assumed to be 64 bits, O_APPEND
   assumed atomic) passes too.

2. The gate takes every file by the glob `lib/*.c gesta/fontes/*.c`.
   It has no idea which file is the body of which header on which
   system. It therefore compiles other systems' variant files (and
   pins their failures as "expected"), and it cannot notice that a
   header has no body on Windows. The port's own worklog says so:
   "notion of per-platform variant files yet (aedilis has a variant
   rule; ...)" (porta_windows.worklog.md:74).

3. The variant rule in aedilis (the house dependency-closure engine
   that finds the .c body for each header) is
   `<variantes praelatio="macos posix" linux="posix" windows="windows"/>`.
   On Windows it looks for `lib/<base>_windows.(m|c)` and then
   `lib/<base>.c`, and nothing else. A `_posix` file is never chosen
   there, even a pure stub that would compile on any system. So a
   unit with only `_macos` and `_posix` files has no body on Windows
   at all, and anything that uses it fails to link.

A fourth, smaller part: some files that are portable by name (no
`_posix` suffix) still fail MSVC for reasons that would be cheap to
remove. Those are pinned in tools/windows/exspectata_msvc.txt, which
calls itself "MAPPA operis ... non tolerantia perpetua" (a work map,
not a permanent tolerance). They are listed in the separate issue
`portable-units-fail-msvc-needlessly`; units of that kind from other
slices are listed below.

## Where

The gate and the rule:
- `porta_windows.sh:4-5` "percursus lib/*.c + gesta/fontes/*.c sub cl
  (syntaxis et typi soli, /Zs)" (sweep of these files under cl, syntax
  and types only)
- `porta_windows.sh:50` and `:90` `for f in lib/*.c gesta/fontes/*.c; do`
- `tools/windows/percursus.bat:14`
  `cl /nologo /Zs /MP @build\porta_windows\responsum.rsp > ...`
- `porta_windows.worklog.md:74` "notion of per-platform variant files
  yet (aedilis has a variant rule; ..."
- `aedilis.stml:69`
  `<variantes praelatio="macos posix" linux="posix" windows="windows"/>`
- `lib/aedilis.c:361-375` (reads the host's list, falls back to
  `praelatio`) and `lib/aedilis.c:678-735` (`_obiectum_probare`: each
  variant as .m then .c, then the plain base .c, else no body)
- `tools/windows/probationes.sh:98`
  `bin/aedilis "$1" --varians windows --partes`

Units with no body on Windows because only `_macos`/`_posix` exist
(confirmed by `ls lib` at dd41b2c2e):
- auditus (sound output): `lib/auditus_macos.m`, `lib/auditus_posix.c`.
  The posix file is a pure stub ("Suggestus sine exitu nostro (Linux,
  ceteri): aperire FALSUM": on systems with no sound support, open
  returns false) that would compile on Windows, but is never chosen
  there. (R07 F4)
- clonatio (tree copy): `lib/clonatio_macos.c`, `lib/clonatio_posix.c`.
  The posix file wraps its body in `#ifndef _WIN32` and leaves
  `nomen integer clonatio_posix_vacuum;` (an empty unit) under
  `#else` (`lib/clonatio_posix.c:19`, `:387-389`); that guard is never
  the path taken, because the file is never selected on Windows.
  (R07 F4)
- energia (battery state): `lib/energia_macos.m`, `lib/energia_posix.c`;
  `include/energia.h:1-3` says every other system gets the posix stub
  ("ceteri nullam pilam (lib/energia_posix.c)"), which is not true on
  Windows. Used by apps/vicus. (R08 F3)
- specula (file-change watch): `lib/specula_macos.c`,
  `lib/specula_posix.c`; the posix file already has a non-Linux stub
  branch (`lib/specula_posix.c:290` `#else /* !__linux__: inotify
  deest */`) that would serve Windows. Used by lib/vicus_applicatio.c
  and lib/antiphonale.c. (R11 F3)
- terminalis (raw terminal mode): `lib/terminalis_posix.c` only; used by
  four apps and tools/auscultator_terminalis.c. (R11 F3, R04 F1)
- pseudoterminale (child in a pseudo-terminal): the portable part
  `lib/pseudoterminale.c` does resolve, but the bridge
  `lib/pseudoterminale_posix.c` has no Windows twin, and
  `lib/terminale.c:1319` calls `pseudoterminale_posix_creare` by its
  platform name. (R10 F3, R11 F3)
- rete (network interface addresses): `lib/rete_posix.c` only; used by
  apps/forum/forum.c. (R10 F3)
- memoria_exsecutabilis (W^X executable memory): `_macos.c` and
  `_posix.c`; the posix body is under `#ifndef _WIN32` with an empty
  unit in `#else`, so `/Zs` passes and only a link would fail. Its
  only caller today is its own test. Also filed alone as
  `memoria-exsecutabilis-windows-absent-undocumented`. (R09 F4)

Units with a body on macOS only (none on Linux either):
- clipboard_platform: only `lib/clipboard_platform_macos.m`, while
  `lib/testa.c:9` and `lib/schirmata.c:9` include
  `clipboard_platform.h` unconditionally. (R07 F4; the port worklog
  lists clipboard under "link: no Windows variant exists",
  porta_windows.worklog.md:331-333)
- fenestra (the window API): only `lib/fenestra_macos.m`; the clocks
  (fenestra_tempus_*) do have all three variants. The header still
  says "fenestra.m Darwin; olim fenestra_linux.c", files that do not
  exist. (R08 F4)

A body fixed by annotation, so the variant rule cannot pick a future
Windows file:
- `include/canalis.h:26` `/* <aedilis corpus="lib/canalis_posix.c"/> */`
  (canalis, a channel over AF_UNIX). A `canalis_windows.c` added later
  would be ignored. (R07 F4)

Files the gate compiles though they are other systems' variants, so
their "expected" failures are noise in the pin list (R08 F8):
- fenestra_tempus_macos.c, fenestra_tempus_posix.c, fiducia_posix.c,
  fossa_posix.c (lib/), and in this slice canalis_posix.c,
  clonatio_macos.c (`tools/windows/exspectata_msvc.txt:11` "lib/clonatio_macos.c
  caput abest: sys/clonefile.h").

Run-time Unix behaviour that compiles cleanly, so `/Zs` cannot see it:
- `lib/cliens_tabularii.c:90` `sprintf(imperium, "%s -portus %d >
  /dev/null 2>&1 &", ...)` and `:99` `_imperium_currere("sleep 0.2");`
  (R07 F1; filed as `daemon-started-with-shell-syntax`)
- `lib/admonitiones_visus.c:662` `sprintf(tempus, "%ld",
  (long)x->tempus);` with a millisecond s64 (R07 F2; filed as
  `long-is-32-bit-on-windows`), and the same in lib/diurna.c:449 (R08 F2)
- `lib/lectiones.c:5-6`, `:19-20`: O_APPEND not atomic across
  processes on Windows (R08 F7)
- the gate never links, so the C runtime choice (/MT or /MD) is never
  exercised (X4 F4; filed as `windows-crt-linkage-left-to-default`)

Folders the gate never compiles at all (the glob covers only lib/ and
gesta/fontes/):
- md, css, html, xml, toml fontes and six materia sources (R03 F2;
  filed as `port-gates-skip-parser-folders`)
- gesta/probationes (7 test files) and all of oratio (library and 19
  tests) (R05 F7, F10)
- tessera, whose amalgam includes termios.h and other POSIX headers
  unguarded and has no Windows bridge (R04 F1; filed as
  `tessera-amalgam-posix-headers-no-windows-bridge`)

Portable-named files pinned as failing MSVC for cheap reasons:
- `lib/atomus.c:16` `__atomic_store_n(locus, valor, __ATOMIC_RELEASE);`
  (so circulus, the SPSC ring, has no MSVC path); `lib/aerarium.c`,
  `lib/aerarium_instrumentum.c` (unistd.h, sys/resource.h, termios,
  /dev/tty); `lib/compilator.c` (unistd.h only for getpid) (R07 F5;
  filed as `portable-units-fail-msvc-needlessly`)
- `lib/horreum_cliens.c:33`, `:78`, `:900`: unguarded unistd.h, getpid,
  nanosleep (R08 F8)
- `lib/r2_instrumentum.c:10-11`: sys/resource.h, setrlimit (R10 F4;
  filed as `r2-instrumentum-posix-only-and-eintr`)
- `lib/vates.c`: nanosleep with no Windows branch though
  fenestra_tempus.h is already included (R11 F1)

## Why it matters

The Windows gate is the only Windows check that runs on every change,
and its green result reads as "this builds on Windows". It means only
"each lib/ and gesta/fontes/ file parses under cl". A program that
uses auditus, clonatio, energia, specula, terminalis, rete,
clipboard_platform or fenestra cannot be linked for Windows, and
nothing in the gate says so; the port worklog counts 139 programs not
built on Windows, and this is part of why (inferred, R11 F3). Stubs
that already exist and would serve (auditus_posix.c, energia_posix.c,
the non-Linux branch of specula_posix.c) are wasted because the
variant rule never reaches them. Headers such as energia.h and
memoria_exsecutabilis.h state a fallback that is not what happens.

The repository's CLAUDE.md says Windows is not a target now but that
code should sit behind a platform-independence layer. That makes a
missing Windows body acceptable; what this issue is about is that the
gap is invisible and partly contradicted by the headers.

## Suggested fix

1. Variant rule: either change `aedilis.stml:69` to
   `windows="windows posix"`, so a `_posix` file serves Windows when
   no `_windows` file exists, or add small `_windows.c` stubs (as
   `tls_securetransport_windows.c` already does) for auditus,
   clonatio, energia, specula, memoria_exsecutabilis. If the fallback
   is chosen, first check which `_posix` files lack a `_WIN32` guard
   and would then break the build (tcp_posix.c and terminalis_posix.c
   do, per R11 F3); clonatio_posix.c and memoria_exsecutabilis_posix.c
   would then compile to empty units, which is a link error rather
   than a silent pass, so they still need a real stub or a stated
   "unsupported" line.
2. Drop the fixed `<aedilis corpus="lib/canalis_posix.c"/>` in
   include/canalis.h in favour of the variant rule.
3. Teach porta_windows.sh the variant rule: for each header, ask
   aedilis (`--varians windows`) for its body, compile that, and
   report "no body on Windows" as its own named list rather than
   compiling other systems' variants and pinning their failures.
4. Add a link step, at least for one or two small programs per
   platform layer, so a missing body or a CRT mismatch is seen.
5. Make the header comments of energia, memoria_exsecutabilis,
   fenestra and specula state what happens on Windows.
6. Widen the glob (or the list) to the parser folders, oratio and
   gesta/probationes, as the Linux gate should too.

## How to verify

- On a Windows machine with MSVC, run `bin/aedilis <program> --varians
  windows --partes` for a program that includes auditus.h, energia.h or
  specula.h (apps/vicus is one): today it should report no object for
  that header; after fix 1 it should name the `_posix` or `_windows`
  file.
- After fix 3, the gate's output should list every header with no
  Windows body; auditus, clonatio, energia, specula, terminalis, rete,
  clipboard_platform and fenestra should appear until each is given
  one.
- After fix 4, deliberately delete a `_windows` stub and confirm the
  gate goes red.

## Related issues

- `daemon-started-with-shell-syntax` (R05; R07 F1 appended there)
- `long-is-32-bit-on-windows` (R08; R07 F2 appended there)
- `portable-units-fail-msvc-needlessly` (R07 F5)
- `memoria-exsecutabilis-windows-absent-undocumented` (R09)
- `r2-instrumentum-posix-only-and-eintr` (R10)
- `port-gates-skip-parser-folders` (R03)
- `tessera-amalgam-posix-headers-no-windows-bridge` (R04)
- `windows-crt-linkage-left-to-default`,
  `windows-calls-ansi-api-without-utf8-manifest` (X4)
- `hospes-puts-windows-on-posix-arm` (X1): tools/hospes.sh, unlike
  aedilis, gives Windows the POSIX variant
- `home-and-tmp-assumed-posix` (R11)

### From R09-lib-m-o.md (F4), added by I-R09
- `lib/memoria_exsecutabilis_posix.c:166-168`: aedilis picks
  `windows="windows"` (aedilis.stml:69) but no
  memoria_exsecutabilis_windows.c exists; the _posix file compiles to
  an empty unit under _WIN32, so the syntax gate passes and only a
  link would fail. Own issue: memoria-exsecutabilis-windows-absent-undocumented.

## Further instances

- From M10-platform-games.md F8 (I-M): the Windows variant rule in
  `aedilis.stml:69` is `windows="windows"` with no posix fallback, so
  energia, auditus, specula, canalis, rete, clonatio,
  memoria_exsecutabilis, pseudoterminale and terminalis get no body at
  all on Windows; the header claim "a no-battery stub on every other
  variant" is false there. Inferred from the rule; aedilis was not run.
