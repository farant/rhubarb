<!-- issue 00327 | source: tabularium 01M4XR3N76BTWYCT96G84AV0N8 | written 2026-12-15 -->
# colloquium under FABRICA_LECTIONES: interpreted lectiones_notare stops (unsizable expression, and no open/write/close bridges)

slug: colloquium-lectiones-interpreter-stops
tabularium id: 01M4XR3N76BTWYCT96G84AV0N8
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-14   last event: 2026-10-23
tags: colloquium, officina, machinula, lectiones, lacuna
within: (none)
anchored to: officina/fontes/officina_demissio.c, lib/lectiones.c,
  officina/fontes/officina_machinula.c

## Description
Found 2026-10-14 (spec canalis-lectionum [read-channel spec] T1,
quinta [the fifth worktree]). The session script reads through a
thread; the thread (interpreted) calls lib/lectiones.c. Without
FABRICA_LECTIONES [the env var that turns on read logging]: only
getenv (bridge _aed_getenv added) - fine. WITH FABRICA_LECTIONES:
lectiones_notare [note the reads] runs further: the machinula's [the
little interpreter machine's] open/write/close are missing (the
bridges were written, then removed - no test would exercise them), and
the demissio [lowering pass] cannot estimate
magnitudo(_via_aperta) (static character _via_aperta[IV * MXXIV] [a
static 4 x 1024 char buffer], lib/lectiones.c:69) -> 'magnitudo
inaestimabilis' [size cannot be estimated] (officina_demissio.c case
MAGNITUDO_EXPRESSIONIS, _mensura_typi -> silva_c89_formam_computare).

Cause not yet separated: the macro dimension expression, or the
reference to a static. Reproduction: probatio_officina_sessio D2 +
setenv FABRICA_LECTIONES before sessio_functionem_currere(main) -> the
log should contain the line 'L\tofficina/build/salutatio_scripti.txt'.
Fran 2026-10-14: colloquium is an initial spike, not yet in use - not
now; on returning to colloquium. It bears on '#!' colloquium scripts as
fabrica tools.

## Notes
- 2026-10-23: (English in the original) Second symptom, 2026-10-23
  (A.2a reads audit): the officina gate is red under FABRICA_LECTIONES
  (14/15). probatio_officina_sessio 'scriptum #! (D2)' fails at :863,
  where sessio_functionem_currere returns FALSUM [false]. This blocks
  running officina as a traced fabrica composite (option B of
  decretum [decision] …DC4A8Z). Repro:
  `FABRICA_LECTIONES=/tmp/x ./officina/compile_probationes.sh`.

## Original (Latin)
titulus: colloquium sub FABRICA_LECTIONES: lectiones_notare interpretata sistit (magnitudo inaestimabilis + open/write/close sine pontibus)

corpus: Inventum 2026-10-14 (spec canalis-lectionum T1, quinta). Scriptum sessionis per filum legit; filum (interpretatum) vocat lib/lectiones.c. Sine FABRICA_LECTIONES: getenv solum (pons _aed_getenv additus) - sanum. CUM FABRICA_LECTIONES: lectiones_notare ulterius currit: open/write/close machinulae desunt (pontes scripti deinde remoti - nulla probatio eos exerceret), et magnitudo(_via_aperta) (static character _via_aperta[IV * MXXIV], lib/lectiones.c:69) demissio aestimare nequit -> 'magnitudo inaestimabilis' (officina_demissio.c casus MAGNITUDO_EXPRESSIONIS, _mensura_typi -> silva_c89_formam_computare). Causa nondum discreta: dimensio expressio macrorum an referentia staticae. Reproductio: probatio_officina_sessio D2 + setenv FABRICA_LECTIONES ante sessio_functionem_currere(main) -> liber lineam 'L\tofficina/build/salutatio_scripti.txt' continere debet. Franus 2026-10-14: colloquium spica initialis, nondum adhibitum - non nunc; ad colloquium reditu. Pertinet ad scripta '#!' colloquium ut instrumenta fabricae.

## Audit (2026-12-15)
verdict: already done (by the code and worklogs; not run)
evidence: both named causes are fixed. (1) sizeof:
  officina/fontes/officina_demissio.worklog.md '2026-11-16 - "magnitudo
  inaestimabilis" was silva's, not ours (M5b I.6)' and 'M5b I.6b' -
  fixed in silva's constant evaluator, with fixture fixa/magnitudines.c.
  (2) bridges: officina/fontes/officina_machinula.c:4147-4150 now has
  `{ "open", _aed_open }`, close and write (commit 3291a8493, 2026-12-01,
  'functiones hospitis I - descriptores et processus'). The static
  buffer is now at lib/lectiones.c:35, not :69. The repro
  (`FABRICA_LECTIONES=/tmp/x ./officina/compile_probationes.sh`) was not
  run.
suggest: close after running the repro once
