
## 2026-09-11 — the mode pair: copy drops it, and status couldn't see it

Found while designing `fasciculum` (`project-specs/fasciculum-spec.md`
§7), by reading, before any bundle code existed. Two gaps, one cause —
nothing in this library could set or observe a file's executable bit.

1. **`filum_copiare` does not preserve mode.** It is a plain
   `fopen`/`fread`/`fwrite` loop (`lib/filum.c:814-865`), so the
   destination gets whatever `fopen("wb")` plus umask gives it,
   typically `0644`. The only chmod in the house lived inside
   `filum_directorium_creare_cum_modo`, which handles DIRECTORIES.
   Consequence for the next library up: a binary copied into
   `Foo.app/Contents/MacOS/` lands non-executable, and a bundle whose
   executable is not `+x` fails at double-click **with no diagnosis** —
   Finder simply declines. That is the worst failure shape this arc
   could have shipped, and it would have shipped silently.
2. **`FilumStatus` had no execute flag** — `mensura`,
   `est_directorium`, `est_filum`, `potest_legere`, `potest_scribere`
   and nothing more. So even once the bit could be set, a test could not
   assert the bit it had just set. A guard you cannot observe is not a
   guard.

Added: `filum_modum_ponere(via, modus)` (chmod, refusing a NIHIL path
and a failed call rather than returning quietly) and
`FilumStatus.potest_exsequi`, set in both the `_WIN32` (`_S_IEXEC`) and
POSIX (`S_IXUSR`) arms of `filum_status`. The field is APPENDED;
`filum_status` fills every member explicitly, so growing the struct is
safe here — contrast the house rule about structs that are allocated
without `memset`.

**`chmod` needed no NEW feature-macro work — but not because the dance
is unnecessary.** The plan warned that `-std=c89` defines
`__STRICT_ANSI__` and might hide `chmod` the way it hides `strtoll`. It
did not, and the first draft of this note credited `<sys/stat.h>` for
that. Wrong reason, worth correcting because it would mislead the next
reader: `lib/filum.c:1` already includes `postulata_posix.h` — codex 85
enforces it as the FIRST include — and that header is precisely where
the dance happens (`_DEFAULT_SOURCE`, chosen because glibc under
`-std=c89` hides POSIX declarations while Darwin is permissive). On
macOS `<sys/stat.h>` alone would indeed have sufficed; on Linux glibc it
would not, and the header that saves us was already in place. Nothing
needed adding — which is not the same as nothing being needed.

**The Windows arm is written but unverified.** The neighbouring
`filum_directorium_creare_cum_modo` guards every `chmod` with `#ifndef
_WIN32`, and the first draft of `filum_modum_ponere` called bare `chmod`
unconditionally — which would not even compile under MSVC, where the
spelling is `_chmod` and `mode_t` does not exist. It now mirrors the
file's own convention: `_chmod` under `_WIN32` (from `<io.h>`, already
included in that arm), `chmod` otherwise. Untested; we build only on
macOS. Two Windows caveats recorded rather than papered over — `_chmod`
honours only the write bit, and `_stat` derives `_S_IEXEC` from the file
EXTENSION (.exe/.com/.bat) rather than from any real permission. So
`potest_exsequi` is exact on POSIX and approximate on Windows.

**The test pins the reason the pair exists.** After setting `0755` on a
file it copies it and asserts the copy is NOT executable — so if anyone
later teaches `filum_copiare` to preserve mode, that assertion fails and
names the change rather than letting two behaviours drift apart
silently.

**One ordering hazard worth copying.** The test writes to fixed `/tmp`
paths, and `fopen("w")` does not reset an existing file's mode — so a
leftover `0755` file from an interrupted run would break the very first
assertion for a reason unrelated to the code. It therefore DELETES both
paths at the start, not only at the end. Same shape as the shared-fixture
lesson from plist's arc.


**Calibration, and what the plant refused to do first.** The intended
plant was to short-circuit the call — `FALSUM && chmod(…)`, which keeps
every variable referenced so nothing trips `-Wextra`'s unused-parameter
check. `silva.planta` REFUSED the obvious anchor: the statement
`si (chmod(via, (mode_t)modus) != ZEPHYRUM)` occurs THREE times in this
file — once here, twice in `filum_directorium_creare_cum_modo`, which
happens to name its parameters `via` and `modus` too — and the tool will
not guess which one was meant. The right call: planting into the
directory function would have reddened a different test and taught the
opposite lesson. The `#ifdef _WIN32` arm then supplied a unique anchor
almost by accident, since `_chmod` appears exactly once, making the span
`_chmod` → `#else` → `chmod` unambiguous.

