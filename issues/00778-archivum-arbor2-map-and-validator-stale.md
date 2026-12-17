<!-- issue 00778 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# archivum's ARBOR2_MAP.txt gives counts from January, and validate_glr_counts.sh checks a table layout that no longer exists and so passes vacuously

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: archivum/ (ARBOR2_MAP.txt, scripts/validate_glr_counts.sh, lib/arbor2_glr_tabula.c)
platforms: all
found by: inventory/out/D05.md, sections "arbor2_glr" (Notes) and "archive scaffolding and fixtures" (Notes); Five most notable, item 4

## What is wrong
Three leftovers in the arbor2 archive (arbor2 = the hand-written GLR
C89 parser, archived 2026-10-19) describe the code as it was in
January, not as it was frozen:

1. `ARBOR2_MAP.txt` (headed "Last updated: 2026-01-20") says 346
   productions and 952 LR states, ~38,773 lines and ~1,900 tests. The
   archived table has 1,487 states (`STATUS_N_ACTIONES[]` arrays) and
   548 productions (`REGULAE[]` runs P0 to P547).
2. `scripts/validate_glr_counts.sh` checks that `STATE_*_COUNT`
   macros match entry counts in one `ACTIONES[]` array. The archived
   table has no `STATE_*_COUNT` macro and no single `ACTIONES[]` array
   (it is array-of-arrays). Reading the script: with no macros found,
   `max_state` is empty, the loop runs over nothing, and it prints
   "States checked: 1 / Mismatches: 0 / All state counts valid." and
   exits 0. (Inferred from the script text; not run.)
3. `lib/arbor2_glr_tabula.c` opens by suppressing two clang warnings
   "until Phase 3 (array-of-arrays) is complete"; the file is already
   in array-of-arrays form.

## Where
- `archivum/ARBOR2_MAP.txt:3` "Last updated: 2026-01-20"; `:8`
  "Total: ~38,773 LOC across 7 modules, ~1,900 tests"; `:235-236`
  "346 productions (P0-P345)" / "952 LR states (0-951)"; `:291-292`
- `archivum/scripts/validate_glr_counts.sh:4` "# Validates that
  STATE_*_COUNT macros match actual entry counts in arbor2_glr_tabula.c";
  `:24` greps `#define STATE_[0-9]+_COUNT`; `:29` extracts
  `ACTIONES\[\]`; `:57` `max_state=$(tail -1 "$MACRO_FILE" | cut -d' ' -f1)`
- `archivum/lib/arbor2_glr_tabula.c:3-4` "/* Temporarily suppress
  warnings during refactor. * TODO: Remove these pragmas once Phase 3
  (array-of-arrays) is complete. */"
- check: `grep -c 'STATE_.*_COUNT' archivum/lib/arbor2_glr_tabula.c` = 0;
  `grep -c 'STATUS_[0-9]*_ACTIONES\[\]' archivum/lib/arbor2_glr_tabula.c` = 1487

## Why it matters
archivum/CLAUDE.md says the archive is not to be edited, which is
right, but these three files are what a restorer reads first: the map
understates the grammar by a third, and the validator would report
success while checking nothing.

## Suggested fix
Leave the frozen files as they are (archivum/CLAUDE.md: "Do not
edit"). Add to archivum/CLAUDE.md, beside "Known defects", a short
"Stale at archiving" list: ARBOR2_MAP.txt counts (give the real ones),
validate_glr_counts.sh checking a retired layout and passing
vacuously, and the leftover pragmas. If the archive is ever restored,
the validator should fail when it finds no macros.

## How to verify
archivum/CLAUDE.md names all three. Optionally, from `archivum/`, run
`bash scripts/validate_glr_counts.sh` and see "All state counts valid."
with nothing checked.
