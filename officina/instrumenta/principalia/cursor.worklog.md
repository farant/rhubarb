# cursor.c worklog

Earlier history of the cursor is in `officina/phase-log.md` (M2a,
M2c, M2d, M5 T0).

## 2026-11-16 — one suite by path, honest children (M5b I.4)

**`-plagula <via>`** runs exactly one suite file, by repo-root path,
also outside `probationes/` (the cursor fixtures live in
`officina/probationes/fixa/cursor/`). Stdout is visible as with
`-sola` (no capture, no stdout column). A missing file is a named
error (`cursor: plagula deest: <via>`, exit 2) BEFORE the world is
built. Before this an unknown option was ignored and the whole sweep
ran - the red run of the new tests sat for ten minutes on that.
Code that assumed the `probationes/` prefix (`suita + XII`) on the
census path now takes the basename.

**Honest children (`_prolem_finire`, spec B2).** The cursor already
forks once per suite; a suite that itself forks (credo's
CREDO_NON_RUIT / CREDO_RUIT_CUM / CREDO_NON_PENDET) makes a
grandchild running the same cursor code. When the interpreted run
ended there, the grandchild printed a table row and left with the
cursor's classification code (43 for VITIUM), which credo's parent
read as a NORMAL exit: CREDO_RUIT_CUM went red ("Receptus: exitus
normalis" in probatio_credo_processus) and CREDO_NON_RUIT passed
falsely. Now, when `machinula_est_proles` is VERUM after the run:

- BENE (interpreted `exit(n)`, or main returned): flush stdout,
  `_exit(n & 255)`. Before, `exit(3)` in a child reached credo as 40
  and `exit(0)` printed a stray PRAETERIIT row.
- VITIUM: SIGSEGV (handler reset to default, `raise`), no flush.
- everything else (SISTERE, DECIPULA, RECUSATIO, PAUSA): SIGABRT, no
  flush.

No flush before a signal death because the native child loses its
buffered output too; with a flush a line printed inside the child
("in filio" in the proles fixture) would appear only in the
interpreted run. The machine's halt report still goes to stderr in
the child - also for a crash the suite expects.

Fixtures: `probatio_fixa_saltus.c` (NECESSE six calls deep as an
expected failure, then CREDO_NON_RUIT; passes) and
`probatio_fixa_proles.c` (fails on purpose, the same way natively
and interpreted), each with `<name>.stdout` beside it, pinned by
`./officina/captare.sh -fixa`. `probatio_fixa_decipula.c` has NO
golden: it calls `getppid`, which exists natively and is not a
built-in, so native passes and interpreted must fail. If `getppid`
ever becomes a built-in the launcher test goes red; pick another
function then.

## 2026-11-30 — M5b I.8: gate mode, the list, native output no longer committed

- **Unknown options were silently ignored.** `cursor.sh -porta` (before
  the option existed) ran the whole 20-minute sweep. Found because the
  red tests never finished. Now `cursor: optio ignota: X`, exit 2,
  before the world is lowered. An option missing its argument lands
  in the same refusal.
- **`-porta`** runs only the suites named in
  `fixa/cursor_transitus.txt` (`-transitus <via>` overrides), ceiling
  60 s unless `-mora` is given. Verdict per suite: `idem`, or
  `REGRESSA` with a cause where one is known (`plagula deest`,
  `nativa deest`, `stdout differt`); a halt, timeout or bad exit gets
  a bare `REGRESSA` after the usual line. Summary
  `=== PORTA CURSORIS: N sanae | M regressae / K ===`; exit 1 if any
  regressed, exit 2 for a missing or empty list. The stdout exclusion
  table does not apply in gate mode: an excluded suite must simply
  not be listed.
- **Native output comes from the present tree**, not from committed
  files: `cursor.sh -porta` calls `captare.sh -transitus` first, and
  the cursor compares against `officina/build/nativa/` (`-nativa
  <dir>` substitutes a directory and skips the capture; the launcher
  test uses it to supply a wrong output). The 67 committed goldens
  (July) were deleted: all 55 that were compared differed, because
  credo's banner changed, and any suite gaining a section would stale
  its golden again.
- **Plain sweep** now reads the list when it exists and appends
  `NOVA` to a passing suite that is not in it; `=== INDEX: n novae
  ===` at the end. The column word `sine aureo` became `sine nativa`.
- **The list (199).** Three full sweeps (214/214/215 passing); a suite
  is listed if it passed all three, each under 10 s, stdout `idem`
  each time. Not listed although passing: ten slow ones (flatura,
  magnus, nervus, neumae_ductae, planta_lectio, sancti_corpus,
  sigillum, sonus, stilus_terminalis, stml_pulchrum), xar (one sweep
  of three), and five whose stdout depends on the surroundings
  (energia prints the host battery and takes another branch under
  the interpreter; psalmodia_tabula prints an elapsed time; commandi,
  entitas, multipart were already excluded).
- Gate time on the real list: 2 min 40 s with native binaries cached
  (199 sanae). Listed suites sum to about 145 s interpreted.

## 2026-12-18 - child that faults must not dump core on Linux (M6 I.5)

`_prolem_finire` raises a real signal so the interpreted parent's
credo sees what a native child would have shown. On WSL2 the
child took more than 5 s to die and credo reported "KILL (mora
excessa)" instead of ABRT / SEGV. `core_pattern` there is a pipe
(`|/wsl-capture-crash`), and the kernel ignores `ulimit -c 0` for
piped patterns: it streams a core image of the whole interpreter
with its loaded world. Fix: `prctl(PR_SET_DUMPABLE, 0)` before the
raise, Linux only.

Trap while debugging: the cursor's table column is CPU time
(`clock()`), not wall time. A suite that waited 5 s on a child
shows ~130 ms.
