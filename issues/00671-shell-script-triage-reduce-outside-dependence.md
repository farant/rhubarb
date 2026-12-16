<!-- issue 00671 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Shell-script triage: 466 scripts, the Windows test path, and ten to replace first

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: the repository's shell scripts (whole tree), tools/, fabrica actions
platforms: Windows chiefly; also any host without the GNU/BSD tool set
found by: X1-shell-triage.md (the Facts section, and F1, F4, F8)

This issue is a piece of work, not a single bug. It records the triage
of every tracked shell script so the numbers live in the repository,
and it names the order in which to take the outside dependence away.
The counts come from a text-match call graph plus reading about 60
scripts by eye; no script was run.

## What is wrong

Rhubarb has 466 tracked `*.sh` files (`git ls-files '*.sh' | wc -l`).
Getting from a clean checkout to passing tests on a machine that is
not a Mac needs a large share of them, and they call about 60 outside
programs (grep, awk, sed, sort, tr, find, nm, git, python3, clang and
so on) whose behaviour differs between GNU, BSD and Git-Bash. Native
Windows has none of them.

Each script is in exactly one class (first match wins, in the order
d, b, c, e, g, h, a, f):

| class | meaning | count |
|---|---|---|
| a | launcher: builds one program and runs it with "$@" | 76 |
| b | generated source list (`*_fontes_generata.sh`) | 42 |
| c | on the clean-checkout-to-passing-tests path | 163 |
| d | Claude Code hook (`.claude/hooks`) | 9 |
| e | commit gate or smoke test ("fumus"), and its helpers | 86 |
| f | developer utility run by hand | 69 |
| g | fetches an outside corpus (curl, git clone) | 9 |
| h | Mac-only by nature (sips, xcrun, caffeinate, Mach-O) | 12 |
| | total | 466 |

How class c (163) is on the path: 28 roots (the 16 suite runners, the
two port gates porta_windows.sh and porta_linux.sh, 4 under
tools/windows, 6 under tools/linux); 75 only because `bin/fabrica`
(the house build tool) runs them as actions; 32 called or sourced by
another class-c script; 3 sourced through a built path; 8 run by a
test binary; 17 are fixtures the crusta (shell parser) tests read as
data and never run.

### Load-bearing on Windows

- **Today** (what the Windows port actually runs): 3 scripts
  (porta_windows.sh, tools/windows/aedilis_struere.sh,
  tools/windows/probationes.sh) plus the 2 they source
  (tools/aedilis_fontes_generata.sh, tools/provenientia_scribere.sh):
  **5**, rising to **about 13** with the scripts that tests built
  there run (gesta/fori.sh, gesta/tabulariumd.sh,
  tools/secretum_mittere.sh with ssh_fictus.sh,
  probationes/fixa/tls/generare.sh).
- **At parity with the Mac** (compile_tests.sh, the 15 subsystem
  suites and the fabrica actions they pull): 163 in class c, less 17
  data fixtures, less 7 Linux-only, less 4 Mac oracles that skip
  themselves = **135 scripts that would run**, plus 9 generated lists
  they source. **75 of the 135** are there only because fabrica runs
  them as actions (see `tree-walking-tests-pull-every-producer`).

### The ten whose replacement by a house program removes the most

Ranked by distinct outside programs (compilers and dirname, basename,
mkdir, rm, cp, mv, touch, sleep left out) times how often the path
runs them.

