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
