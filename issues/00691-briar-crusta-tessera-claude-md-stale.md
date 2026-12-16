<!-- issue 00691 | source: audit of 2026-12-15 | written 2026-12-15 -->
# briar, crusta and tessera CLAUDE.md give a stale spec version, gate count and dependency list

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: briar/CLAUDE.md, crusta/CLAUDE.md, tessera/CLAUDE.md
platforms: all (documentation)
found by: R04-briar-crusta-tessera.md F7

## What is wrong

Three unit guides state facts that are no longer true:

1. briar/CLAUDE.md gives the spec as "(v1.3)"; the spec's first line
   is "spec v1.11" (and the same CLAUDE.md elsewhere cites a v1.6
   section).
2. crusta/CLAUDE.md says "Gates (15 ..." and "gates 15", but
   crusta/probationes holds 20 `probatio_crusta_*.c` files, and the
   2026-12-14 commit 9f390c9fb reports "crusta XX/XX" (20 of 20). The
   five not counted include effectus, effectus_dialectus,
   effectus_idiomata, effectus_lintrum and facies.
3. tessera/CLAUDE.md says "deps = piscina, chorda, chorda_aedificator,
   utf8, credo". The generated vendor list vendors piscina,
   chorda_aedificator, utf8, postulata_posix, runae, runae_tabulae,
   series_terminalis, eventus, eventus_cauda, interpres_terminalis,
   rivus_terminalis, claves_physicae and stilus_terminalis, and not
   chorda.

## Where

- `briar/CLAUDE.md:11` "Spec: `project-specs/briar-spec.md` (v1.3);"
- `project-specs/briar-spec.md:1` "# briar — spec v1.11 ..."
- `crusta/CLAUDE.md:49` "- **Gates (15, `./crusta/compile_probationes.sh`, ..."
- `crusta/CLAUDE.md:117` "... gates 15 /"
- `tessera/CLAUDE.md:33` "frameworks; deps = piscina, chorda,
  chorda_aedificator, utf8, credo"
- `tessera/instrumenta/principalia/fontes_generata.h:11-23` the vendor
  list

## Why it matters

These guides are what an agent reads first; wrong counts make it think
gates are missing or extra, and a wrong dependency list misleads anyone
changing tessera's amalgam.

## Suggested fix

Update the three lines: "(v1.11)" in briar; "20" in both crusta places
(or drop the count and point at the script); tessera's deps from
fontes_generata.h.

## How to verify

`ls crusta/probationes/probatio_*.c | wc -l` equals the stated count;
`head -1 project-specs/briar-spec.md` matches briar/CLAUDE.md; the
tessera list matches fontes_generata.h.

## Further instances

### From J10 (inventory/out/D07.md, D09.md)

crusta (beyond the gate count above):

- `crusta/CLAUDE.md:116-117` "**Numbers:** fontes 19 files / 12,328
  lines (`crusta_arbor.c` 5,035, ..." At dd41b2c2e `crusta/fontes` holds
  25 `.c`/`.h` files, 22,585 lines; `crusta_arbor.c` is 5,094 lines;
  the largest file, `crusta_effectus.c` (8,839 lines), is not in the
  Numbers at all.
- `crusta/fontes/crusta_fontationes.worklog.md` is the worklog of a
  component retired in effectus T8 (its idiom test survives as
  `probatio_crusta_effectus_idiomata`); it still sits in `fontes/` as
  if live. Move it to an archive or say at its head that it is closed.

tessera (source comments rather than CLAUDE.md):

- `tessera/fontes/tessera_opus.h:95` `/* Pons REQUISITUS in Phase A
  (defalta posix = Phase B) */` Phase B is done and no default posix
  pons was added; the comment reads as a pending feature. Say that a
  pons is required, full stop (or add the default).
- `tessera/instrumenta/principalia/spectaculum.c:9` `(5 secundis...
  immo: intermittit et statim resumit)` an edit left in place in the
  header ("5 seconds... no: suspends and resumes at once"); state only
  the current behaviour of the i key.
