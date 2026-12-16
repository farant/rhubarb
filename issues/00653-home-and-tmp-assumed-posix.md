<!-- issue 00653 | source: audit of 2026-12-15 | written 2026-12-15 -->
# HOME, TMPDIR and /tmp are assumed, and no Windows equivalent is looked up

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: lib/ (about twenty units), gesta, briar, silva, crusta, and tests
  in many subsystem folders
platforms: Windows (all sites); Linux for one site (machina_posix.c)
found by: R11-lib-s-z.md F2 (owner); also R05 F4, R10 F5, R08 F13,
  R08 F12, R07 F5 (aerarium), R01 F4, R03 F6, R04 F8 (briar
  plagulae chdir), X6 F6 (hospitium temp dir), and the owner's own grep

## What is wrong

Code all over the tree finds the user's home directory with
`getenv("HOME")` (or the logging wrapper `lectiones_ambitus("HOME")`,
which is getenv plus a note in the reading log) and the temporary
directory with `getenv("TMPDIR")`, falling back to the literal "/tmp".
Some sites skip the lookup and write "/tmp/..." directly.

On Windows, HOME and TMPDIR are normally unset (the usual variables are
USERPROFILE, and TEMP / TMP or GetTempPath), and "/tmp" names
`<current drive>:\tmp`, which does not exist unless someone creates it.
So on Windows these sites either fail ("HOME absent", "$HOME deest"),
quietly choose a different place than the Mac does (the current
directory, the repository root, the legacy tree-root store), or write
into a folder that may not exist.

