<!-- issue 00858 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# silva tools carry private copies of examen's judging recipe and the header/file loaders

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: silva/instrumenta, silva/instrumenta/principalia
platforms: all (maintenance hazard)
found by: inventory/out/D02.md (silva_iudicium, renominare, quaestio,
  haruspex Notes; silva_amalgama Notes; Unit summary items 2 and 3);
  D01.md (examen Notes)

## What is wrong

1. The judging recipe of examen (the one-file C89 semantic judge:
   build the per-file system lexicon, supply the repository's
   headers, seed the oracle, analyse) exists at least three times.
   silva_iudicium was extracted on purpose to end the "third twin",
   and its header says examen will migrate to it "on its own next
   touch"; examen.c still does not include silva_iudicium.h, and
   renominare.c carries its own copy, announced in its first lines
   as "Recipe examinis FIDELE". Only emendare and transformare use
   the shared module.
2. The helpers that prepare the repository's headers and read a file
   (`_capita_praeparare`, the skip list `CAPITA_PRAETERMITTENDA`, and
   `_plagulam_legere`) are defined privately (as `static`) in about
   fifteen programs under principalia/.
3. Related (design question, not necessarily a defect): two
   amalgamators coexist. silva_amalgama (silva, tessera, officina)
   renames by token, injects statics and checks for duplicates but
   writes no `#line`; silva_conflatio (briar, knotapel) renames with
   `#define s s_<stem>` per file and writes `#line` but has no
   duplicate check. Each lacks what the other has.

## Where

- `silva/instrumenta/silva_iudicium.h:3-7`
  ` * Examen.c praefationem suam nominat: "geminus tertius oneratorum`
  ` * examen tactu SUO proximo migrat.`
- `silva/instrumenta/principalia/examen.c` (no `#include
  "silva_iudicium.h"`; its own `_plagulam_legere` at :66,
  `CAPITA_PRAETERMITTENDA` at :105, `_capita_praeparare` at :170)
- `silva/instrumenta/principalia/renominare.c:4`
  ` * Recipe examinis FIDELE per plagulam: lexicon compositum (ISO +`
  and its own `_plagulam_legere` at :260
- `_capita_praeparare` defined in: censor.c:933, emitte.c:525,
  examen.c:170, haruspex.c:171, identitates.c:157, infidelis.c:122,
  origo.c:197, percursus.c:544, quaestio.c:250, selecta.c:386
- `_plagulam_legere` defined in: arbor.c:51, examen.c:66,
  generator.c:23, haruspex.c:62, identitates.c:48, impressor.c:31,
  lustrum.c:50, quaestio.c:270, renominare.c:260
- `CAPITA_PRAETERMITTENDA` in censor, emitte, examen, haruspex,
  identitates, infidelis, origo, percursus, quaestio, renominare,
  selecta (all under principalia/)
- Amalgamators: `silva/instrumenta/silva_amalgama.c` (no `#line`),
  `silva/instrumenta/silva_conflatio.h:1-15` (`'#line 1 "via"'`)

## Why it matters

A fix to how a file is judged (a new lexicon block, a header to skip,
a change in the oracle seed) must be made in each copy; a copy that is
missed judges differently from examen, so two tools can disagree on
the same file. The header skip list in eleven files is the likeliest
to drift. The comments say the house itself regards this as a named
gap.

## Suggested fix

Move examen and renominare onto silva_iudicium. Put
`_capita_praeparare`, `CAPITA_PRAETERMITTENDA` and `_plagulam_legere`
in one shared instrument unit (silva_iudicium or a small sibling) and
delete the private copies. Decide whether silva_amalgama and
silva_conflatio should converge, or record why both stay.

## How to verify

After the change, grep principalia/ for `^_capita_praeparare (`,
`^_plagulam_legere (` and `CAPITA_PRAETERMITTENDA[]`: each should be
gone; the examen, renominare and percursus test suites and the
amalgam byte-identity gate should pass unchanged.
