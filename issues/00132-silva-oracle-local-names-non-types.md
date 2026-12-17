<!-- issue 00132 | source: tabularium 01M0DFFDRCAX1FCEC7XV0MQ1E3 | written 2026-12-15 -->
# silva: the oracle should register local names as non-types - the '(name) * x' class in macros

slug: silva-oracle-local-names-non-types
tabularium id: 01M0DFFDRCAX1FCEC7XV0MQ1E3
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-19   last event: 2026-08-19
tags: silva, oraculum, ambigua, census
within: none
blocked by / blocks / follows / relates to: none

## Description

The ambiguity census (bin ./silva/ambigua.sh, born 2026-08-19) named the dominant residue: 146 of 226 retained ambiguities (lib+include) are forms '(name) * x' inside macro bodies (tabula_cellula/coloratio_index: '(linea) * (t)->latitudo') - cast-or-multiplication where the name is a PARAMETER or a LOCAL VARIABLE.

The three-valued oracle registers only root declarations; local names never become non-types, so the cast reading survives.

Fix: the pre-commit walk should also register local declarations/parameters as non-types (scope-aware, or flat-conservative - the type wins on collision, as today). After the fix: refresh the census pin (226 -> ~80 expected).

Basis: silva/probationes/fixa/ambiguorum/pinna.tsv; positions via ./silva/ambigua.sh <path> -loca.

## Notes

(none)

## Original (Latin)

### titulus

silva: oraculum nomina localia non-typos registret - classis '(nomen) * x' in macris

### corpus

Census ambiguitatis (bin ./silva/ambigua.sh, natus 2026-08-19) residuum dominans nominavit: 146 e 226 ambiguis retentis (lib+include) sunt formae '(nomen) * x' intra corpora macrorum (tabula_cellula/coloratio_index: '(linea) * (t)->latitudo') - conversio-an-multiplicatio ubi nomen est PARAMETRUM aut VARIABILIS LOCALIS. Oraculum trivalens declarationes radicis solas registrat; nomina localia numquam non-typos fiunt, ergo lectio conversionis vivit. Sanatio: ambulatio praecommissionis declarationes locales/parametra quoque ut non-typos registret (scopo conscia aut plana-conservativa - typus vincit in collisione, ut hodie). Post sanationem: pinnam censūs renovare (226 -> ~80 exspectatum). Fundamentum: silva/probationes/fixa/ambiguorum/pinna.tsv; positiones per ./silva/ambigua.sh <via> -loca.

## Audit (2026-12-15)

verdict: still valid (likely)
evidence: silva/fontes/silva_c89_oraculum.c:206-209 - the pre-commit
  walk still runs "sine_registratione: intra corpora (decisiones 13 -
  typedef localis non registratur)", i.e. nothing is registered
  inside bodies. The oracle worklog
  (silva/fontes/silva_c89_oraculum.worklog.md) has no entry after
  2026-08-19 on local names or parameters. The census pin
  silva/probationes/fixa/ambiguorum/pinna.tsv (last changed
  2026-10-30) still sums to 226 retained ambiguities, not the ~80
  expected after the fix. ambigua.sh not run.
suggest: keep
