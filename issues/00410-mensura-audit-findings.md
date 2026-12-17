<!-- issue 00410 | source: tabularium 01M5AJN9K8JA2KWJMBXJVEWTPQ | written 2026-12-15 -->
# mensura: five medium findings (library audit of 2026-10-18)

slug: mensura-audit-findings
tabularium id: 01M5AJN9K8JA2KWJMBXJVEWTPQ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, mensura, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
mensura is the measurement library (a diary of run measurements folded
into a volumen [store]); mensor is the tool that uses it.

MEDIUM (5):
- mensura_condere [fold the diary] reads the diary with fgets into a
  4096-byte buffer, but argv in a cursus initium [run start] line has
  no length cap. A start line longer than 4095 bytes is split, both
  pieces are counted malformed (cut off in the original). (lib/mensura.c:
  MENSURA_LINEA_MAXIMA (IV * MXXIV) [4 * 1024]; the fgets loop in
  mensura_condere; _effugere(a, i->argv) uncapped in
  mensura_cursus_initium_ad_lineam)
- If mensura_condere cannot reopen the diary with 'wb' to truncate it,
  it still returns successus VERUM with an empty causa [cause]. The
  diary stays, and the next fold stores every line again.
  (lib/mensura.c: `plagula = lectiones_fopen(via_diarii, "wb"); si
  (plagula != NIHIL) { fclose(plagula); } fructus.successus = VERUM;`)
- mensura_ex_linea [parse from a line] accepts trailing garbage in
  valor [value] (strtod) and momentum [timestamp] (strtol), although
  the header says it returns FALSUM when 'valor non numerus' ('the value
  is not a number'). (lib/mensura.c mensura_ex_linea: `exitus->valor =
  strtod(tabula, &finis); si (finis == tabula) { redde FALSUM; }`
  (momentum the same; _numerum_legere, by contrast, also requires
  `*finis == '\0'`))
- mensor's _cursus_condere renames the run diary to
  <diary>.condendum.<pid>, folds it, and then calls remove(condendum)
  whatever mensura_condere returned. When the fold fails, every run
  line in the rena[med file is lost] (cut off in the original).
  (tools/mensor.c:1045-1047: `fructus = mensura_condere(condendum,
  volumen, piscina); (vacuum)remove(condendum); redde
  fructus.successus;`)
- NEW, found while probing claim 4: mensura_condere counts lines that
  volumen_actum_appendere [append to the store] failed to store as
  'malformatae' [malformed], commits, truncates the diary anyway, and
  returns successus VERUM. If anoth[er] (cut off in the original).
  (lib/mensura.c mensura_condere: `si (volumen_actum_appendere(...))
  fructus.conditae++; alioquin malformatae++;` ... then the
  unconditional truncation and `fructus.successus = VERUM`)

Probes [sondae]: build/sonda/mensura_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: mensura: 5 media (audit 2026-10-18)

corpus: MEDIA (5):
- mensura_condere reads the diary with fgets into a 4096-byte buffer, but argv in a cursus initium line has no length cap. A start line longer than 4095 bytes is split, both pieces are counted malformed (lib/mensura.c MENSURA_LINEA_MAXIMA (IV * MXXIV); fgets loop in mensura_condere; _effugere(a, i->argv) uncapped in mensura_cursus_initium_ad_lineam)
- If mensura_condere cannot reopen the diary with 'wb' to truncate it, it still returns successus VERUM with an empty causa. The diary stays, and the next fold stores every line again. (lib/mensura.c: plagula = lectiones_fopen(via_diarii, "wb"); si (plagula != NIHIL) { fclose(plagula); } fructus.successus = VERUM;)
- mensura_ex_linea accepts trailing garbage in valor (strtod) and momentum (strtol), although the header says it returns FALSUM when 'valor non numerus'. (lib/mensura.c mensura_ex_linea: exitus->valor = strtod(tabula, &finis); si (finis == tabula) { redde FALSUM; } (momentum the same; _numerum_legere by contrast also requires *finis == '\0'))
- mensor's _cursus_condere renames the run diary to <diary>.condendum.<pid>, folds it, and then calls remove(condendum) whatever mensura_condere returned. When the fold fails, every run line in the rena (tools/mensor.c:1045-1047: fructus = mensura_condere(condendum, volumen, piscina); (vacuum)remove(condendum); redde fructus.successus;)
- NEW, found while probing claim 4: mensura_condere counts lines that volumen_actum_appendere failed to store as 'malformatae', commits, truncates the diary anyway, and returns successus VERUM. If anoth (lib/mensura.c mensura_condere: si (volumen_actum_appendere(...)) fructus.conditae++; alioquin malformatae++; ... then the unconditional truncation and fructus.successus = VERUM)

Sondae: build/sonda/mensura_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: lib/mensura.c has 8 commits since. The diary is now DELETED
  after a fold, not truncated (comment at :481-486, dated 2026-10-23),
  with "wb" truncation only as the fallback when filum_delere fails
  (:488-494); fructus.successus is still set VERUM regardless (:496),
  and append failures still count as malformatae (:463-469). The
  4096-byte line buffer remains (:101, :375). mensura_ex_linea still
  accepts trailing text after strtod (:301-305). tools/mensor.c:1048-
  1049 still folds then calls `(vacuum)filum_delere(condendum)`
  whatever the result. So the faults persist, but the ticket's wording
  (truncate, remove(), line numbers) is stale. Not run.
suggest: rewrite (restate items 2 and 5 against the delete-then-
  truncate code; keep 1, 3, 4)
