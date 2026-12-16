<!-- issue 00468 | source: tabularium 01M5CQYDD841SBYWY24G7W633E | written 2026-12-15 -->
# silva corpus suites peak at 4-7.6 GB footprint

slug: silva-corpus-suites-peak-memory
tabularium id: 01M5CQYDD841SBYWY24G7W633E
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-20
tags: silva, memoria, credo-memoria, probationes
links: none

## Description

silva corpus suites peak at 4-7.6 GB footprint (exemplaria_lint,
obsoleta, canon_corpus, arbor_plagula, inutilia, formator).

Measured 2026-10-20 in quinta [the fifth worktree] with /usr/bin/time
-l (peak memory footprint, compressed pages included) on the binaries
from `bin/fabrica probare -vis probationes_silva`, all rc=0:
probatio_silva_exemplaria_lint 7608 MiB, exemplaria_obsoleta 7597,
canon_corpus 5826, arbor_plagula 5394, exemplaria_inutilia 5195,
formator 4077. The next silva suite is silva_c89 at 258 MiB, and the
heaviest root section is 389 MiB. These suites sweep the whole C
corpus; the likely cause is one arena (or parsed trees) kept across
every file instead of a piscina [arena] per file. Not diagnosed yet.
They're credo v1, so credo memoria T4 (per-section ceiling) can't see
them. They do matter for T6, which caps the whole process at the
runner: a 1 GiB cap would kill all six. Before T6, either diagnose and
fix (per-file piscina) or give the runner cap its own measured default.

## Notes

(none)

## Original (Latin)

titulus: silva corpus suites peak at 4-7.6 GB footprint (exemplaria_lint, obsoleta, canon_corpus, arbor_plagula, inutilia, formator)

corpus: Measured 2026-10-20 in quinta with /usr/bin/time -l (peak memory footprint, compressed pages included) on the binaries from `bin/fabrica probare -vis probationes_silva`, all rc=0: probatio_silva_exemplaria_lint 7608 MiB, exemplaria_obsoleta 7597, canon_corpus 5826, arbor_plagula 5394, exemplaria_inutilia 5195, formator 4077. The next silva suite is silva_c89 at 258 MiB, and the heaviest root section is 389 MiB. These suites sweep the whole C corpus; the likely cause is one arena (or parsed trees) kept across every file instead of a piscina per file. Not diagnosed yet. They're credo v1, so credo memoria T4 (per-section ceiling) can't see them. They do matter for T6, which caps the whole process at the runner: a 1 GiB cap would kill all six. Before T6, either diagnose and fix (per-file piscina) or give the runner cap its own measured default.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: silva/fontes/silva_arbor.worklog.md:1495-1530 found the cause
  was two data files (lib/biblia_dr.c 4.2 GB, lib/tabula_nodorum_data.c
  3.7 GB per file), not an arena kept across files; after the DATA
  marker (decision 01M5G7HH7G8AMM66N3SVE7NM3G) peaks fell to canon_corpus
  1244, exemplaria_obsoleta 763, exemplaria_lint 1023,
  exemplaria_inutilia 556, arbor_plagula 1041 MiB (peak RSS). T6 was
  decided separately (decision 01M5CV9RETJAFNAKH7V4CB0S3B:
  FABRICA_MEMORIA_MB default 16 GiB; tools/fabrica_ansae.c:415-430).
  These suites are still credo v1 (silva 3/57 on v2). Not re-measured.
suggest: rewrite: '~0.5-1.2 GB peaks remain in the silva corpus suites,
  above the 256 MiB section ceiling; fix (or gravis) before their v2
  conversion, then lower FABRICA_MEMORIA_MB'; or merge with credo v2:
  migrate the remaining silva suites.
