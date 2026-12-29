# tools/vexilla.sh — worklog

## 2026-11-02 — budget B2 J10: sourcing without subprocesses

vexilla.sh is sourced ~1300 times per merge (runners, wrapper scripts,
probatio_una) and cost ~11 ms each over a bare `bash -c :` (16.7 vs
5.4 ms): `$(cd "$(dirname …)/.." && pwd)`, `$(printf | cksum | cut)`,
`$(cat sigillum)`. Now:

- root from BASH_SOURCE by suffix strip when it is absolute and ends in
  /tools/vexilla.sh; anything else (relative, odd form) falls back to the
  old cd/pwd. A non-canonical absolute path still works (paths only).
- the signature is read with `read -r` (builtin), `cut` replaced by
  `${h%% *}`.
- cksum of the table is a PURE function of the table, so it is cached in
  the exported VEXILLA_CKSUM as `hash TAB joined-table`; a child reuses
  it only when the joined table matches exactly, otherwise recomputes.
  The signature FILE format (cksum) and the latina.h touch rule are
  unchanged — briar has its own sigillum code and aedificatio.stml
  declares the file as a shared trace, so the format must not move.

Measured (load ~8): cold 16.7 -> 9.6 ms, child with cache 16.1 -> 5.8 ms
(bare bash 5.3). ~10-14 s per merge.

The vexilla gate never tested the signature/touch logic. New section VII
on a scratch copy: first sourcing touches latina.h and writes the
signature; a re-source does not touch; a changed table WITH the old
VEXILLA_CKSUM exported still touches; relative sourcing finds the same
root. Plant (cache reused without the table check) -> the "tabula
mutata" case FRACTUM; restore green.

Test trap: macOS `date -j -f %Y%m%d%H%M` fills the unspecified SECONDS
from the current time — compare mtimes against a reference file touched
with the same `touch -t`, never against a computed epoch.

## 2026-12-01 — `-ffp-contract=off` (officina M5b II.3)

clang contracts `a * b + c` into one fused instruction by default
(arm64 `fmadd`, vector `fmla`/`fmls`), even under `-std=c89`. One
rounding instead of two, so the last bit can differ from what the
source says. Officina's interpreter and native backend do the two
steps. The discrepancy showed as suite `glyphae_ductae` failing
interpreted only.

Measured before deciding (Fran chose the flag over naming the
difference or patching one comparison):
- 30 of 476 objects in build/probationes/libradix.a held fused
  instructions (dithering_exemplaria_velox 115, dithering_exemplaria
  75, cellae 63, tempus 45, neumae_ductae 33, tibia 29, color 27 ...).
  After the flag: 11, all in sqlite3.o (vendored, own flags).
- Full root suite with the flag: 3 of 486 suites changed - seven
  pinned values (dithering_exemplaria_velox: three digests;
  glyphae_ductae: one pixel in each of two 6x8 pictures; tibia: two
  fingerprints). Re-pinned, each with a dated comment.
- Speed, one run each (indicative only): cellae 15.5 -> 16.5 s,
  cellae_lenta 19.1 -> 20.5 s, dithering_exemplaria_velox 3.67 ->
  3.84 s; the rest within noise.
- Subsystem gates run with the flag, nothing moved: tessera 15/15,
  ludus_tessera 8/8, agmen-vectorizatio, villa, officina 19/19,
  gesta, crusta, briar, oratio.

Gate: tools/vexilla_fumus.sh VIII compiles and runs
`(1 + 2^-27)^2 - (1 + 2^-26)` with the table: 0 in two steps, 2^-54
fused. Plant: flag removed -> VIII red; restored. The same sum
through the interpreter and `-nativum`: officina lanceatores
"productum et summa" (green from birth; not planted).

Principle recorded with it: an optimisation that changes RESULTS
must be visible in the source. If a real workload misses the fused
instruction, write `fma(a, b, c)` by hand in the hot loop (wish
01M8SRTR in the ledger); clang still emits one instruction for it.

Trap met on the way: `source tools/vexilla.sh` from zsh (no
BASH_SOURCE) takes the PARENT of the working directory as the root
and writes `build/vexilla.sigillum` there. Source it under bash.

Fran's root CLAUDE.md lists the flags in short form; it does not
show this one (nor -std=c89, -O2). Not edited.

## 2026-12-01 (later) — the flags have TWO homes; now a gate holds them equal

The first commit attempt for the entry above was refused by gate
`radix`: the root suites built through fabrica failed on exactly the
three re-pinned suites. `aedilis.stml <vexilla>` is a second table of
the same flags (steps built by aedilis read it; the runners read
VEXILLA_C89), and only vexilla.sh had the new flag. Nothing compared
the two - the header above says "UNA sedes", which was true of the
scripts only.

Fix: the flag added to aedilis.stml; vexilla_fumus IX asserts the two
tables are identical in order (born red: 16 against 17). After it:
fabrica rebuilt (it refuses to run when aedilis.stml is newer than
itself), `bin/fabrica probare probationes_radicis` 501/501, all run
fresh.

Also met: redirecting fabrica's output to a file INSIDE the tree
makes its step check report "scripsit extra vestigium" and fail the
step. Keep such logs outside the tree.

Not covered: knotapel demos carry their own clang line (research
tree, own snapshots); untouched.

## 2026-12-28 - the flag lines that do not read the table (issue 00650)

The MSVC and Linux gcc scripts spell their flags out by hand. All of
them now carry the setting themselves: `/fp:precise` (8 lines, 7
scripts) or `-ffp-contract=off` (11 lines, 6 scripts under tools/linux). It was
true by compiler default before; now it is written down and gate X of
`vexilla_fumus.sh` reads it as text. The gate also refuses `/arch:`,
`/fp:fast`, `-march=`, `-mfma`, `-ffast-math`.

`cl` also takes flags from the environment variables `CL` and `_CL_`,
which no text check sees, so `tools/windows/ambitus.bat` (every MSVC
build passes through it) refuses them there.

Batch trap met on the way: `set CL 2>nul | findstr ...` never matches.
Inside a pipe cmd rebuilds the line and leaves a space after the name,
so it looks for a variable called "CL ". The first two versions of the
guard therefore let everything through; seen only because it was tried
with a forbidden flag.

Measured with the pinned hash of `probatio_stereometria` under MSVC
19.52: `/fp:fast` and `/fp:contract /arch:AVX2` change the bits,
`/fp:precise /arch:AVX2` does not. Numbers in issue 00650.

Left alone: vendored sqlite and BearSSL as built by CLANG (the
VENDOR_FLAGS lists) still have no setting; house code there does.