| # | script | outside programs | note |
|---|---|---|---|
| 1 | compile_tests.sh (1361 lines) | head, grep, sort, find, awk, mktemp, ar, xargs, tee, comm, wc, tr; clang by name; lldb, fswatch, inotifywait in side modes | the root runner |
| 2 | tools/windows/probationes.sh | grep 11, tr, cut, sed, head, sort, awk, xargs, find, wc, timeout, cmd, cygpath | the Windows root runner; one house runner would replace 1 and 2 |
| 3 | crusta/instrumenta/differentia_exemplariorum.sh | tr, wc, awk, grep, git, sort, diff, readlink -f, mktemp, tar | `git archive` piped into tar, whose options differ GNU/bsdtar |
| 4 | tools/amalgama_fontes_generare.sh | awk, grep, sort, wc, tr, sed, find, comm, cmp, diff, head | fabrica action |
| 5 | tools/compile_tests_fontes_generare.sh | sort, awk, mktemp, sed, wc, tr, uniq, cmp, diff, grep, head | writes the list compile_tests.sh sources |
| 6 | tools/amalgama_excludenda_generare.sh | awk, grep, sort, sed, tr, wc, mktemp, find, head, cmp | fabrica action |
| 7 | silva/, tessera/, officina/amalgamare.sh (one body) | nm, awk, sort, comm, head, cmp, diff, wc, tr, grep | `nm` output differs Mach-O/ELF; no nm beside MSVC |
| 8 | tools/speculum_generare.sh | awk, sort, wc, tr, git, cksum, find, head, sed | fabrica action |
| 9 | silva/instrumenta/lexicon_c89_generare.sh | grep, awk, wc, sed, sort, diff, mktemp, cut, paste, tr | fabrica action |
| 10 | tools/hospes.sh | stat (both forms), sysctl, nproc, uname | sourced by 10 runners; every BSD/GNU split goes through it |

Next in line: tools/aedilis_porta.sh, porta_windows.sh,
tools/sigillum.sh (md5sum / md5 / shasum).

### Smaller portability notes from the same pass

- `readlink -f` in crusta/facies.sh:12 and
  crusta/instrumenta/differentia_exemplariorum.sh:51: absent on macOS
  before 12.3.
- `ln -s` in tools/capsula_radicis.sh:23 and
  tools/praeparare_hospitem.sh:81: Git-Bash copies instead of linking
  unless MSYS=winsymlinks is set (inferred).
- `chmod` in tools/secretum_mittere.sh:78, whose test checks mode
  0600: mode bits are mostly ignored on NTFS (inferred).
- 118 of the 466 (76 launchers and 42 generated lists) are
  boilerplate; one house launcher driven by
  `bin/aedilis <x> --varians windows --partes` could make them one
  table.

## Where

- the whole tree: `git ls-files '*.sh'`
- `pythonica/silva.py:1552-1763` the PORTAE table (67 gate commands)
- the 11 `*aedificatio.stml` files (136 fabrica actions)
- `porta_windows.worklog.md` (the Windows port log)

## Why it matters

The plan's Windows parity, and any host without Homebrew and Apple's
tools, depends on this path. As things stand parity means carrying
135 scripts and their 60 outside programs to Windows, or replacing
them. Replacing the ten above removes most of the outside programs
from the path; the two runners (1 and 2) and the fabrica-producer
question decide most of the size.

## Suggested fix

1. Decide whether tree-walking tests should depend on every producer
   (`tree-walking-tests-pull-every-producer`); if not, the parity
   path falls from 135 toward the suite runners and their helpers.
2. Write one house test runner (a subcommand of `bin/fabrica` or
   `bin/ferramenta`, the house tools) to replace compile_tests.sh and
   tools/windows/probationes.sh.
3. Take items 3 to 10 in order, each into a house program, keeping
   byte-identical output so the change can be checked by `cmp`.
4. Fix the individual faults filed beside this one:
   `hospes-puts-windows-on-posix-arm`,
   `officina-runner-uses-bsd-stat-form`,
   `suite-runners-name-clang-directly`,
   `tests-exec-bin-bash-and-shell-scripts`,
   `toml-xml-suites-need-python3`.

## How to verify

Re-run the triage at the new commit: count `git ls-files '*.sh'`,
rebuild the call graph from the class-c roots, and count outside
programs at command position on the path. The parity count (135) and
the number of distinct outside programs on the path should fall with
each replacement. On Windows, the scripts that tools/windows runs
should stay at 5 or fewer.
