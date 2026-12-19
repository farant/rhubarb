<!-- issue 00735 | source: audit of 2026-12-15 | written 2026-12-15 -->
# silva/CLAUDE.md states three accidents as conventions and ten choices without their reasons

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: silva/CLAUDE.md
platforms: all (documentation)
found by: R01-silva.md "silva/CLAUDE.md sorted" (ACCIDENT 1 and the
  "Not stated" CHOICE list), plus five further choices picked out by
  I-R01 on a second reading (marked below)

## What is wrong

R01 cut silva/CLAUDE.md into 83 statements and sorted the 75 that are
rules into three kinds: NATURE (a newcomer could reason to it), CHOICE
(a decision that could have gone another way) and ACCIDENT (something
kept because of history or a gap). The file says why for most of its
choices and labels most of its accidents. Thirteen statements do not:

- three accidents are presented as plain conventions, with nothing
  saying they are accidents to be lived with rather than designs to
  copy;
- ten choices are given with no reason anywhere in the file.

The CULTURA section itself says compaction summaries "preserve RULES
but lose the WHY" and that "the why is what shapes structs correctly".
A rule with no reason is the kind a later session will either follow
blindly or smooth away.

## Where

Accidents not labelled as such:

1. `silva/CLAUDE.md:204` `complexities (i32 is UNSIGNED — s32/s64 for anything signed; never`
   - The name `i32` reads as "signed 32-bit integer" in most C code;
     in latina.h it is unsigned (`include/latina.h:4073`
     `nomen insignatus integer       i32;`, i.e. `typedef unsigned int i32;`).
     A trap kept for history, stated as a convention.
2. `silva/CLAUDE.md:84-85` `` `./silva/origo.sh `` / `` lib/piscina.c 239:5` ('if' <- si). ``
   - A fallback pinned to a line number of a live file; it has
     already drifted (see `silva-claude-md-stale-piscina-example`).
3. `silva/CLAUDE.md:107-109` `Symptom table (dolor → mandatum) in MEMORY.md; censor runs itself` /
   `(amalgamare porta 6 + post-edit hook); interpretare is` / `officina-side.`
   - Points at MEMORY.md, which is not in the repository (per the
     root CLAUDE.md it is the separate shared memory clone), so the
     table lives outside silva by circumstance, not design; and
     "interpretare is officina-side" records where a tool happened to
     land.

Choices with no reason in the file (1-5 named by R01):

1. `silva/CLAUDE.md:132` `` bin/aedilis). `ARBOR_DEFIGERE=<path>` must point OUTSIDE the tree. ``
   - Why outside? (Presumably so the dump does not enter the tree's
     hashes or the corpus walk; not said.)
2. `silva/CLAUDE.md:59-60` `superset, future STML syntax) sits above; silva stays speculum-unaware but is` /
   `its parsing substrate.`
3. `silva/CLAUDE.md:148` `Hand surface = policy file + rename tables + silva.h, nothing else.`
4. `silva/CLAUDE.md:209-210` `chorda not` / `null-terminated;`
   (the house string type carries a length and no terminating zero;
   the reason, e.g. cheap slicing, is not given)
5. `silva/CLAUDE.md:42` `Divergentia intenta = NOMINATA in dispares, numquam numerata.`
   ("intended divergence is NAMED in the mismatch list, never
   counted")

Choices with no reason in the file (6-10 picked by I-R01; a
judgment, check before acting):

6. `silva/CLAUDE.md:31` `` `instrumenta/principalia/amalgamator.c`). **silva.h MANU scriptum:** ``
   and `:141-142` `catch a stale amalgam (silva.h is hand-written; new public API =` /
   `extend it).` - why the public header is hand-written while
   everything around it is generated is not said, and this choice is
   what makes the labelled accident at lines 34-38 (run
   `amalgama_caput.sh … -comparare` after each silva.h edit) necessary.
7. `silva/CLAUDE.md:149-150` `Dev-time mains live in instrumenta/principalia/ (outside the test` /
   `link glob).` - the mechanism is given, not why the programs must
   stay out of test links.
8. `silva/CLAUDE.md:209` `renamed a struct FIELD in modular TUs — tessera Phase C); use titulus/tabularium; chorda not`
   - "use titulus/tabularium" names no word it replaces and no reason.
     (This line is also 94 columns wide, unlike its ~70-column neighbours.)
9. `silva/CLAUDE.md:288-290` `- **Complete first, optimize after — but measure from day one.** No` /
   `performance budgets in 1.0, but the harness records parse time + peak`
   - why no budgets before 1.0 is left to the slogan.
10. `silva/CLAUDE.md:262-264` `unity-build / translation-unit composition ambitions. API offers BOTH tree` /
    `mode and streaming/callback mode. Contexts are long-lived and reusable` /
    `(two-arena memory: per-parse scratch + caller-owned results).`
    - two design commitments with no use case named for either.

## Why it matters

The file exists to stop "vision drift across compaction sessions".
Unlabelled accidents get copied as if they were design (or "fixed"
in a way that breaks working code), and reasonless choices are the
first to be smoothed over, which is the failure mode the file's
VISIO section warns about.

## Suggested fix

For each accident, add a few words saying it is kept for history and
what to do instead of copying it (for i32: "unsigned despite the
name; kept because changing it would touch every file"). For each
choice, add the reason in a clause, or a pointer to the phase-log
entry or spec section that holds it. Move the MEMORY.md symptom table
into the repository or say why it lives outside.

## How to verify

Re-sort the file as R01 did: every CHOICE has its reason beside it or
a pointer to one, and every ACCIDENT is labelled.
