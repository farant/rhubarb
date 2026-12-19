<!-- issue 00856 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Stale header and usage comments across silva modules and tools

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: silva/amalgama, silva/fontes, silva/instrumenta
platforms: all (documentation only)
found by: inventory/out/D01.md (amalgama, silva_token, silva_nodus
  Notes; Unit summary item 3); D02.md (silva_generare, silva_formator,
  silva_lexicon, identitates, renominare Notes; Unit summary item 1);
  D03.md (instrument tests Notes)

One issue for the silva library: several of its Latin header
comments and usage blocks describe an earlier state of the code. silva
has no page in docs/bibliothecae, so these comments are its only
reference; a reader (or a session) who trusts them is misled. The
separate issues `silva-claude-md-*` cover silva/CLAUDE.md; this one
covers the source files.

## What is wrong

1. silva.h, the hand-written public header of the amalgam, still says
   its API is the "M1 walking skeleton" with skeleton grammar tables,
   and that deeper surfaces "arrive with the C89 grammar (M2)". M2
   has long arrived: the same header carries M2a..M2d surfaces.
2. silva_formator.h says only the first tranche of rules exists (R5,
   R6, R12, R14, R16) and that structural rules "come in tranche
   two". The body implements R1 to R17 and the tests cover the
   structural ones.
3. silva_generare.h's usage block shows the canonical LR(1) path
   (`silva_gen_collectio_construere`); the generator actually takes
   the LALR path (`silva_gen_collectio_lalr_construere`), and the
   LR(1) builder has no caller (see
   `silva-unused-lr1-builder-and-dormant-lustrum`).
4. identitates.c's usage block (and its own short usage message) give
   `--renovare <exitus.tsv> <fons...>` with one TSV; main requires
   two (`<index.tsv> <citationes.tsv> <fons...>`). The `--exspecta`
   mode is missing from both.
5. renominare.c's usage block omits the `-membrum <typus>` mode
   (rename a struct member) that the file implements.
6. silva_token.h still speaks of the C89 fields as things that "will
   migrate (migrabunt) in T7b"; T7b was done on 2026-09-25 and the
   same header says so twenty lines earlier.
7. silva_nodus.h says the silva alias names "can be deleted at the
   seal (T13) or the purge (step VI)"; the inventory reports T13 as
   done, so the note no longer says whether the aliases are meant to
   stay.
8. silva_lexicon.h says percursus and legatus "migrate on their next
   touch"; percursus (and renominare, and officina's legatus and
   praeparator) now include it, so the sentence is out of date.

## Where

- `silva/amalgama/silva.h:16-19`
  ` * API surface (M1, walking skeleton): parse pipeline (praeprocessor`
  ` * ... surfaces arrive with the C89 grammar (M2).`
- `silva/instrumenta/silva_formator.h:4-7`
  ` * divergentiae se nominant). Tranche prima = regulae fluminis`
  ` * (arbore egentes) in tranche secunda veniunt.`
  (against `silva/instrumenta/silva_formator.c` lines 201, 267, 413,
  665, 912, 919, 2393: R14, R16, R13, R15, R17, R11 implemented)
- `silva/instrumenta/silva_generare.h:3-11`
  ` * construit collectio canonica LR(1).`
  ` *   SilvaGenCollectio* c = silva_gen_collectio_construere(g);`
  (against `silva/instrumenta/principalia/generator.c:144`
  `collectio = silva_gen_collectio_lalr_construere(grammatica);`)
- `silva/instrumenta/principalia/identitates.c:6`
  ` *   identitates --renovare <exitus.tsv> <fons...>`
  and `:1126` `"usus: identitates --renovare <ex.tsv>"`, against
  `:1155-1156` `"identitates: --renovare <index.tsv>"`
  `" <citationes.tsv> <fons...>\n"` and `:1162`
  `si (argc == III && strcmp(argv[I], "--exspecta") == ZEPHYRUM)`
- `silva/instrumenta/principalia/renominare.c:20-22`
  ` * Usus:   renominare <vetus> <novum> [-scribere] [-machina] [-v]`
  (no `-membrum`), against `:70`
  `/* modus membri (-membrum <typus>): vetus = titulus membri; typus`
- `silva/fontes/silva_token.h:368`
  ` * scissurae in caudam C89 migrabunt (T7b), initium_lineae in`
  (against `:254` ` * Repraesentatio ab phasi V (T7b, 2026-09-25)`)
- `silva/fontes/silva_nodus.h:9-10`
  ` * intactae transeant; ea deleri possunt cum sigillo (T13) aut`
  ` * purgatione (gradus VI).`
- `silva/instrumenta/silva_lexicon.h:5-7`
  ` * computatur. Consumptores: examen (primus); percursus et legatus`
  ` * (per praeparatorem) migrant tactu suo - "geminus tertius`

## Why it matters

silva is the largest system in the repository (about 75,000 lines of
fontes plus a 126,000-line amalgam) and has no doc page; its headers
are the documentation. Wrong usage lines send people to invocations
that fail (identitates `--renovare`), hide working modes (`-membrum`,
`--exspecta`), and the silva.h comment tells an amalgam consumer the
API is a skeleton.

## Suggested fix

Rewrite each comment to the present state: drop or date the milestone
language in silva.h; list R1-R17 in silva_formator.h (or point to
project-specs/formator-regulae.md); show the LALR call sequence in
silva_generare.h; correct the identitates and renominare usage blocks
and identitates' short usage message; put T7b's migration in the past
tense; say in silva_nodus.h whether the aliases are permanent; update
silva_lexicon.h's consumer list.

## How to verify

Read each header against its body: run `identitates`, `renominare`
with no arguments and compare the printed usage with the modes main
accepts; grep silva_formator.c for each R-number named.
