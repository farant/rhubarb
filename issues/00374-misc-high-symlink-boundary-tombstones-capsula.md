<!-- issue 00374 | source: tabularium 01M56KS58194G9EDYE1DM37RGX | written 2026-12-15 -->
# Miscellaneous high-severity defects: filum_arborem_delere follows a symlink to a directory; multipart boundary independent of seed; tabula_dispersa tombstones grow capacity; capsula index overrun; numerus_romanus_exprimere invalid C

slug: misc-high-symlink-boundary-tombstones-capsula
tabularium id: 01M56KS58194G9EDYE1DM37RGX
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, filum, multipart, tabula_dispersa, capsula,
  numerus_romanus, alta
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[high] filum_arborem_delere [delete a file tree]: lstat('nexus/') with
a trailing slash resolves through the symlink, S_ISDIR is true, and it
descends into the target: it deletes aliena/testis.txt and then rmdirs
aliena itself (lib/filum.c:924). build/sonda/filum_arbor_nexus.c.

[high] multipart generare_boundary: the LCG multiplier 1776 = 2^4 *
111, so after 8 steps the state no longer depends on the seed - the
suffix [7:] is always 'aaaa...' (multipart.c:73); boundary collisions.
build/sonda/multipart_boundary_collis*.c.

[high] tabula_dispersa [hash table]: grows because of tombstones -
insert/delete cycles raise capacity while the count is 0 (256 ->
524288 after 2x10^5 cycles, ~21 MB live + arrays left in the arena;
tabula_dispersa.c:225).

[high] capsula_aperire_e_disco [open a capsule from disk]: pass 2
writes index[ctx->numerus] without a bound against pass 1's count; a
file added between the walks = one entry past the allocation (inside
the arena, so ASan is blind) (capsula.c:189-198, 266).
build/sonda/capsula_r1.c.

[high] numerus_romanus_exprimere [express a Roman numeral as C]: the
expression 'MMCXLVII * M * M + CDLXXXIII * M + DCXLIX' compiled as C
overflows signed int (2147483000 + 649) - the expression is not valid C
for numbers > ~2^31 (numerus_romanus.c:191).

## Notes
(none)

## Original (Latin)
titulus: varia altae gravitatis: filum_arborem_delere nexum ad directorium sequitur (delet alienum); multipart boundary semine independens; tabula_dispersa sepulcra capacitatem sine fine augent; capsula e disco index ultra; numerus_romanus_exprimere C invalidum

corpus: [high] filum_arborem_delere: lstat('nexus/') cum solido finali per nexum resolvit, S_ISDIR verum, in destinationem descendit: delet aliena/testis.txt deinde rmdir aliena ipsam (lib/filum.c:924). build/sonda/filum_arbor_nexus.c.
[high] multipart generare_boundary: LCG multiplicator 1776 = 2^4 * 111, post VIII passus status a semine non pendet - suffixum [7:] semper 'aaaa...' (multipart.c:73); collisiones boundary. build/sonda/multipart_boundary_collis*.c.
[high] tabula_dispersa: crescere per sepulcra - inserere/delere cycli capacitatem augent dum numerus 0 (256 -> 524288 post 2x10^5 cyclos, ~21 MB vivi + arrays relicti in arena; tabula_dispersa.c:225).
[high] capsula_aperire_e_disco: cursus II index[ctx->numerus] sine limite contra numerum cursus I scribit; plagula addita inter ambulationes = introitus unus ultra allocationem (intra arenam, ASan caecus) (capsula.c:189-198, 266). build/sonda/capsula_r1.c.
[high] numerus_romanus_exprimere: expressio 'MMCXLVII * M * M + CDLXXXIII * M + DCXLIX' ut C compilata signed int involvitur (2147483000 + 649) - expressio pro numeris > ~2^31 non est C valida (numerus_romanus.c:191).

## Audit (2026-12-15)
verdict: partly done
evidence: rhubarb dd41b2c2e. numerus_romanus: fixed -
  _terminum_appendere (lib/numerus_romanus.c:176-200) now computes the
  term in i64 and prefixes '(i64)' when it exceeds INT max. Still as
  described: multipart boundary still uses seed * MDCCLXXVI + I
  (lib/multipart.c:73); tabula_dispersa_inserere still grows (doubling
  capacity, lib/tabula_dispersa.c:208-239) when the tombstone factor
  is exceeded (373-381), rather than rehashing in place; capsula pass
  2 still writes index[ctx->numerus] with no bound against pass 1's
  count (lib/capsula.c:189-198). filum_arborem_delere POSIX branch
  still lstat()s the path as given with no trailing-slash strip
  (lib/filum.c:1218); the probe survives as
  probationes/fixa/sondae_auditus/filum_credo_drafts.c (D1), not in a
  running suite. Not re-run.
suggest: rewrite - drop the numerus_romanus item, keep the other four
