# ferramenta (bin/ferramenta) worklog

## 2026-12-15 - one binary for the small script tools

Fran: "i wonder if it might make sense to combine everything into a
kind of busybox binary so we're not multiplying tools/build scripts
too much".

`bin/json` and `bin/horologium` are now `bin/ferramenta json` and
`bin/ferramenta horologium`. The first word picks the tool; the rest
is unchanged, exit codes included.

- `lib/ferramenta.c` holds the table and one small function per tool.
  It is pure: arguments, a function that reads standard input, and the
  clock value come in; output text, error text and a status go out. So
  the choosing and the usage messages are tested like any library.
- `tools/ferramenta.c` does only what touches the outside: standard
  input, the clock, writing.
- The work itself stays in `lib/json_instrumentum.c` and
  `lib/horologium_instrumentum.c` with their own tests. Their worklogs
  moved beside them.

Adding a tool: a pure library with its test, one function and one row
in `lib/ferramenta.c`. No new build script or build action.

Decisions:
- Subcommands, not symlinks named after each tool: symlinks are
  awkward on Windows.
- Light libraries only (no silva, no sqlite, no windowing), because
  scripts want this binary early in a fresh clone.
- Standard input is read only when a tool asks for it. `json condere`
  must never wait on a terminal; the test counts the reads.

Planned next, agreed with Fran: an applet that turns a file into a C
array (the `od | awk` line pasted in ten generators), a digest applet
(`shasum`), a file-facts applet behind tools/hospes.sh (`stat`). Not
planned: `readlink -f` (used to find the repo, so it cannot depend on
a tool inside it) and `date +%s` (bash's SECONDS does that job; this
clock has an arbitrary start and is no calendar).

Checked on Ubuntu against the two old binaries: 36 calls, good and
bad, same output and exit code every time.

## 2026-12-15 - infigere: a file as the body of a C array

`bin/ferramenta infigere < plagula` replaces the `od -An -v -tx1 | awk`
line that ten `tools/*_infigere.sh` generators each carried (eleven
copies). Library: lib/infixum_instrumentum.c.

- The format is fixed by the committed generated files: sixteen bytes
  a line, then one last line of three spaces, even for empty input.
  All ten outputs came out byte-identical, and so did six other inputs
  compared with the old pipeline (empty, 1, 16 and 300001 random
  bytes, a binary, a source file).
- The scripts check that the binary exists and stop with exit 2 if a
  conversion fails. Inside `paria | while ...` the exit only leaves
  the loop's subshell, so the loop itself also has `|| exit 2`.
  Before, a failed `od` would have produced an empty array silently.
- The ten build actions name bin/ferramenta as an input, as the
  capsula actions do with bin/capsula_generare.
- Seven of the ten scripts are still nearly the same text around that
  line (one array, one function returning it). Left alone here.
- Not handled: on Windows stdin and stdout are in text mode, which
  would damage binary input. bin/ferramenta is not built there yet;
  set binary mode in tools/ferramenta.c when it is.

## 2026-12-15 - sigillum: digests instead of shasum

`bin/ferramenta sigillum [-256|-1|-5] [-nudum] [plagula...]`, library
lib/sigillum_instrumentum.c (SHA-256 from lib/sigillum, SHA-1 and MD5
from lib/friatio). Scripts call it through `tools/sigillum.sh`.

- Output is exactly shasum's `<digest>  <path>`, because some scripts
  digest those lines again and compare with a pinned value (vendor
  BearSSL tree, XML suite manifest, SHA256SUMS, corpus.versio).
  `-nudum` prints the digest alone and replaces the `| cut` after it.
- tools/sigillum.sh is run, not sourced, so `xargs -0` can call it
  from any directory. It falls back to the system's tool when
  bin/ferramenta is missing or too old to know `sigillum` (exit 2,
  before stdin is read): some callers run before anything is built.
  The digest is the same either way, so the fallback changes nothing
  but time. That is also why the build actions declare the script and
  not the binary as an input.
- Files are read in pieces through a callback (the NDK archive is
  hundreds of MB), and through lectiones, so fabrica sees them as read.
- A path with a backslash or newline is refused: shasum escapes those.
- tools/instrumentum_unitas.sh had its own md5/md5sum switch for cache
  keys; it now uses `-5`. Same digests, so existing caches stay valid.
