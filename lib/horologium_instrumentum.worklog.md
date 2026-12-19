# horologium worklog

## 2026-12-12 - a house clock tool in place of perl and bc

Fran asked for a survey of `perl` and `bc` use, then approved the
tool. The survey found 54 of 61 calls were one job: read the time with
sub-second precision (`perl -MTime::HiRes`) and subtract two readings
(`bc`). The Mac's bash is 3.2 and has no sub-second clock of its own.
`bc` is missing in Git Bash on Windows.

`bin/horologium` has four verbs: `nunc [-ms]`, `differentia A B...`,
`minor A B` (answers by exit status), `quotiens A B [N]`. The logic is
in `lib/horologium_instrumentum.c` so it can be tested; the main only
reads the clock and prints.

Decisions:
- Whole microseconds in s64, no floating point. Parsing accepts the
  forms the scripts already produce, including bc's ".5" with no
  leading zero. Digits past the sixth are cut, not rounded.
- Output always has six fraction digits ("0.744230"). bc printed
  ".74423"; the scripts' fix-ups for a missing leading zero are now
  no-ops and were left in place.
- `nunc` reads the MONOTONIC clock (fenestra_tempus), not the time of
  day. Every use in the house is an interval, and the monotonic clock
  is system-wide, so readings from different processes compare. On
  the Mac it does not advance while the machine sleeps, where the old
  perl reading did.
- It is not a calculator. Four verbs, no expressions.

Scripts reach it through `tools/horologium.sh` (sourced), which
defines hor_nunc, hor_nunc_ms, hor_differentia, hor_minor and
hor_quotiens and exports them, because `compile_tests.sh` runs its
workers in `bash -c`. If `bin/horologium` is missing (a fresh tree:
the suite itself builds the tools) the helper falls back to whole
seconds from `date` and shell arithmetic, and says so once. The choice
is made once when the helper is first sourced and exported, so a tool
built in the middle of a run does not change that run: monotonic
readings and epoch readings must not be mixed.

`tools/fabrica_fumus.sh` writes a small script that fabrica runs as an
action; the tool's path is written into that script, since an action
does not necessarily inherit the caller's environment.

Measured on Ubuntu: 50 readings take 0.04 s with the tool and 0.28 s
with perl.

Left on perl: the word generator in `run_benchmark.sh`, the time limit
in `tools/tegmen_probationum.sh` (alarm then exec), and a four-byte
patch in `probationes/probatio_icones_iconutil.sh` (Mac-only test).
