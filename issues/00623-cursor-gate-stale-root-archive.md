<!-- issue 00623 | source: tabularium 01M9TQ0JKQAFV94FV61A7K657Q | written 2026-12-15 -->
# cursor and officina (lanceatores) gates: the root archive is stale after new source - the gate itself should rebuild it or declare the order

slug: cursor-gate-stale-root-archive
tabularium id: 01M9TQ0JKQAFV94FV61A7K657Q
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-14   last event: 2026-12-14
tags: officina, cursor, portae, fusio
anchored to: officina/captare.sh
within: none
blocked by / blocks / follows / relates to: none

## Description
2026-12-14, fusio_probare in quinta after a fast-forward to
origin/main c49480399: the gates 'cursor' ((signal missing)) and
'officina' (probatio_officina_lanceatores [the launchers test],
section cursor porta) RED, one cause: officina/captare.sh refuses
with 'build/probationes/libradix.a older than lib/clonatio_posix.c -
run ./compile_tests.sh'. New source arrived by the fast-forward; no
gate in that run rebuilt the archive first (earlier merges had run
the root first by chance). One ./compile_tests.sh rebuilt the archive
and the gates came back.

Note: lib/clonatio_posix.c is NOT compiled on macOS (the index is per
host) - captare nevertheless counts every newer lib/*.c.

Wanted: the cursor gate and the launchers suite rebuild the archive
themselves (or declare a dependency on the root), so that the order of
the gates does not make them red; the freshness comparison should
count only this host's sources.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: portae cursor et officina (lanceatores): archivum radicis stalum post fontem novum - porta ipsa reficiat aut ordinem declaret

corpus: 2026-12-14, fusio_probare in quinta post ff ad origin/main c49480399: portae 'cursor' ((signum absens)) et 'officina' (probatio_officina_lanceatores, sectio cursor porta) RUBRAE, causa una: officina/captare.sh recusat 'build/probationes/libradix.a vetustius quam lib/clonatio_posix.c - curre ./compile_tests.sh'. Fons novus per ff advenit; nulla porta in illo cursu archivum ante refecit (fusiones priores per casum radicem prius cucurrerant). Unum ./compile_tests.sh archivum refecit et portae redierunt. Nota: lib/clonatio_posix.c in macOS NON compilatur (index per hospitem) - captare tamen omnem lib/*.c recentiorem numerat. Desideratum: porta cursoris et suita lanceatorum archivum ipsae reficiant (aut dependentiam in radicem declarent), ne ordo portarum eas rubras faciat; comparatio recentiae fontes hospitis huius solos numeret.

## Audit (2026-12-15)
verdict: still valid
evidence: officina/captare.sh:107-116 still refuses when any lib/ or
  include/ .c/.h/.m file is newer than build/probationes/libradix.a,
  with no filter for this host's sources. officina/cursor_porta.sh:
  13-14 still only says it presupposes ./compile_tests.sh has run
  ("captare.sh vetus recusat") and does not rebuild or declare the
  dependency.
suggest: keep
