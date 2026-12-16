<!-- issue 00691 | source: audit of 2026-12-15 | written 2026-12-15 -->
# briar, crusta and tessera CLAUDE.md give a stale spec version, gate count and dependency list

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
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