RED on exactly one assertion — `st.potest_exsequi` at
`probatio_filum.c:1017`, the line immediately after 0755 is set — and
green again after the revert. The tightness is itself the evidence: with
`chmod` blinded, the later `CREDO_FALSUM(st.potest_exsequi)` assertions
and the copy assertion all still passed, because absent a working
`chmod` the bit is correctly absent everywhere it is expected to be
absent. A plant that reddens one assertion and only one is aimed at the
thing it claims to test.

## 2026-09-11 (later) — no mkdir -p existed, and delere already did rmdir

Found while reviewing fasciculum plan 1 task 3 before writing it. The
plan's `fasciculum_scribere` creates each entry's parent with
`filum_directorium_creare_si_necesse(via_directorium(absoluta))`. That
cannot work, and the reason is a gap in THIS library.

**All three directory creators are a single `mkdir`.**
`filum_directorium_creare`, `_si_necesse` and `_cum_modo` each call
`mkdir` exactly once. So a nested virgin path fails with ENOENT:
writing `<area>/Probatio.app/Contents/Info.plist` needs `Contents`,
whose own parents `<area>` and `Probatio.app` do not exist yet. The
bundle writer's first gate (H4) could never have gone green, and H6's
own fixture setup line would have failed before it asserted anything.

Diagnosed by reading, then CONFIRMED by assertion rather than left as
a claim: the test asserts
`CREDO_FALSUM(filum_directorium_creare_si_necesse(nidus))` on a
three-deep virgin path, and it passes. That assertion is also the
record of why the new function exists — if anyone later makes
`_si_necesse` recursive, it goes red and names the change instead of
letting two overlapping behaviours drift. Same device as the
copy-drops-mode assertion above.

Added `filum_directorium_creare_cum_parentibus` (mkdir -p): walk the
path, terminate at each separator, create the prefix if missing,
restore. Starts at index I so an absolute path never tries to create
`""`; a `//` run is skipped as an empty segment; a trailing `/` names
only parents. **No rollback** on a mid-path failure — what was created
stays, which is mkdir -p's own behaviour and matches
fasciculum-spec §5. **The inner error is not overwritten**: a failing
`_si_necesse` has already set `mkdir fracta` or `via existit sed non
est directorium`, and the second of those — a path component that is a
FILE — is far more useful than any generic message I could put over
it.

**This is not only a bundle problem.** `concha`, `mensa` and
`villa_agens` all call the single-level creators today, so any of them
that builds a nested path carries the same latent ENOENT. Fixing it in
`filum` reaches them; fixing it inside fasciculum would have buried a
general capability where no other consumer could reach it. The only
`mkdir -p`s in the tree were TEXT inside shell scripts that `aedilis.c`
and `silex.c` generate — a build-script string, never a C capability.

**`filum_delere` is `remove()`, not `unlink()` — so it already deletes
empty directories.** The header says only "Delere filum", and on the
strength of that comment alone I was about to add a redundant
`filum_directorium_delere`. POSIX `remove()` routes a directory to
`rmdir`, so the teardown unwinds its own tree bottom-up with the call
that was already there. Two notes kept with it: C89 leaves `remove()`
on a directory IMPLEMENTATION-DEFINED (POSIX is what makes it work
here), so the test pins platform behaviour on purpose and says so; and
this is what makes the fixture honest, because with no way to remove a
directory the "scribere created these" assertions would be true only
on a virgin machine and pass for the wrong reason ever after.

Calibration: blinding the parent loop (`i < longitudo && FALSUM`,
which keeps `i` read in the condition so nothing trips
`-Wunused-but-set-variable`) reddened FOURTEEN assertions — the create,
every existence check, the idempotence pair and the file write. Wide
rather than surgical, and correctly so: the function *is* that loop, so
nothing downstream of it survives. Contrast the mode pair above, where
one red was the right expectation because only one assertion read the
field.

## 2026-09-14 — `filum_arborem_delere`: rm -r without following links (briar plan 7, Task 2)

**Why.** briar `-app` replaces its own `.app` bundle (briar-spec §4.8,
A6), and a bundle is a directory tree. filum could delete a file or an
EMPTY directory (`remove()`), never a tree.

