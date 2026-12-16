<!-- issue 00154 | source: tabularium 01M1HS8MD0NVRK9XMWPTW37B08 | written 2026-12-15 -->
# Migrate tests' early exits to CREDO_CULPA (245 'imprimere("FRACTA' sites in 184 files) and 18 hand-written exit checks to credo_omnia_praeterierunt

slug: migrate-test-failures-to-credo-culpa
tabularium id: 01M1HS8MD0NVRK9XMWPTW37B08
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-02   last event: 2026-09-02
tags: credo, probationes, migratio, pythonica
within: (none)
blocked by / blocks / follows / relates to: related (cognatum) to
  "credo: named sections + verdict file (machine) + certain cleanup +
  fatal assertions — headings to Fran before code" (wanted, open)

## Description

After 0c784412 (NIHIL PROBATUM [nothing tested]): sites that write
`imprimere("FRACTA: ...")` + `redde I` [print "BROKEN: ..." and return
1] have the right exit code but leave the summary 'OMNIA PRAETERIERUNT'
[all passed] above them (the failure is not counted). CREDO_CULPA(nuntius)
[credo, the test library's, declared-failure macro] now exists: the
failure is declared and counted.

A lazy mechanical pass: a pythonica script (Editio.replace per site,
tolerant) that turns `imprimere("FRACTA: X\n"); ... redde I;` into
`CREDO_CULPA("X"); ... redde I;` — not urgent, the gates judge by exit
code. Likewise 18 files that compare `credo_numerus_fracti() ==
ZEPHYRUM` [number failed == 0] by hand instead of using the helper:
they inherit nothing from the new rule (an empty session is still
green there) — to be migrated to credo_omnia_praeterierunt in the same
pass.

Survey: `grep -rl 'imprimere("FRACTA'` / `'credo_numerus_fracti'` in
the tests of all suites.

## Notes

(none)

## Original (Latin)

titulus: Migratio exituum praematurorum probationum ad CREDO_CULPA (CCXLV sedes 'imprimere("FRACTA' in CLXXXIV plagulis) et XVIII exituum manu scriptorum ad credo_omnia_praeterierunt

corpus: Post 0c784412 (NIHIL PROBATUM): sedes quae 'imprimere("FRACTA: ...")' + 'redde I' scribunt exitum rectum habent sed compendium 'OMNIA PRAETERIERUNT' supra se relinquunt (fractura non numerata). CREDO_CULPA(nuntius) nunc exstat: fractura declarata, numerata. Passus pigrus mechanicus: scriptum pythonicae (Editio.replace per sedem, tolerans) quod 'imprimere("FRACTA: X\n"); ... redde I;' in 'CREDO_CULPA("X"); ... redde I;' vertit - non urgens, portae exitu iudicant. Item XVIII plagulae quae 'credo_numerus_fracti() == ZEPHYRUM' manu comparant pro adiutore: nihil e lege nova hereditant (sessio vacua ibi adhuc viridis) - eodem passu ad credo_omnia_praeterierunt migrandae. Lustrum: grep -rl 'imprimere("FRACTA' / 'credo_numerus_fracti' in probationibus omnium suitarum.

## Audit (2026-12-15)
verdict: partly done
evidence: `grep 'imprimere("FRACTA'` over *.c outside archivum/ finds
  188 sites in 101 files (was 245 in 184): probationes 74, silva 69,
  officina 16, apps 13, lib 6, knotapel 5, others 1–2. The pattern
  `credo_numerus_fracti() == ZEPHYRUM` occurs in no file now (the 18
  hand checks are gone; a few tests still compare against a saved
  count, e.g. probationes/probatio_matrix.c:3520). CREDO_CULPA exists
  (include/credo.h:94).
suggest: rewrite — the remaining job is the 188 FRACTA sites only
