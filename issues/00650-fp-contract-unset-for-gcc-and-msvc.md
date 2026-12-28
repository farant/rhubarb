<!-- issue 00650 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The gcc and MSVC test builds do not forbid fused multiply-add by flag

status: closed (fixed 2026-12-28 on branch ginger-ale/corpora-fundamenta; see Resolution)
evidence level: reproduced (read on 2026-12-15 at dd41b2c2e; the effect of fusing run on 2026-12-28, see Resolution)
severity: medium
confidence: likely
area: tools/linux, tools/windows (test and build runners)
platforms: Linux (gcc runners), Windows (MSVC runner)
found by: X3-floats.md F2; also R11-lib-s-z.md F7

## What is wrong

The pinned float digests in the tests (tibia, dithering, auris,
glyphae_ductae) only agree across systems because the compiler is
told not to fuse `a*b + c` into one fused multiply-add instruction,
which rounds once instead of twice. On clang the house says so
explicitly with `-ffp-contract=off` in its shared flag table
(`VEXILLA_C89` in tools/vexilla.sh), and gate VIII of
tools/vexilla_fumus.sh tests it by arithmetic.

The gcc runners on Linux and the MSVC runner on Windows do not use
that table. Each spells out its own flags by hand and leaves the
setting out. They are safe today only by the compilers' defaults:
gcc does not fuse in a strict ISO `-std=c89` mode, and MSVC x64
targets SSE2 and emits no FMA instruction unless `/arch:AVX2` (or
higher) is given. Both facts come from the compilers' documentation,
not from a run.

So the house rule "fused steps forbidden by setting" holds by
accident on two of the three systems. Anyone who later adds
`-march=native`, `-ffast-math`, `/arch:AVX2` or `/fp:fast` for speed
brings fusing back silently, and the digests go red (or, worse, get
re-pinned on one system).

## Where

- `tools/windows/probationes.sh:109`
  `VEXILLA_COMMUNIA="/nologo /W3 /we4013 /O2 /D_CRT_SECURE_NO_WARNINGS $RADICES"`
  (no `/fp:` and no `/arch:`)
- `tools/linux/probatio.sh:45` and `tools/linux/aedificare.sh:50`
  `echo "FLAGS=\"-std=c89 -pedantic -Wall ... -Wno-type-limits -O2 $RADICES\""`
  (no `-ffp-contract=off`)
- `tools/linux/percursus.sh:19`
  `FLAGS="-std=c89 -O2 -pedantic -Wall ... -Ihtml/fontes"`
  (no `-ffp-contract=off`)
- For comparison, `tools/vexilla.sh:50` `"-ffp-contract=off"` in the
  clang table.

## Why it matters

The cross-system agreement of every pinned float digest rests on
this setting (porta_windows.worklog.md:979-984 names fused
multiply-add on arm64 as the cause of the earlier reds). A setting
that holds only by default is invisible: it cannot be searched for,
and the gate that checks it (vexilla_fumus VIII) checks the clang
table only.

## Suggested fix

- Add `/fp:precise` to `VEXILLA_COMMUNIA` in
  tools/windows/probationes.sh, with a comment that `/arch:AVX2` and
  `/fp:fast` must not be added.
- Add `-ffp-contract=off` to the three hand-written gcc flag lines,
  or better, derive them from `VEXILLA_C89` minus the clang-only
  `-fbracket-depth=512`, so there is one table.
- Extend vexilla_fumus.sh to check that every runner's flag line
  carries the setting.

## How to verify

- `grep -n 'ffp-contract\|/fp:' tools/linux/*.sh tools/windows/*.sh`
  finds the setting in each runner.
- Build vexilla_fumus's arithmetic probe ((1 + 2^-27)^2 - (1 + 2^-26),
  which is nonzero only when fused) under each runner's flags, with
  `-march=native` or `/arch:AVX2` added, and confirm it still gives
  the unfused result.

## Resolution

2026-12-28, branch `ginger-ale/corpora-fundamenta`.

- `/fp:precise` on every MSVC flag line: `tools/windows/probationes.sh`
  (house and vendored), `instrumentum_struere.sh`, `aedilis_struere.sh`,
  `silva_instrumentum.sh`, `officina/windows_struere.sh`,
  `officina/scripta_paria.sh`, `porta_windows.sh`.
- `-ffp-contract=off` on every gcc line under `tools/linux`:
  `probatio.sh`, `aedificare.sh`, `percursus.sh`, `fiducia_vivum.sh`,
  `horreum_vivum.sh`, `fumus_tabulariumd.sh` (house and vendored).
- `tools/windows/ambitus.bat` refuses `/arch:`, `/fp:fast` and
  `/fp:contract` arriving through the variables `CL` and `_CL_`.
- `tools/vexilla_fumus.sh` X reads all those lines and refuses flags
  that allow fusing in any script.
- Run, not only read: section "bita" of `probatio_stereometria` pins a
  hash. gcc 13 with `-mfma -ffp-contract=fast` misses it
  (`0x50B8F2AC` against `0x8BD8BA38`); with `-mfma -ffp-contract=off`
  it meets it. Under MSVC 19.52 the hash
  is met with no `/fp` flag, with `/fp:precise`, and with `/fp:precise
  /arch:AVX2`; it is missed with `/fp:fast` (`0xD80A05C1`), `/fp:fast
  /arch:AVX2` (`0x37CAF05D`) and `/fp:contract /arch:AVX2`
  (`0x7E6822C2`). So `/arch:AVX2` alone is harmless today; it is
  refused because it is what lets the other two fuse.

Not changed: the lines were not derived from `VEXILLA_C89`; type-check
runs that generate no code (`officina/auspex_*.sh`); the vendored
sources as clang builds them.

## Further instances

### From J02 (inventory/out/L06.md, dithering_exemplaria_velox, Notes)

- The fast pattern ditherer's pinned digests have already moved twice
  with the contraction setting:
  `lib/dithering_exemplaria_velox.worklog.md:430` "## 2026-12-01 -
  three digests re-pinned (officina M5b II.3)" (`-ffp-contract=off`
  entered tools/vexilla.sh) and `:440` "## 2026-12-12 —
  LARVA_DIGESTUM re-fixed after merge into quinta". The digests live in
  `probationes/probatio_dithering_exemplaria_velox.c` (see
  exact-compared-output-depends-on-system-libm for the libm side). A
  gcc or MSVC run without the setting is expected to miss them.