**Why not `directorium_ambulare`.** `lib/iter_directoria.c:176`
classifies each entry with `stat()`, which follows symbolic links: a
link to a directory is reported as a directory and walked INTO, so a
delete built on that walk would empty the link's target, outside the
path it was given. Here `lstat()`: a link is unlinked as a link and its
target is never touched. The gate builds exactly that case (`nexus ->
/tmp/test_rhubarb_arbor_aliena`, a witness file inside) and asserts the
witness survives.

**Root refused by IDENTITY, not by string.** The plan refused
`strcmp(via, "/")`, but `//`, `/.` and `/tmp/..` name the same directory
and would have passed. Now, once `lstat` says directory, its
`st_dev`/`st_ino` are compared with `stat("/")`, and a failing
`stat("/")` refuses too (fail closed). The gate's `"/"` assertion runs
through that same line, so one TESTED guard covers every spelling.
**Never plant a fault there**: the test calls the function on `/`, and
a broken refusal would delete whatever the user can write. The function
and the test both say so beside the line.

**Re-read until empty, with a pass limit.** `readdir` after `unlink`
may skip entries on some file systems, so a directory is re-read until
a pass removes nothing. The plan's loop had no bound: an entry that
`readdir` returns but `lstat` reports as ENOENT counts as deleted
(ENOENT = nothing to delete = VERUM) and would loop forever. XVI passes,
then `rmdir` fails and names itself. Named, not reachable by a test.

**`MMMMXCVI` buffer, not `PATH_MAX`.** No lib file uses `PATH_MAX`;
macOS's is 1024 and its visibility under strict flags varies. The
neighbour `filum_directorium_creare_cum_parentibus` uses 4096. Named
limit: the buffer lives in each recursion frame, so a tree nested about
2,000 levels deep (the most a 4,096-byte path allows) would need about
8 MB of stack. A bundle is five levels.

**The examen refused the first implementation, and the fault was its
lexicon.** `ENOENT` unknown although `<errno.h>` is included (a
violation, so REICE), `lstat` and `rmdir` implicit calls, and `symlink`
in the probatio. clang accepted everything; no committed C file had used
any of the four names. Healed in `silva/fontes/systema_posix.h` (its
new worklog has the certification), not worked around.

**Gate** (17 assertions; the pre-clean uses `filum_delere`, never the
function under test): a three-level tree plus a link to an outside
directory deleted, the witness intact, a second delete of the absent
tree VERUM, NIHIL / "" / "/" refused, a plain file removed. Born red
against a stub returning FALSUM: 5, predicted 5. Suite 294/294.

| Plant | Predicted | Observed |
|---|---|---|
| `stat` for `lstat` | 4 | 4 — lines 1150, 1151, 1153, 1155 |

Under the plant the first delete descends through the link, deletes the
witness, then `rmdir` on the link fails; the tree remains; the second
delete fails the same way. The plan hedged "3 or 4"; counting what the
leftover link touches gives 4 in ANY `readdir` order, because the
delete fails at the link whether it is visited first or last. The
witness line is the one that matters: it separates "a delete that
failed" from "a delete that reached outside its path".

## 2026-10-02 - mkdir -p race (found by the thesaurus concurrency test)

`filum_directorium_creare_si_necesse` did stat() then mkdir(). Two
processes creating the same fresh directory: both see "absent", one
mkdir wins, the other gets EEXIST and the function returned FALSUM -
although its contract says "VERUM ... vel iam existit". Found by
fabrica plan 2 T3's two-writer store test ("mkdir fracta" on the
blobi/<xx>/ prefix dirs, ~9 failures in 400 puts). Fix: after a failed
mkdir, stat again; a directory there now = success (error cleared).
Pinned by a probatio_filum section: two forked children create the
same 300 fresh nested paths in the same order (red 3/3 before, green
3/3 after). Matters for T6 (parallel executor) too.

## 2026-10-08 - filum_appendere_firmiter (vates-plan-2 T1)

**Why:** `filum_scriptor_sync` is `fflush` only - it reaches the kernel's
buffers, not the disk. Three append-only logs need a line that is ON DISK
before the call returns: the vates ledger (`rationarium`), herbarium's
sighting index, and optchat's message log (Taelin's OptChat §2: "each line
is written with one write and then fsync").

**What:** `open(O_WRONLY|O_APPEND|O_CREAT, 0644)`, ONE `write`, `fsync`,
`close`; any failure -> FALSUM with a named `_filum_error_ponere`; the open
is recorded with `lectiones_notare(LECTIO_SCRIPSIT, via)` like every other
writer here (fabrica provenance). O_APPEND + a single write keeps lines
< PIPE_BUF from different processes from interleaving. `_WIN32` branch
returns FALSUM with a named error rather than untested Windows code.