Only one file handles this: lib/credo.c (the test framework) falls back
to TEMP under `#ifdef _WIN32` before "/tmp" (credo.c:2443-2449, with the
comment "Windows TMPDIR non ponit et '/tmp' ibi non est: TEMP
ambitus" = "Windows does not set TMPDIR and there is no /tmp there").
No file in lib/ or include/ consults USERPROFILE, LOCALAPPDATA or
GetTempPath (grep: 0 hits). There is no house "home directory" or
"temporary directory" call.

The Windows test runner works around the test-side half by creating
`<drive>:\tmp` (porta_windows.worklog.md:432: "47 tests write "/tmp/..."
by hand; on Windows that is the root of the current drive and does not
exist by itself, so results depended on which test created it first").

## Where

Library code that looks up HOME (on Windows: fails or picks another
place):

- `lib/vicus_quaestio_interna.c:85` `domus = getenv("HOME");` then
  error "HOME absent" (the vates / Anthropic key path
  ~/.rhubarb/anthropic.clavis)
- `lib/herbarium.c:690` `domus = getenv("HOME");` then error
  "$HOME deest: sedes ordinaria ignota" (default store unknown)
- `lib/aerarium_instrumentum.c:683` `constans character* domus =
  getenv("HOME");` then "aerarium: HOME deest; -radix DIR da"
- `lib/oceanus.c:116` `lectiones_ambitus("HOME")` then
  "oceanus: HOME deest"
- `lib/villa_agens.c:141` `domus = lectiones_ambitus("HOME");` then
  "HOME in ambiente abest" (control directory cannot be placed)
- `lib/praeconium.c:25` `domus = getenv("HOME");` then falls back to
  "." (session log written under whatever directory the program runs
  in; R10 F5; the same function has a buffer-sizing fault, see
  `praeconium-path-buffer-short-when-env-empty`)
- `lib/vicus_applicatio.c:5379` `domus = lectiones_ambitus("HOME");`
  then `"%s/.rhubarb/codices", domus ? domus : "."` (same fallback to
  the current directory)
- `lib/mensura_contextus.c:302` and `:322` `_ambitus_aut("HOME",
  "/tmp")` (~/.rhubarb/mensurae.diarium and ~/.rhubarb/diurna; with
  no HOME, under /tmp); `:320` `redde "/tmp/diurna";` on allocation
  failure
- `lib/vicus_applicatio.c:4902` `getenv("HOME")` for ~/.bin/mensor
  (returns NIHIL without HOME: the measuring tool is not found)
- `lib/navigator_petitio.c:65` `domus = getenv("HOME");` (falls back to
  a built-in user agent)
- `lib/vicus_applicatio.c:3504`, `lib/nundinae_apple.c:101`,
  `lib/apns.c:116` expand a leading "~/" with HOME; without HOME the
  "~" is left in the path literally
- `gesta/fontes/annales_sedes.c:78` `domus = getenv("HOME");` (the
  house-wide annales store ~/.rhubarb/annales is skipped and the legacy
  tree-root store used, a different store from the Mac's; R05 F4)
- `briar/fontes/briar_imperium.c:346` `constans character* domus =
  getenv("HOME");` returns NIHIL without HOME (~/.rhubarb/briar/...)
- `lib/machina_posix.c:82-88` uses `"%s/Library/.rhubarb"` for every
  non-Android POSIX system, so on Linux the machine identity lives in
  `~/Library/.rhubarb`, a macOS folder name (Windows has its own
  lib/machina_windows.c; this one is a Linux oddity, not a Windows one)

Library code that uses TMPDIR or "/tmp":

- `lib/volumen.c:454-457` `tmp = getenv("TMPDIR"); si (tmp == NIHIL ||
  tmp[0] == '\0') { tmp = "/tmp"; }` (volumen_temporarium)
- `lib/hospitium.c:1135-1139` `dir = lectiones_ambitus("TMPDIR");` then
  `dir = "/tmp";` (the HTTP server's upload/body spill directory
  unless the caller sets directorium_temporarium; R08 F13, X6 F6).
  On Windows any body over 1 MB (corpus_in_memoria_maximum) or any
  multipart file would fail to reach disk; `lib/vitrea_servus.c:566-569`
  zeroes its hospitium configuration and gives callers no way to set
  the directory (see `vitrea-servus-cannot-take-photo-uploads`)
- `lib/specimen.c:461` `_viam_struere(piscina, "/tmp", titulus,
  ".specimen_captura.png")` (visual-regression capture, no lookup at
  all)
- `lib/imperium.c:563` `"/tmp/imperium-"` (dev-mode remote control
  screenshots, no lookup)
- `lib/silex.c:1964` writes into every generated project's smoke test
  `#define VIA_VOLUMINIS "/tmp/fumus_<titulus>.volumen"` (the scaffolder
  propagates the assumption into new code); `:2118` the generated help
  text names `/tmp/x.volumen`
- `silva/instrumenta/silva_emendatio.c:164-170` `getenv("TMPDIR")` then
  `radix = "/tmp";` (R01 F4)
- `lib/fabrica.c:739` and `crusta/fontes/crusta_effectus.c:7638-7641`
  recognise temporary paths only as "/tmp", "/private/tmp",
  "/var/folders", "/private/var/folders" (Windows temp paths are not
  classed as temporary; matters only if these judge Windows builds;
  R08 F12)

Not a fault, for comparison: `lib/aedilis_silva.c:269-272` falls back
from TMPDIR to "build/aedilis" (relative, portable); `lib/credo.c:2442-
2452` (described above) is the only _WIN32-aware site.

Tests that write "/tmp/..." or fall back to it (the runner's
`<drive>:\tmp` covers these on Windows, by accident of order):

- `officina/probationes/probatio_officina_nativum.c:2734-2738` and
  `:6586-6590` `(area != NIHIL) ? area : "/tmp"`
- `archivum/probationes/probatio_arbor_formator.c:713`, `:910`, `:1535`
  `lectiones_fopen("/tmp/roundtrip_output.c", "wb")` (debug output)
- `briar/probationes/probatio_briar_plagulae.c:404`
  `CREDO_VERUM (chdir("/tmp") == ZEPHYRUM);` (R04 F8)
- `briar/probationes/probatio_briar_imperium.c:334`
  `setenv("HOME", "/tmp/domus_ficta", 1);` (setenv/unsetenv are POSIX;
  MSVC has _putenv_s)
- `ludus_tessera/probationes/probatio_ludus_tessera_pons.c:181`
  `"/tmp/ludus_tessera_ponsXXXXXX"` (mkstemp template)
- `materia/probationes/probatio_materia_coctor.c:495`,
  `css/probationes/probatio_css_totalitas.c:176`,
  `html/probationes/probatio_html_totalitas.c:199`,
  `md/probationes/probatio_md_totalitas.c:160` read TMPDIR and fall
  back to the repository tree when it is unset (harmless on Windows
  except that they then write in the tree; R03 F6)
- top-level `probationes/`: 69 files contain "/tmp" or
  getenv("HOME"/"TMPDIR") (count by grep, not listed one by one);
  `apps/` and `tools/`: 16 files (apps/mensor/mensor_ui.c,
  apps/forum/forum.c, apps/quaestio/quaestio.c, tools/silex.c,
  tools/specimina_colligere.c, tools/vates_fumus.c,
  tools/manus_instrumentum.c, tools/fabrica_sutura.c, tools/praeco.c,
  tools/auditio.c, tools/arca.c, tools/rete_fumus.c,
  tools/nundinae_apple.c, tools/mensor.c, tools/negotia.c,
  tools/horreum.c)

Related, same pattern, lower priority because the feature is POSIX-only
anyway (a pseudo-terminal): `getenv("SHELL")` with fallback
TERMINALE_CONCHA_ORDINARIA at `lib/terminale.c:1151`,
`lib/vicus_applicatio.c:1911` and `:1985`, and "/bin/sh" at
`lib/vicus_applicatio.c:2008`.

Comments and documentation examples that mention "/tmp" (no effect):
include/sonus_wav.h:35, include/iter_directoria.h:18, include/manus.h:119,
include/filum.h:213, lib/filum.c:1241, lib/capsula.c:39,
lib/hospitium.c:801, lib/mensura.c:484, and copies of filum in
knotapel/demo_130..134/demo-snapshot.c.

## Why it matters

The Windows port is under way (porta_windows.sh, exspectata_msvc.txt).
These sites compile cleanly under MSVC, so the Windows gate cannot see
them (see the class issue windows-gate-checks-syntax-only); they fail
or misbehave only at run time. Several pick a *different* store than on
the Mac rather than failing (annales, praeconium, codices, mensura), so
data could be split between two places without any error. The
scaffolder (silex) copies the assumption into every new project. The
test-side workaround (creating `<drive>:\tmp`) has already made results
depend on test order.

## Suggested fix

Add one house pair, for example in lectiones or via:
`domus_directorium()` (HOME; under _WIN32, USERPROFILE, then
HOMEDRIVE+HOMEPATH) and `directorium_temporarium()` (TMPDIR; under
_WIN32, TEMP, then TMP, then GetTempPathA; else "/tmp"), both going
through lectiones_ambitus so the reading log still records them. Follow
the precedent already in lib/credo.c:2442-2452. Replace the library
sites above with these calls, change silex's template to call the
helper instead of a "/tmp" literal, and let the tests use credo's
per-test area (credo already makes one under TMPDIR/TEMP) instead of
"/tmp/...". Decide separately whether machina_posix.c on Linux should
use `~/.rhubarb` rather than `~/Library/.rhubarb`.

## How to verify

`grep -rnE 'getenv *\( *"(HOME|TMPDIR)"|lectiones_ambitus *\( *"(HOME|TMPDIR)"|"/tmp' lib include gesta briar silva crusta`
should list only the helper itself and comments. On Windows, run a
program that uses volumen_temporarium, herbarium and the vates key path
with HOME and TMPDIR unset and no `C:\tmp`, and check they use
%USERPROFILE% and %TEMP%. Run the Windows test lane without its step
that creates `<drive>:\tmp` and compare results.

### From R03-materia-parsers.md F6 (I-R03)

- `materia/probationes/probatio_materia_coctor.c:507-513` takes its
  scratch root from TMPDIR (unset on Windows) and otherwise falls back
  to the repository root `"."`, which its own comment calls the old
  way. It then makes the directory with `system("mkdir -p '...'")`,
  written up separately as `materia-test-makes-directory-through-shell`.

## Further instances

### From R10 (I-R10)
- `lib/praeconium.c:24-42` (already listed above; R10-lib-p-r.md F5):
  no `USERPROFILE` fallback appears anywhere in lib/*.c, though the
  file already has a `_WIN32` arm at :564 (`_fullpath`). The same
  function also has a buffer-sizing bug when RHUBARB_COLLOQUIA is set
  but empty: see `praeconium-path-buffer-short-when-env-empty.md`.

- (from I-R04, R04-briar-crusta-tessera.md F8) briar's plagulae test
  changes directory to a hard-coded /tmp:
  `briar/probationes/probatio_briar_plagulae.c:404`
  `CREDO_VERUM (chdir("/tmp") == ZEPHYRUM);` (it also uses `getcwd`
  and `chdir` back, :396-406). No /tmp on Windows; use the credo
  scratch area or the system temp folder instead.

### From I-X5-X6 (X6-phone-lane.md F6, Facts F-a hospitium row)

- `lib/hospitium.c:1135-1139` (`_directorium_temporarium`, the house
  HTTP server's temporary directory for large bodies and multipart
  files): when the caller gives none it reads `TMPDIR` and falls
  back to `"/tmp"`:
  `dir = lectiones_ambitus("TMPDIR");` ... `dir = "/tmp";`
  On Windows `TMPDIR` is normally unset and `/tmp` does not exist,
  so any upload over 1 MB (`corpus_in_memoria_maximum`) or any
  multipart file fails to stream to disk unless the caller sets
  `directorium_temporarium` (include/hospitium.h:91). Every server
  over hospitium inherits this; `lib/vitrea_servus.c:566-569` zeroes
  its hospitium configuration and gives callers no way to set the
  directory (see `vitrea-servus-cannot-take-photo-uploads`).
  Fix: fall back to `TEMP`, then `TMP`, then `GetTempPathA` on
  Windows before `/tmp`. Verified by reading at dd41b2c2e; not run.
