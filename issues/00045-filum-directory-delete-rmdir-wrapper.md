<!-- issue 00045 | source: tabularium 01KXVF6NSEZCAAX1NHPXE40CSJ | written 2026-12-15 -->
# Add filum_directorium_delere (an rmdir wrapper) to fix an asymmetry in the filum API

slug: filum-directory-delete-rmdir-wrapper
tabularium id: 01KXVF6NSEZCAAX1NHPXE40CSJ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-18   last event: 2026-07-18 (no later event)
tags: gesta, ergonomia

## Description
filum.h [the file library's header] has filum_directorium_creare
[create directory] + _si_necesse [if needed] + _existit [exists], but
NO filum_directorium_delere [delete directory] (rmdir). The asymmetry:
you can create a directory through the wrapper but not delete one.

Found while the entity projection (gesta-entitates) was being written:
reconciliation wants to clean up empty tag directories after a retag /
removal, but without an rmdir wrapper it leaves persistent empty
directories (a minor cosmetic defect, tolerated in v1 — see
project-specs/gesta-entitates-spec.md). The addition: ~4 lines in
filum.c mirroring filum_delere, + one test. Once done,
_entis_plagulas_omnes_delere + _directorium_purgare in tabularium.c
can remove the empty directories.

## Notes
(none)

## Original (Latin)
titulus: filum_directorium_delere (involucrum rmdir): asymmetria API filum

corpus: filum.h habet filum_directorium_creare + _si_necesse + _existit, sed NULLUM filum_directorium_delere (rmdir). Asymmetria: potes directorium creare per involucrum sed non delere. Detecta dum proiectio entitatum (gesta-entitates) scribitur: reconciliatio vult directoria tagorum vacua purgare post retag/remotionem, sed sine involucro rmdir relinquit directoria vacua persistentia (vitium cosmeticum minor, toleratum in v1 — vide project-specs/gesta-entitates-spec.md). Additio: ~4 lineae in filum.c speculantes filum_delere, + una probatio. Cum impletum, _entis_plagulas_omnes_delere + _directorium_purgare in tabularium.c possunt directoria vacua tollere.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: lib/filum.worklog.md 137-147: "filum_delere is remove(),
  not unlink() — so it already deletes empty directories ... I was
  about to add a redundant filum_directorium_delere". filum.h also now
  has filum_arborem_delere (rm -r) (include/filum.h 205-222). The
  consumer has not been changed: gesta/fontes/tabularium.c 4528-4529
  and 5089-5090 still say empty tag directories are not removed
  ("nulla machina domestica pro rmdir").
suggest: rewrite — "entity projection: remove empty tag directories
  with filum_delere (remove())" in _entis_plagulas_omnes_delere and
  _directorium_purgare; no new wrapper needed