**Proof:** probatio_filum block (create, append order, empty content,
absent directory). Plants: O_APPEND -> O_TRUNC red at :1301/:1307; open
failure returning VERUM red at :1312. NOT provable by a test: the fsync
itself (would need a crash) - the claim rests on reading the code.
silva's amalgam regenerated: no diff (it does not embed this part).

## 2026-10-21 - FilumStatus.modus + est_socket (canalis T1)

canalis must refuse a parent directory with any group/other bit and must
tell a stale socket from a regular file, and examen code 96 forbids a raw
`stat` outside filum - so `FilumStatus` grew two fields at the END
(`integer modus` = st_mode & 07777, `b32 est_socket` = S_ISSOCK; Windows:
& 0777, FALSUM). No caller builds a FilumStatus by initializer, so the
addition is source-compatible. Section "status modus et socket": file
0640, directory 0700, a bound AF_UNIX socket -> est_socket, neither file
nor directory. Note `filum_existit` (fopen "r") reports a socket as
absent - use `filum_status` to ask "is anything there".

Linux: filum_seram_capere's 7 assertions fail under
tools/linux/probatio.sh because the container mounts the tree READ-ONLY
and the lock file lives in build/ (by design: two trees must not share a
/tmp lock). Environmental, older than this change; the new section passes
on musl and glibc.

## 2026-10-24 — S lines for chmod and directory removal (fabrica-8 T1.1)

`filum_modum_ponere` now notes S (a mode change is a write: fabrica-8 forbids raw chmod outside
filum, so the trace must name it), and `filum_arborem_delere` notes S for the directory itself after
rmdir (its children were already noted; `filum_directorium_creare` notes creation). No new delete
function needed for raw rmdir: `filum_delere` uses remove(), which removes an empty directory too.
Test: probatio_lectiones 'IIe. modus et arbor deleta' (paths in the credo area); plants removing
either notare line are red at their own assertion.

## 2026-12-11 - durable append and file lock on Windows

Two functions were stubs on Windows and made the file identity in
machina fail there.

filum_appendere_firmiter: one write and then a commit of the file to
disk, the same contract as write plus fsync. The file is opened in
binary mode so line endings are not translated.

filum_seram_capere: the first byte of the lock file is held
exclusively through the C runtime, tried without waiting and
repeated every ten milliseconds up to the limit, like the flock
loop. Children do not inherit the descriptor. One difference: on
POSIX the lock is advisory, on Windows that byte is really closed to
other readers; the lock file holds nothing, so it does not matter.
The file now includes the Windows system header for the sleep.

## 2026-12-12 - Windows: text mode, tree delete, drive segment

Three finds from getting probatio_silex and probatio_git green on
Windows.

- `filum_scribere_literis`, `filum_appendere_literis` and
  `filum_lector_aperire` opened with "w", "a" and "r". On POSIX that is
  the same as binary; on Windows the C runtime turns "\n" into "\r\n"
  on write and strips it on read. Every file the house wrote from a C
  string had Windows line ends there. Now "wb", "ab", "rb" everywhere.
  The existence probe in `filum_existit` still opens with "r"; it reads
  nothing.
- `filum_arborem_delere` refused on Windows. It now has a Windows arm
  with the same contract: a reparse point is removed as itself and
  never entered, the root is refused by resolved full path (three
  characters or fewer, "C:\"), and the read-only attribute is cleared
  before delete, because POSIX unlink ignores a file's mode and
  DeleteFile does not. UNC share roots are not specially refused.
- `filum_directorium_creare_cum_parentibus("C:/a/b")` failed: it tried
  to create the segment "C:". The loop now skips a drive-letter
  segment on Windows.

## 2026-12-16 - filum_movere replaces an existing file on Windows too

The CRT's `rename` refuses when the target exists; POSIX `rename`
replaces it in one step. So "write a temporary file, move it into place"
worked once on Windows and failed every time after. Now MoveFileExA with
MOVEFILE_REPLACE_EXISTING there. Found by probatio_diurna (its purge
rewrites the index). Test: probatio_filum_movere, kept apart because
probatio_filum does not build on Windows; red without the fix.

Still with a plain `rename`: lib/aerarium.c and lib/arca_anulus.c, which
do not work on Windows yet for other reasons (0600 modes).