- oraculum_silvae_struere keeps SHA-1 for a cache key; only the NDK
  (Google's manifest) and the iOS keychain really need SHA-1.
- fabrica_fumus used shasum as an outside witness for fabrica's
  digests. It now uses the same library as fabrica; the independent
  check is the published vectors in probatio_sigillum.
- Left alone: secretum_mittere.sh (handles a secret, has its own
  fallback, the remote side is sha256sum), its test stub, and `cksum`
  (POSIX, present everywhere).

## 2026-12-15 - status: file facts instead of `stat`

`bin/ferramenta status -via|-inodus|-tempus|-mensura|-modus...
plagula...` prints the named fields in the order given, one line per
file. Library: lib/status_instrumentum.c. Scripts reach it through
tools/hospes.sh: hospes_inodi, hospes_status, hospes_tempus, and new
hospes_mensura (bytes) and hospes_modus (octal permissions).

- Why named fields: BSD and GNU `stat` share no format letters, and
  each wrong form fails quietly (GNU `stat -f` describes the file
  system). One signature in tools/nexus_probationis.sh was empty on
  Linux for that reason until porta-windows.
- hospes.sh falls back to the system `stat` when bin/ferramenta is
  missing or too old. Both ways give the same values, so building the
  tool in the middle of a run changes nothing.
- Symbolic links are now followed, also in the fallback (`-L`). Plain
  `stat` described the link itself. No caller passes a link except
  silva/scribe.sh, which wants /dev/fd/0 followed.
- hospes.sh's callers make one call for many files, so the cost stays
  one process, as before (20 x 270 files: 0.08 s against 0.09 s).
- Left alone: excubitor.sh (must run alone, copied out of the tree,
  and already handles both forms), tools/secretum_mittere.sh, and
  officina/compile_probationes.sh (two `stat -f` lines, used only for
  the "mutata" count; another branch is working on officina).
- For a future Windows build: MSVC's stat gives inode 0 for every
  file, so -inodus would need GetFileInformationByHandle.

## 2026-12-15 - durations: $SECONDS instead of `date +%s`

Ten scripts measured whole seconds with two `date +%s` calls. They now
use bash's own `$SECONDS` (as tools/custos.sh already did): no process,
same resolution. Every start and end is read in the same shell, which
`$SECONDS` requires: it counts from the start of each bash process, so
values from two scripts cannot be compared.

`date +%s` stays where a real date is written down (silva/identitates.sh,
tools/instituere.sh), and in the fallbacks of tools/horologium.sh and
fabrica_fumus, whose values cross processes. The two knotapel
demo_117 scripts are finished experiments and were left alone.

That ends the list this file began with: jq, perl, bc, zsh, od,
shasum, stat and the elapsed-time use of date. `readlink -f` and
`cksum` stay (present on both systems).

## 2026-12-15 - one command from a fresh clone; the message for an old binary

- tools/ferramenta_struere.sh builds bin/aedilis itself when missing
  (as tools/fabrica_struere.sh does). Before, a fresh clone answered
  "aedilis fracta" without naming the remedy. README has a setup
  section with this one command.
- "ferramentum ignotum" now names ./tools/ferramenta_struere.sh: the
  usual cause is new scripts with an old binary. Binaries built before
  today still print the old text, since the message is in the binary.
- probatio_combinado, the README's old example, is a windowed demo and
  runs nothing on Linux (exit 2). The README now gives piscina first.

## 2026-12-16 - bin/ferramenta on Windows

Same command as elsewhere: ./tools/ferramenta_struere.sh, which under Git
Bash hands over to tools/windows/instrumentum_struere.sh. That script is
the general form of the moderamen one (tools/X.c -> bin/X.exe, closure
from aedilis, MSVC environment captured once by tools/windows/ambitus.sh,
which tools/windows/probationes.sh now uses too). About 8 s. bin/fabrica
does not exist there, so the binary's provenance digest is "ignotum".

What had to change in the program:

- stdin, stdout, stderr in binary mode. Otherwise the CRT writes CR LF
  for every newline and stops reading at octet 0x1A.
- `status` reads file facts through a new pair,
  lib/status_lector_posix.c / _windows.c. The CRT's stat gives inode 0
  for every file and refuses files over 2 GB; the Windows half asks the
  file handle instead. -inodus is the NTFS file index, the same number
  Git Bash's stat prints. -modus is an approximation there (666, 444
  for read-only, 777 for directories), so do not compare modes across
  systems.
- Text in UTF-8, through a manifest linked into the .exe
  (tools/windows/utf8.manifest, Windows 10 1903 or later). Without it
  "é" became one byte of the old code page and Greek became "?", both in
  `json condere` values and in file names.
- `sigillum -nudum` accepts a path with a backslash: the path is not
  printed, so nothing is ambiguous. With the path printed it is still
  refused, on every system.

Compared on this PC with sha256sum, sha1sum, md5sum, stat and od: all
agree, including a 3 GB sparse file, spaces, accents, a read-only file
and the octets CR, LF, 0x1A, 0. One difference, where Git Bash is the odd
one out: a time half a second before a whole second before 1970 is
rounded down by us (as st_mtime is), towards zero by its stat. The ten
tools/*_infigere.sh scripts reproduce their committed files octet for
octet.

The edit hooks (.claude/hooks) now run on Windows. Only the guard for
generated files does real work there; the others need silva, canon and
natura tools that are not built, and stay silent. Seen on the way: that
guard looks for "NE MANU EDITES" or "NOLI MANU MUTARE" in capitals, and
the files written by the _infigere.sh scripts say "noli manu mutare", so
they are unguarded on every system.
