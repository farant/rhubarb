# captare.sh — worklog

## 2026-07-24 — captare was linking with ZERO objects, and exiting 0

Chased from the other end: cursor's stdout column reported 4 DIFFERUNT.
All four turned out to be stale goldens rather than machinula divergence
— but the re-pin then only fixed one of them, which is what exposed the
real bug.

**The bug.** `extract_sources` scraped its object list out of another
file by format:

```sh
sed -n "/^declare -a $1=(/,/^)/p" compile_tests.sh
```

`7e1d1de` (*aedilis via media: suite fontes derivati*) moved
`SOURCE_FILES` into the generated `compile_tests_fontes_generata.sh`;
`compile_tests.sh` now sources it at line 34. The scrape has returned
zero lines ever since. `OBJS` was empty and every native link was
attempted with no objects at all.

**Why it stayed invisible for three days.** Three independent covers:

1. The `obiectum deest` guard was *inside* the for-loop. Zero sources →
   zero iterations → the guard never ran. A validity check that lives
   inside the loop it is meant to validate cannot fire on the empty case.
2. `build/captare_bin/` caches binaries, and the relink condition only
   compared the **test source** against the binary, never the objects. So
   67 suites reported `FIXA` from binaries that were never relinked —
   goldens pinned from arbitrarily old binaries and recorded as native
   truth. This is the dangerous one: it produces confident wrong data
   rather than an error.
3. Exit was unconditionally 0, including the run with 19 broken links.

**The repair** (four parts, all in captare.sh):

- Source the generated file instead of scraping it, + a gate refusing an
  empty/absent `SOURCE_FILES`.
- Restore link inputs that had drifted from `compile_tests.sh:321` —
  `-framework WebKit` and `build/sqlite3.o` (scrinium calls sqlite).
- Recompute `NOVISSIMUM_OBIECTUM` once and relink when any object is
  newer than the cached binary.
- Final gate: `nexus fracti` or `fractae` → exit 1. Plus five named
  exclusions (speculum/vitrea suites needing generated capsules captare
  doesn't build; none pass under machinula, none had goldens) so the gate
  *can* be green. **A gate that cannot reach green gets ignored — that is
  precisely how this rotted.**

**Result.** `81 fixae | 7 nondet | 0 fractae | 0 nexus fracti | 5
exclusae`, exit 0. Cursor's column went `64/4/4` → `72/0/0` with the
TABULA line byte-identical (79 praeteritae, 0 ruinae / 93), i.e. the
goldens moved and the interpreter results did not.

**The transferable lesson.** A tool that scrapes another file's *format*
has a silent coupling to that file's shape. When the other file became
generated, the scrape returned empty and the tool reported success.
Scraping without a gate is programmed rot. Where we can source, source;
where we must scrape, a gate must catch the empty result.

Root-cause detail + the three staleness flavors found on the way in:
tabularium nota `01KYADAP`.

## 2026-11-16 — `-fixa`, and the main link line is stale

`./officina/captare.sh -fixa` pins the cursor fixtures
(`FIXTURAE_CURSORIS`), golden beside the source. A non-zero native
exit is allowed there (a fixture may fail on purpose); a
nondeterministic one or a broken link is exit 1. It links through
`build/probationes/libradix.a` + IOKit, as compile_tests.sh does,
and checks only that the archive exists, not that it is fresh.

Found while writing it: the MAIN loop's link line (`$OBJS` + Cocoa /
Security / WebKit) no longer links - undefined IOKit symbols
(energia_macos.o) and bearssl symbols (tls13_recordum.o; the vendor
list here has only sqlite3). Not fixed here; it must be before the
goldens are re-pinned (M5b I.8, noted on its ledger entry).

## 2026-11-30 — M5b I.8: output to build/, link through the archive, -transitus

- The main loop still linked every `build/*.o` by name; since
  2026-11-02 the root tests link through
  `build/probationes/libradix.a`. Both paths now share `_nectere`
  (archive form, IOKit included). The vendor object list and the
  generated source list are no longer read.
- A stale archive is refused by name (any `lib/` or `include/` file
  newer than it): a native run of old code would make the comparison
  lie.
- Output moved from `probationes/fixa/stdout_nativa/` (committed) to
  `officina/build/nativa/` (not committed). The old capture is removed
  before each suite is tried, so a suite that no longer links or
  passes shows as `sine nativa`, never compared against old output.
- `-transitus <via>`: listed suites only, one run each, exit 0 even
  when a suite has no native output (the cursor names it REGRESSA).
- Full run 2026-11-24: 456 captured of 476. The 20 without: five
  generated-capsule exclusions, entitas and multipart
  (nondeterministic), and 13 whose summary line was lost with the
  scratch folder (argon2id, communio, conspectus,
  exemplar_applicatio, gabc_pictura, horreum, horreum_cliens,
  horreum_probatio, horreum_vocatio, indagatio, pictor_bibliotheca,
  pictor_documentum, vitrea_servus) - nondeterministic or failing
  natively, not yet told apart.
