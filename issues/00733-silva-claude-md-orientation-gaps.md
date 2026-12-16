<!-- issue 00733 | source: audit of 2026-12-15 | written 2026-12-15 -->
# silva/CLAUDE.md misplaces history, omits two generators, misplaces a path and undersells silva_arbor.c

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: silva/CLAUDE.md
platforms: all (documentation)
found by: R01-silva.md F7, F8, F9, F10 (four small faults in one
  file, filed together)

## What is wrong

Four small faults in silva's orientation file, each of which sends a
new reader slightly wrong:

1. History inside the tool list (F7). The "read bench" list of tools
   starts at line 151 (censor, emitte, origo), is broken at line 155
   by an 11-line "HISTORIA (cursor vetus, usque ad 2026-10-13)"
   paragraph about the retired parallel test runner plus an "NB"
   about the parse tables, and resumes at line 170 with computus.sh.
   It is labelled as history, so not false, but a reader scanning
   the tool list meets retired-runner detail mid-list.
2. Two generators not named (F8). The Build/test paragraph names
   `generare.sh` (parse tables) and `amalgamare.sh` (amalgam) as the
   regeneration steps. Two more committed fontes files are generated:
   `silva_lexicon_c89.c` (the C89 lexical descriptor, from
   silva_token.h and the orthography table in silva_arbor.c) and
   `silva_latina_datum.c` (latina.h as data). The build file
   (silva/aedificatio.stml:39-51, :127-137) does declare both as
   generator actions with their inputs, so `bin/fabrica` should
   regenerate them; the orientation file just does not tell a person
   editing silva_token.h, silva_arbor.c's table or latina.h that
   generated files follow. (Whether every gate catches a stale copy
   was not checked.)
3. A path given without its directory (F9). `fontes_politica.sh` is
   named bare; it lives at silva/instrumenta/principalia/, not at
   silva/ where the neighbouring scripts are.
4. "Facade" undersells silva_arbor.c (F10). Lines 20-23 say the
   substrate modules' silva_<m>.{h,c} "sunt FACIES (typedef/macra) +
   uncus C89" ("are facades (typedefs/macros) plus a C89 hook"),
   listing arbor among them. silva_token.c (706 lines) and
   silva_nodus.c (646) fit that; silva_arbor.c is 3,836 lines, the
   vocabulary of the 'arbor' STML dialect, and holds the orthography
   table it calls "FONS VERITATIS SECUNDUS" ("second source of
   truth"), from which silva_lexicon_c89.c is generated. A reader
   told it is a facade would not expect it to feed a generator.

## Where

- `silva/CLAUDE.md:154-155` `./silva/origo.sh <file> <linea>[:<col>] (expansion story),` /
  `HISTORIA (cursor vetus, usque ad 2026-10-13): suita probationes`
- `silva/CLAUDE.md:170` `./silva/computus.sh <fons.c> [-nudum] [-machina] [-iter N] (imago`
- `silva/fontes/silva_lexicon_c89.c:3-5` `GENERATUM per silva/instrumenta/lexicon_c89_generare.sh.` /
  `NOLI MANU EMENDARE - fontes sunt silva_token.h (enumeratio) et` /
  `silva_arbor.c (ORTHOGRAPHIAE).`
- `silva/fontes/silva_latina_datum.c:1` `/* silva_latina_datum.c - GENERATUM ex include/latina.h - NE MANU MUTES */`
- `silva/CLAUDE.md:143` `lists aedilis-derived (fontes_generata.h; policy = fontes_politica.sh`
  (file is at `silva/instrumenta/principalia/fontes_politica.sh`;
  `silva/fontes_politica.sh` does not exist)
- `silva/CLAUDE.md:21-22` `` annotationum nucleus) MATERIAE est: `silva/fontes/silva_<m>.{h,c}` `` /
  `sunt FACIES (typedef/macra) + uncus C89.`
- `silva/fontes/silva_arbor.c:19` ` * Tabula orthographiae - FONS VERITATIS SECUNDUS`

## Why it matters

silva/CLAUDE.md is loaded automatically for every session that
touches silva and is meant to be the canonical orientation. Each
fault costs a reader a detour or a wrong assumption; (2) and (4)
together could lead someone to edit silva_arbor.c's table without
expecting a committed generated file to change.

## Suggested fix

1. Move the HISTORIA paragraph and the NB below the tool list (or to
   the phase-log, leaving a one-line pointer).
2. Add one line to Build/test: "silva_lexicon_c89.{h,c} come from
   silva/instrumenta/lexicon_c89_generare.sh (sources silva_token.h,
   silva_arbor.c ORTHOGRAPHIAE); silva_latina_datum.{h,c} from
   silva/latina_datum_generare.sh (source include/latina.h); both are
   fabrica actions."
3. Write `instrumenta/principalia/fontes_politica.sh`.
4. Say "facade + C89 hook; silva_arbor.c also holds the C89
   vocabulary (orthography table, a generator source)".

## How to verify

Read the revised file: every path it names resolves from the repo
root or from silva/ as written, the tool list is unbroken, and the
generated fontes files each have their generator named.
